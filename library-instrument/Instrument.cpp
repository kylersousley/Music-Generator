#include "Instrument.h"
#include <iostream>

Instrument::Instrument() {}

Instrument::Instrument(const std::string& name, std::shared_ptr<Waveform> waveform, std::shared_ptr<Envelope> envelope)
    : mName(name), mWaveform(waveform), mEnvelope(envelope) {
    }

Instrument::~Instrument() {}

const std::string& Instrument::getName() const {
    return mName;
}

std::shared_ptr<Waveform> Instrument::getWaveform() const {
    return mWaveform;
}

std::shared_ptr<Envelope> Instrument::getEnvelope() const {
    return mEnvelope;
}

void Instrument::setName(const std::string& name) {
    mName = name;
}

void Instrument::setWaveform(std::shared_ptr<Waveform> waveform) {
    mWaveform = waveform;
}

void Instrument::setEnvelope(std::shared_ptr<Envelope> envelope) {
    mEnvelope = envelope;
}

void Instrument::generateSamples(const double frequency, const double seconds, const int samples_per_second, AudioTrack& track) const {
    if (seconds > 0) {
    AudioTrack track_envelope;
    AudioTrack track_waveform;
    mEnvelope->generateAmplitudes(seconds, samples_per_second, track_envelope);
    mWaveform->generateSamples(frequency, seconds, samples_per_second, track_waveform);
    track = track_envelope * track_waveform;
    }
}
