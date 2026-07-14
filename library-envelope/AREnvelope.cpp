#include "AREnvelope.h"

AREnvelope::AREnvelope(const std::string& name)
    : ADSREnvelope(name, "AR", 1.0, 0.0, 0.0, 0.0, 0.0) {}

AREnvelope::AREnvelope(const std::string& name, const double maximum_amplitude, const double attack_seconds, const double sustain_amplitude, const double release_seconds)
    : ADSREnvelope(name, "AR", maximum_amplitude, attack_seconds, 0.0, sustain_amplitude, release_seconds) {}

AREnvelope::~AREnvelope() {}

void AREnvelope::generateAmplitudes(const double seconds, const int samples_per_second, AudioTrack& track) const {
    track.setSize(samples_per_second, seconds);
    double attack_end = samples_per_second * getAttackSeconds();
    assignAttackAmplitudes(0, attack_end, track, 0.0, getSustainAmplitude());

    double releaseEnd = seconds * samples_per_second;
    double sustainEnd = samples_per_second * (seconds - getReleaseSeconds());
    assignSustainAmplitudes(attack_end, sustainEnd, track, getSustainAmplitude());
    assignReleaseAmplitudes(sustainEnd, releaseEnd, track, getSustainAmplitude(), 0.0);
}