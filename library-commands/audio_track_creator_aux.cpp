#include "audio_track_creator_aux.h"
#include "ApplicationData.h"
#include <iostream>
#include <string>
#include <cmath>


void rampup_fill_audio_track(ApplicationData& app_data) {
    unsigned int size = app_data.getAudioTrack().getSize();
    for (unsigned int i = 0; i < size; i++) {
        double value = 0.0 + (1.0 - 0.0) * i / (size - 1);
        app_data.getAudioTrack().setValue(i, value);
    }
}

void rampdown_fill_audio_track(ApplicationData& app_data) {
    unsigned int size = app_data.getAudioTrack().getSize();
    for (unsigned int i = 0; i < size; i++) {
        double value = 1.0 + (0.0 - 1.0) * i / (size - 1);
        app_data.getAudioTrack().setValue(i, value);
    }
}

void sine_fill_audio_track(ApplicationData& app_data) {
    unsigned int size = app_data.getAudioTrack().getSize();
    int samples_per_second = app_data.getAudioTrack().getSamplesPerSecond();
    double frequency = app_data.getDoubleRegister(0);
    for (unsigned int sample_number = 0; sample_number < size; sample_number++) {
        double angle = (6.28 * sample_number * frequency) / samples_per_second;
        app_data.getAudioTrack().setValue(sample_number, std::sin(angle));
    }

}

void sawtooth_fill_audio_track(ApplicationData& app_data) {
    unsigned int size = app_data.getAudioTrack().getSize();
    int samples_per_second = app_data.getAudioTrack().getSamplesPerSecond();
    double frequency = app_data.getDoubleRegister(0);
    int cycle_size = samples_per_second/frequency;
    for (unsigned int sample_number = 0; sample_number < size; sample_number++) {
        double j = sample_number % cycle_size;
        double amplitude = -1.0 + (2.0 * j) / (cycle_size - 1);
        app_data.getAudioTrack().setValue(sample_number, amplitude);
    }
}

void reverse_sawtooth_fill_audio_track(ApplicationData& app_data) {
    unsigned int size = app_data.getAudioTrack().getSize();
    int samples_per_second = app_data.getAudioTrack().getSamplesPerSecond();
    double frequency = app_data.getDoubleRegister(0);
    int cycle_size = samples_per_second/frequency;
    for (unsigned int sample_number = 0; sample_number < size; sample_number++) {
        double j = sample_number % cycle_size;
        double amplitude = 1.0 - (2.0 * j) / (cycle_size - 1);
        app_data.getAudioTrack().setValue(sample_number, amplitude);
    }
}

void tangent_fill_audio_track(ApplicationData& app_data) {
    unsigned int size = app_data.getAudioTrack().getSize();
    int samples_per_second = app_data.getAudioTrack().getSamplesPerSecond();
    double frequency = app_data.getDoubleRegister(0);
    for (unsigned int sample_number = 0; sample_number < size; sample_number++) {
        double angle = (6.28 * sample_number * frequency) / samples_per_second;
        if (std::tan(angle) > 1.0) {
            angle = 1.0;
            app_data.getAudioTrack().setValue(sample_number, angle);
        } else if (std::tan(angle) < -1.0) {
            angle = -1.0;
            app_data.getAudioTrack().setValue(sample_number, angle);
        } else {
            app_data.getAudioTrack().setValue(sample_number, std::tan(angle));
        }  
    }
}

void display_audio_track(ApplicationData& app_data) {
    app_data.getOutputStream() << "\nsample_number,amplitude\n";
    unsigned int size = app_data.getAudioTrack().getSize();
    for (unsigned int i = 0; i < size; i++) {
        double value = app_data.getAudioTrack().getValue(i);
        app_data.getOutputStream() << i << "," << value << "\n";
    }
}

void fill_audio_track(ApplicationData& app_data) {
    std::string fill_style = app_data.getString("Fill style: ");
    if (fill_style == "rampup") {
        rampup_fill_audio_track(app_data);
    }
    else if (fill_style == "rampdown") {
        rampdown_fill_audio_track(app_data);
    }
    else if (fill_style == "sine") {
        double frequency = app_data.getDouble("Frequency: ");
        app_data.setDoubleRegister(0, frequency);
        sine_fill_audio_track(app_data);
    }
    else if (fill_style == "sawtooth") {
        double frequency = app_data.getDouble("Frequency: ");
        app_data.setDoubleRegister(0, frequency);
        sawtooth_fill_audio_track(app_data);
    }
    else if (fill_style == "reverse-sawtooth") {
        double frequency = app_data.getDouble("Frequency: ");
        app_data.setDoubleRegister(0, frequency);
        reverse_sawtooth_fill_audio_track(app_data);
    }
    else if (fill_style == "tangent") {
        double frequency = app_data.getDouble("Frequency: ");
        app_data.setDoubleRegister(0, frequency);
        tangent_fill_audio_track(app_data);
    }
    else {
        app_data.getOutputStream() << "Fill style \'" << fill_style << "\' is not allowed.\n";
    }
}

int audio_track_creator(ApplicationData& app_data) {
    int sps = app_data.getInteger("Samples/Second: ");
    double seconds = app_data.getDouble("Seconds: ");
    if (sps >= 0 && seconds >= 0.0) {
        app_data.getAudioTrack().setSize(sps, seconds);
        fill_audio_track(app_data);
        display_audio_track(app_data);
    }
    else {
        app_data.getOutputStream() << "Positive values expected for samples per second and seconds.";
    }
    return app_data.getAudioTrack().getSize();
}



