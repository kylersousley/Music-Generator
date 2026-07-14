#include "ADEnvelope.h"
#include <iostream>

ADEnvelope::ADEnvelope(const std::string& name) 
    : ADSREnvelope(name, "AD", 1.0, 0.0, 0.0, 0.0, 0.0) {
}

ADEnvelope::ADEnvelope(const std::string& name, const double maximum_amplitude, const double attack_seconds) 
    : ADSREnvelope(name, "AD", maximum_amplitude, attack_seconds, 0.0, 0.0, 0.0) {
}

ADEnvelope::~ADEnvelope() {
}

void ADEnvelope::generateAmplitudes(const double seconds, const int samples_per_second, AudioTrack& track) const {
    if (seconds >= getAttackSeconds()) {
        track.setSize(samples_per_second, seconds);
        double attackEnd = samples_per_second * getAttackSeconds();
        //std::cout << "attackEnd " << attackEnd << "\n";
        assignAttackAmplitudes(0, attackEnd, track, 0.0, getMaximumAmplitude());

        double decayEnd = seconds * samples_per_second;
        assignDecayAmplitudes(attackEnd, decayEnd, track, getMaximumAmplitude(), 0.0);
    }
}
