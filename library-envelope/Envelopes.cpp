#include "Envelopes.h"

Envelopes::Envelopes() {
}

Envelopes::~Envelopes() {
}

void Envelopes::addEnvelope(const std::string& name, std::shared_ptr<Envelope> envelope) {
    mEnvelopes[name] = envelope;
}

std::shared_ptr<Envelope> Envelopes::getEnvelope(const std::string& name) {
    if (mEnvelopes.find(name) != mEnvelopes.end()) {
        return mEnvelopes[name];
    } else {
        return nullptr;
    }
}

void Envelopes::removeEnvelope(const std::string& name) {
    if (mEnvelopes.find(name) != mEnvelopes.end()) {
        mEnvelopes.erase(name);
    }
}

Envelopes::iterator Envelopes::begin() {
    return mEnvelopes.begin();
}

Envelopes::const_iterator Envelopes::begin() const {
    return mEnvelopes.begin();
}

Envelopes::iterator Envelopes::end() {
    return mEnvelopes.end();
}

Envelopes::const_iterator Envelopes::end() const {
    return mEnvelopes.end();
}

