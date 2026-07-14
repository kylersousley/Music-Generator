#include "AudioTrack.h"
#include <vector>
#include <cmath>

AudioTrack::AudioTrack()
    : mSPS(0.0), mSeconds(0.0), values() {
    }

void AudioTrack::resizeValues() {
    values.resize(0);
    values.resize(mSPS * mSeconds);
}

int AudioTrack::getSamplesPerSecond() const {
    return mSPS;
}

double AudioTrack::getSeconds() const {
    return mSeconds;
}

unsigned int AudioTrack::getSize() const {
    return values.size();
}

void AudioTrack::setSamplesPerSecond(const int samples_per_second) {
    if (samples_per_second >= 1) {
        mSPS = samples_per_second;
        resizeValues();
    }
}

void AudioTrack::setSeconds(const double seconds) {
    if (seconds > 0) {
        mSeconds = seconds;
        resizeValues();
    }
}

void AudioTrack::setSize(const int samples_per_second, const double seconds) {
    if (seconds > 0.0 && samples_per_second > 0) {
        mSPS = samples_per_second;
        mSeconds = seconds;
        resizeValues();
    }
}

bool AudioTrack::indexValid(const unsigned int index) const {
    if (index < values.size()) {
        return true;
    }
    return false;
}

 double AudioTrack::getValue(const unsigned int index) const {
    if (indexValid(index)) {
        return values[index];
    }
    return -INFINITY;
 }

 void AudioTrack::setValue(const unsigned int index, const double value) {
    if (indexValid(index)) {
        values[index] = value;
    }
 }

 AudioTrack AudioTrack::operator*(const AudioTrack& rhs) const {
    if (this->getSamplesPerSecond() == rhs.getSamplesPerSecond() && this->getSize() == rhs.getSize()) {
        AudioTrack product;
        product.setSize(this->getSamplesPerSecond(), this->getSeconds());
        for (unsigned int i = 0; i < product.getSize(); i++) {
            double val_1 = this->getValue(i);
            double val_2 = rhs.getValue(i);
            double result = val_1 * val_2;
            product.setValue(i, result);
        }
        return product;
    } 

    return AudioTrack();
 }

 void AudioTrack::addAt(const AudioTrack& other_track, double offset_seconds) {
    //int samples = offset_seconds * mSPS;
    size_t samples = static_cast<size_t>(offset_seconds * mSPS);
    size_t required_size = samples + other_track.getSize();

    // Resize values vector if needed
    if (values.size() < required_size) {
        values.resize(required_size, 0.0);
    }
    for(size_t i = 0; i < other_track.getSize(); i++) {
        values[i + samples] += other_track.getValue(i);
    }
 }

