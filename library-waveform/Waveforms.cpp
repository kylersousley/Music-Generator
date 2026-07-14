#include "Waveforms.h"

Waveforms::Waveforms() {
}

Waveforms::~Waveforms() {
}

void Waveforms::addWaveform(const std::string& name, std::shared_ptr<Waveform> waveform) {
    mWaveforms[name] = waveform;
}

std::shared_ptr<Waveform> Waveforms::getWaveform(const std::string& name) {
    if (mWaveforms.find(name) != mWaveforms.end()) {
        return mWaveforms[name];
    } else {
        return nullptr;
    }
}

Waveforms::iterator Waveforms::begin() {
    return mWaveforms.begin();
}

Waveforms::const_iterator Waveforms::begin() const {
    return mWaveforms.begin();
}

Waveforms::iterator Waveforms::end() {
    return mWaveforms.end();
}

Waveforms::const_iterator Waveforms::end() const {
    return mWaveforms.end();
}
