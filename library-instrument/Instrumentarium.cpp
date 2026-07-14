#include "Instrumentarium.h"

Instrumentarium::Instrumentarium() {
}

Instrumentarium::~Instrumentarium() {
}

void Instrumentarium::addInstrument(const std::string& name, std::shared_ptr<Instrument> instrument) {
    mInstruments[name] = instrument;
}

std::shared_ptr<Instrument> Instrumentarium::getInstrument(const std::string& name) {
    if (mInstruments.find(name) != mInstruments.end()) {
        return mInstruments[name];
    } else {
        return nullptr;
    }
}

Instrumentarium::iterator Instrumentarium::begin() {
    return mInstruments.begin();
}

Instrumentarium::const_iterator Instrumentarium::begin() const {
    return mInstruments.begin();
}

Instrumentarium::iterator Instrumentarium::end() {
    return mInstruments.end();
}

Instrumentarium::const_iterator Instrumentarium::end() const {
    return mInstruments.end();
}