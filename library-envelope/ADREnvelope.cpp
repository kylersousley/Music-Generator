#include "ADREnvelope.h"

ADREnvelope::ADREnvelope(const std::string& name)
    : ADSREnvelope(name, "ADR", 1.0, 0.0, 0.0, 0.0, 0.0) {}

ADREnvelope::ADREnvelope(const std::string& name, const double maximum_amplitude, const double attack_seconds, const double sustain_amplitude, const double release_seconds)
    : ADSREnvelope(name, "ADR", maximum_amplitude, attack_seconds, 0.0, sustain_amplitude, release_seconds) {}

ADREnvelope::~ADREnvelope() {}

void ADREnvelope::generateAmplitudes(const double seconds, const int samples_per_second, AudioTrack& track) const {
    track.setSize(samples_per_second, seconds);
    double attack_end = samples_per_second * getAttackSeconds();
    assignAttackAmplitudes(0, attack_end, track, 0.0, getMaximumAmplitude());

    double decay_end = samples_per_second * (seconds - getReleaseSeconds());
    assignDecayAmplitudes(attack_end, decay_end, track, getMaximumAmplitude(), getSustainAmplitude());
    
    double release_end = seconds * samples_per_second;
    assignReleaseAmplitudes(decay_end, release_end, track, getSustainAmplitude(), 0.0);
}

