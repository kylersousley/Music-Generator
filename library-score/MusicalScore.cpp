#include "MusicalScore.h"

MusicalScore::MusicalScore()
    : mWaveforms(), mEnvelopes(), mInstruments(), mTimeSignature(), mTempo(100) {}

MusicalScore::MusicalScore(const TimeSignature& time_signature, const double tempo)
    : mWaveforms(), mEnvelopes(), mInstruments(), mTimeSignature(time_signature), mTempo(tempo) {}

Waveforms& MusicalScore::getWaveforms() {
    return mWaveforms;
}
const Waveforms& MusicalScore::getWaveforms() const {
    return mWaveforms;
}
Envelopes& MusicalScore::getEnvelopes() {
    return mEnvelopes;
}
const Envelopes& MusicalScore::getEnvelopes() const {
    return mEnvelopes;
}
Instrumentarium& MusicalScore::getInstrumentarium() {
    return mInstruments;
}
const Instrumentarium& MusicalScore::getInstrumentarium() const {
    return mInstruments;
}
TimeSignature& MusicalScore::getTimeSignature() {
    return mTimeSignature;
}
const TimeSignature& MusicalScore::getTimeSignature() const {
    return mTimeSignature;
}
double MusicalScore::getTempo() const {
    return mTempo;
}
void MusicalScore::setTempo(const double tempo) {
    if (tempo > 0) {
        mTempo = tempo;
    }
}

void MusicalScore::addStaff(const MusicalStaff& staff) {
    mMusicalStaves.addStaff(staff.getName(), staff);
}

void MusicalScore::removeStaff(const MusicalStaff& staff) {
    mMusicalStaves.removeStaff(staff.getName());
}

MusicalStaff& MusicalScore::getStaff(const std::string& name) {
    return mMusicalStaves.getStaff(name);
}

const MusicalStaff& MusicalScore::getStaff(const std::string& name) const {
    return mMusicalStaves.getStaff(name);
}

MusicalStaves& MusicalScore::getStaves() {
    return mMusicalStaves;
}

const MusicalStaves& MusicalScore::getStaves() const {
    return mMusicalStaves;
}

void MusicalScore::renderStaff(const MusicalStaff& staff, const int samples_per_second, AudioTrack& track) const {
    staff.render(mTimeSignature, mTempo, samples_per_second, track);
}


void MusicalScore::renderStaves(const int samples_per_second, std::map<std::string, AudioTrack>& tracks) const {
    for (const auto& [name, staff] : mMusicalStaves) {
        AudioTrack track;
        renderStaff(staff,samples_per_second, track);
        tracks[name] = track;
    }
    //std::map<std::string, AudioTrack>::iterator m;
    //for(m = tracks.begin(); m != tracks.end(); m++) {
        //AudioTrack track;
        //std::cout << "in the loop" << mMusicalStaves.getStaff(m->first) << std::endl;
        //renderStaff(mMusicalStaves.getStaff(m->first), samples_per_second, track);
        //tracks[m->first] = track;
   // }
}

void MusicalScore::renderWavChannels(const int samples_per_second, std::vector<AudioTrack>& channels) const {
    MusicalStaves::const_iterator m;
    std::map<std::string, AudioTrack> tracks;
    int i = 0;
    for(m = mMusicalStaves.begin(); m != mMusicalStaves.end(); m++) {
        AudioTrack track;
        tracks[m->first] = track;
        i++;
    }
    channels.resize(tracks.size());
    std::map<std::string, AudioTrack>::iterator mT;
    renderStaves(samples_per_second, tracks);
    i = 0;
    for(mT = tracks.begin(); mT != tracks.end(); mT++) {
        channels[i] = tracks[mT->first];
        i++;
    }
}

