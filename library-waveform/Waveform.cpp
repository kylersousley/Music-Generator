#include "Waveform.h"

Waveform::Waveform(const std::string& name, const std::string& type_name)
    : mName(name), mTypeName(type_name), mAmplitude(1.0) {
    }

Waveform::~Waveform() {
}
const std::string& Waveform::getName() const {
    return mName;
}
const std::string& Waveform::getTypeName() const {
    return mTypeName;
}
double Waveform::getAmplitude() const {
    return mAmplitude;
}
void Waveform::setName(const std::string& name) {
    mName = name;
}
void Waveform::setTypeName(const std::string& type_name) {
    mTypeName = type_name;
}
void Waveform::setAmplitude(const double amplitude) {
    if (amplitude >= 0 && amplitude <= 1) {
        mAmplitude = amplitude;
    }
}
double Waveform::computeSampleAngle(const double frequency, const double sample_number, const int samples_per_second) const {
    const double two_pi = 6.283185307179586476925286766559;
    double angle = two_pi * sample_number * frequency / samples_per_second;
    return angle;
}
double Waveform::computeSampleCyclePosition(const double frequency, const double sample_number, const int samples_per_second) const {
    const double two_pi = 6.283185307179586476925286766559;
    double angle = computeSampleAngle(frequency, sample_number, samples_per_second);
    double remaining_angle = std::fmod(angle, two_pi);
    double cycle_position = remaining_angle / two_pi;
    return cycle_position;
}
void Waveform::generateSamples(const double frequency, const double seconds, const int samples_per_second, AudioTrack& track) const {
    track.setSize(samples_per_second, seconds);
    unsigned int size = track.getSize();
    for (unsigned int i = 0; i < size; i++) {
        double sample = generateOneSample(frequency, i, samples_per_second);
        track.setValue(i, sample);
    }
}




