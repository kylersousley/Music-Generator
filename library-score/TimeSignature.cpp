#include "TimeSignature.h"

TimeSignature::TimeSignature()
    : mBeatsPerBar(4), mBeatValue(4) {
    }

TimeSignature::TimeSignature(const int beats_per_bar, const int beat_value)
    : mBeatsPerBar(beats_per_bar), mBeatValue(beat_value) {
    }

int TimeSignature::getBeatsPerBar() const {
    return mBeatsPerBar;
}

int TimeSignature::getBeatValue() const {
    return mBeatValue;
}

void TimeSignature::setBeatsPerBar(const int beats_per_bar) {
    if (beats_per_bar >= 1) {
        mBeatsPerBar = beats_per_bar;
    }
}

void TimeSignature::setBeatValue(const int beat_value) {
    if (beat_value >= 1) {
        mBeatValue = beat_value;
    }
}

