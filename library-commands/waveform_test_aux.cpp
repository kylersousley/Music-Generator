#include "waveform_test_aux.h"

void fill_audio_track_with_waveform(ApplicationData& app_data) {
    std::string waveform_style = app_data.getString("Waveform style: ");
    double amplitude = app_data.getDouble("Amplitude: ");
    double frequency = app_data.getDouble("Frequency: ");
    if (waveform_style == "sine") {
        SineWaveform sinewaveform("waveform");
        sinewaveform.setAmplitude(amplitude);
        sinewaveform.generateSamples(frequency, app_data.getAudioTrack().getSeconds(), app_data.getAudioTrack().getSamplesPerSecond(), app_data.getAudioTrack());

    } else if (waveform_style == "square") {
        SquareWaveform squarewaveform("waveform");
        squarewaveform.setAmplitude(amplitude);
        squarewaveform.generateSamples(frequency, app_data.getAudioTrack().getSeconds(), app_data.getAudioTrack().getSamplesPerSecond(), app_data.getAudioTrack());
    } else {
        app_data.getOutputStream() << "Waveform style \'" << waveform_style << "\' is not known.\n";
    }
}

void fill_channels_with_waveforms(ApplicationData& app_data) {
    app_data.getChannels().resize(2);
    for (unsigned int i = 0; i < app_data.getChannels().size(); i++) {
        if (i == 0) {
            app_data.getOutputStream() << "Left Channel\n";
            fill_audio_track_with_waveform(app_data);
            app_data.getChannels()[i] = app_data.getAudioTrack();
        }
        if (i == 1) {
            app_data.getOutputStream() << "Right Channel\n";
            fill_audio_track_with_waveform(app_data);
            app_data.getChannels()[i] = app_data.getAudioTrack();
        }
    }
}

int waveform_test(ApplicationData& app_data) {
    configure_audio_track_and_wav_file(app_data);
    fill_channels_with_waveforms(app_data);
    save_wav_file(app_data);
    return 0;
}
