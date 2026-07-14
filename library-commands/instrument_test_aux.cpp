#include "instrument_test_aux.h"

std::shared_ptr<Waveform> choose_waveform(ApplicationData& app_data) {
    std::string style = app_data.getString("Waveform style: ");
    if (style == "sine") {
        std::shared_ptr<Waveform> waveform = std::make_shared<SineWaveform>("");
        return waveform;
    } else if (style == "square") {
        std::shared_ptr<Waveform> waveform = std::make_shared<SquareWaveform>("");
        return waveform;
    } else {
        app_data.getOutputStream() << "Waveform style \'" << style << "\' is not known.\n";
        return nullptr;
    }
}

std::shared_ptr<Envelope> choose_envelope(ApplicationData& app_data) {
    std::string style = app_data.getString("Envelope style: ");
    double max_amplitude = app_data.getDouble("Maximum amplitude: ");
    if (style == "ADSR") {
        double attack = app_data.getDouble("Attack seconds: ");
        double decay = app_data.getDouble("Decay seconds: ");
        double release = app_data.getDouble("Release seconds: ");
        double sustain = app_data.getDouble("Sustain amplitude: ");
        std::shared_ptr<Envelope> envelope = std::make_shared<ADSREnvelope>("", max_amplitude, attack, decay, sustain, release);
        return envelope;
    } else if (style == "AD") {
        double attack = app_data.getDouble("Attack seconds: ");
        std::shared_ptr<Envelope> envelope = std::make_shared<ADEnvelope>("", max_amplitude, attack);
        return envelope;
    } else {
        app_data.getOutputStream() << "Envelope style \'" << style << "\' is not known.\n";
        return nullptr;
    }
}

std::shared_ptr<Instrument> create_instrument(ApplicationData& app_data) {
    std::shared_ptr<Waveform> waveform = choose_waveform(app_data);
    std::shared_ptr<Envelope> envelope = choose_envelope(app_data);
    std::shared_ptr<Instrument> instrument = std::make_shared<Instrument>("", waveform, envelope);
    return instrument;
}

void fill_audio_track_from_instrument(ApplicationData& app_data, std::shared_ptr<Instrument> instrument_ptr) {
    double frequency = app_data.getDoubleRegister(0);
    instrument_ptr->generateSamples(frequency, app_data.getAudioTrack().getSeconds(), app_data.getAudioTrack().getSamplesPerSecond(), app_data.getAudioTrack());

}

int instrument_test(ApplicationData& app_data) {
    configure_audio_track_and_wav_file(app_data);
    std::shared_ptr<Instrument> instrument = create_instrument(app_data);
    double frequency = app_data.getDouble("Frequency: ");
    app_data.setDoubleRegister(0, frequency);
    fill_audio_track_from_instrument(app_data, instrument);
    app_data.getChannels().resize(2);
    app_data.getChannels()[0] = app_data.getAudioTrack();
    app_data.getChannels()[1] = app_data.getAudioTrack();
    //std::vector<AudioTrack> AudioTracks(2, app_data.getAudioTrack());
    save_wav_file(app_data);
    return 0;
}