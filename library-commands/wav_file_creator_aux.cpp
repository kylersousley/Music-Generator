#include "wav_file_creator_aux.h"

void configure_audio_track_and_wav_file(ApplicationData& app_data) {
    int sps = app_data.getInteger("Samples/Second: ");
    double seconds = app_data.getDouble("Seconds: ");
    int bps = app_data.getInteger("Bits/Sample[8,16,24,32]: ");
    app_data.getWAVFile().setSamplesPerSecond(sps);
    app_data.getAudioTrack().setSamplesPerSecond(sps);
    app_data.getAudioTrack().setSeconds(seconds);
    app_data.getWAVFile().setBitsPerSample(bps);
}

void configure_audio_track(ApplicationData& app_data) {
    int sps = app_data.getInteger("Samples/Second: ");
    double seconds = app_data.getDouble("Seconds: ");
    app_data.getAudioTrack().setSamplesPerSecond(sps);
    app_data.getAudioTrack().setSeconds(seconds);
}

void fill_channels(ApplicationData& app_data) {
    app_data.getChannels().resize(2);
    for (unsigned int i = 0; i < app_data.getChannels().size(); i++) {
        if (i == 0) {
            app_data.getOutputStream() << "Left Channel\n";
            fill_audio_track(app_data);
            app_data.getChannels()[i] = app_data.getAudioTrack();
        }
        if (i == 1) {
            app_data.getOutputStream() << "Right Channel\n";
            fill_audio_track(app_data);
            app_data.getChannels()[i] = app_data.getAudioTrack();
        }
    }
}

void save_wav_file(ApplicationData& app_data) {
    std::string filename = app_data.getString("WAV filename: ");
    app_data.getWAVFile().writeFile(filename, app_data.getChannels());
}

int wav_file_creator(ApplicationData& app_data) {
    configure_audio_track_and_wav_file(app_data);
    if (app_data.getAudioTrack().getSize() > 0) {
        fill_channels(app_data);
        save_wav_file(app_data);
    } else {
        app_data.getOutputStream() << "Positive values expected for samples per second and seconds.\n";
    }
    return app_data.getAudioTrack().getSize();
}