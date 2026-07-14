#include "ADSREnvelope.h"
#include <iostream>

ADSREnvelope::ADSREnvelope(const std::string& name, const std::string& type_name) 
    : Envelope(name, type_name), mAttack(0.0), mDecay(0.0), mSustain(0.5), mRelease(0.0) {
}

ADSREnvelope::ADSREnvelope(const std::string& name, const std::string& type_name, const double maximum_amplitude, const double attack_seconds, const double decay_seconds, const double sustain_amplitude, const double release_seconds) 
    : Envelope(name, type_name, maximum_amplitude), mAttack(attack_seconds), mDecay(decay_seconds), mSustain(sustain_amplitude), mRelease(release_seconds) {
} 

ADSREnvelope::ADSREnvelope(const std::string& name) 
    : Envelope(name, "ADSR"), mAttack(0.0), mDecay(0.0), mSustain(0.5), mRelease(0.0) {
}

ADSREnvelope::ADSREnvelope(const std::string& name, const double maximum_amplitude, const double attack_seconds, const double decay_seconds, const double sustain_amplitude, const double release_seconds) 
    : Envelope(name, "ADSR", maximum_amplitude), mAttack(attack_seconds), mDecay(decay_seconds), mSustain(sustain_amplitude), mRelease(release_seconds) {
}

double ADSREnvelope::getAttackSeconds() const {
    return mAttack;
}

double ADSREnvelope::getDecaySeconds() const {
    return mDecay;
}

double ADSREnvelope::getSustainAmplitude() const {
    return mSustain;
}

double ADSREnvelope::getReleaseSeconds() const {
    return mRelease;
}

void ADSREnvelope::setAttackSeconds(const double attack_seconds) {
    if (attack_seconds > 0) {
        mAttack = attack_seconds;
    }
}

void ADSREnvelope::setDecaySeconds(const double decay_seconds) {
    if (decay_seconds > 0) {
        mDecay = decay_seconds;
    }
}

void ADSREnvelope::setSustainAmplitude(const double sustain_amplitude) {
    if (sustain_amplitude > 0) {
        mSustain = sustain_amplitude;
    }
}

void ADSREnvelope::setReleaseSeconds(const double release_seconds) {
    if (release_seconds > 0) {
        mRelease = release_seconds;
    }
}

ADSREnvelope::~ADSREnvelope() {
}

void ADSREnvelope::generateAmplitudes(const double seconds, const int samples_per_second, AudioTrack& track) const {
    if (seconds >= (mAttack + mDecay + mRelease)) {
        track.setSize(samples_per_second, seconds);
        double attackEnd = samples_per_second * mAttack;
        //std::cout << attackEnd << "\n";
        assignAttackAmplitudes(0, attackEnd, track, 0.0, getMaximumAmplitude());

        double decayEnd = (mAttack + mDecay) * samples_per_second;
        //std::cout << attackEnd << " " << decayEnd << "\n";
        assignDecayAmplitudes(attackEnd, decayEnd, track, getMaximumAmplitude(), mSustain);

        //double adr_total = mAttack + mDecay + mRelease;
        //double sustain_duration = seconds - adr_total;
        double releaseEnd = seconds * samples_per_second;
        double sustainEnd = samples_per_second * (seconds - mRelease);
        //std::cout << "sustain end: " << sustainEnd << "\n";
        //std::cout << decayEnd << " " << sustain_duration << " " << adr_total << "\n";
        assignSustainAmplitudes(decayEnd, sustainEnd, track, mSustain);

        //std::cout << sustainEnd << " " << releaseEnd << "\n";
        assignReleaseAmplitudes(sustainEnd, releaseEnd, track, mSustain, 0.0);
    }
}

void ADSREnvelope::assignAttackAmplitudes(const int begin, const int end, AudioTrack& track, const double a0, const double a1) const {
    for (int x = begin; x < end; x++) {
        //std::cout << begin << " " << end << " " << a0 << " " << a1 << "\n";
        double y = (x - begin) * (a1 - a0) / (end - begin) + a0;
        //std::cout << "y " << y << "\n";
        track.setValue(x, y);
    }
}

void ADSREnvelope::assignDecayAmplitudes(const int begin, const int end, AudioTrack& track, const double a0, const double a1) const {
    for (int x = begin; x < end; x++) {
        double y = (x - begin) * (a1 - a0) / (end - begin) + a0;
        track.setValue(x, y);
    }
}

void ADSREnvelope::assignSustainAmplitudes(const int begin, const int end, AudioTrack& track, const double a0) const {
    for (int x = begin; x < end; x++) {
        track.setValue(x, a0);
    }
}

void ADSREnvelope::assignReleaseAmplitudes(const int begin, const int end, AudioTrack& track, const double a0, const double a1) const {
    for (int x = begin; x < end; x++) {
        double y = (a1 - a0) * (x - begin) / (end - begin) + a0;
        //std::cout << "Value = " << y << "\n";
        track.setValue(x, y);
    }
}