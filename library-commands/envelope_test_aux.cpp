#include "envelope_test_aux.h"

void fill_audio_track_with_envelope(ApplicationData& app_data) {
    std::string style = app_data.getString("Envelope style: ");
    double max_amplitude = app_data.getDouble("Maximum amplitude: ");
    if (style == "ADSR") {
        double attack = app_data.getDouble("Attack seconds: ");
        double decay = app_data.getDouble("Decay seconds: ");
        double release = app_data.getDouble("Release seconds: ");
        double sustain = app_data.getDouble("Sustain amplitude: ");
        ADSREnvelope ADSRenvelope("ADSRenvelope", max_amplitude, attack, decay, sustain, release);
        ADSRenvelope.generateAmplitudes(app_data.getAudioTrack().getSeconds(), app_data.getAudioTrack().getSamplesPerSecond(), app_data.getAudioTrack());
    } else if (style == "AD") {
        double attack = app_data.getDouble("Attack seconds: ");
        ADEnvelope ADenvelope("ADenvelope", max_amplitude, attack);
        ADenvelope.generateAmplitudes(app_data.getAudioTrack().getSeconds(), app_data.getAudioTrack().getSamplesPerSecond(), app_data.getAudioTrack());
    } else {
        app_data.getOutputStream() << "Envelope style \'" << style << "\' is not known.\n";
    }
}

int envelope_test(ApplicationData& app_data) {
    configure_audio_track(app_data);
    fill_audio_track_with_envelope(app_data);
    display_audio_track(app_data);
    return 0;
}