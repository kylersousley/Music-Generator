#include "MusicalStaff.h"

MusicalStaff::MusicalStaff()
    : mName(""), mInstrument(nullptr), mNotes() {}

MusicalStaff::MusicalStaff(std::shared_ptr<Instrument> instrument)
    : mName(""), mInstrument(instrument), mNotes() {}

MusicalStaff::MusicalStaff(const std::string& name, std::shared_ptr<Instrument> instrument)
    : mName(name), mInstrument(instrument), mNotes() {}

MusicalStaff::MusicalStaff(const MusicalStaff& src) 
    : mName(src.getName()), mInstrument(std::const_pointer_cast<Instrument>(src.getInstrument())), mNotes(src.getNotes()) {}

MusicalStaff::~MusicalStaff() {}

std::string MusicalStaff::toString() const {
    std::string format = "";
    format += mName;
    format += " ";
    format += mInstrument->getName();
    return format;
}

const std::string& MusicalStaff::getName() const {
    return mName;
}

void MusicalStaff::setName(const std::string& name) {
    mName = name;
}

std::shared_ptr<Instrument> MusicalStaff::getInstrument() {
    return mInstrument;
}

std::shared_ptr<const Instrument> MusicalStaff::getInstrument() const {
    return mInstrument;
}

void MusicalStaff::setInstrument(std::shared_ptr<Instrument> instrument) {
    mInstrument = instrument;
}

void MusicalStaff::addNote(const StaffNote& note) {
    mNotes.push_back(note);
}

std::vector<StaffNote>& MusicalStaff::getNotes() {
    return mNotes;
}

const std::vector<StaffNote>& MusicalStaff::getNotes() const {
    return mNotes;
}

double MusicalStaff::getDurationInWholeNotes() const {
    double note_end;
    double largest_end = 0;
    for(unsigned int i = 0; i < mNotes.size(); i++) {
        note_end = mNotes[i].getStart() + mNotes[i].getNote().getDuration();
        if(note_end > largest_end) {
            largest_end = note_end;
        }
    }
    return largest_end;
}

void MusicalStaff::render(const TimeSignature& time_signature, const double tempo, const int samples_per_second, AudioTrack& track) const {
    double seconds_per_whole_note = time_signature.getBeatValue() * 60.0 / tempo;
    track.setSize(samples_per_second, getDurationInWholeNotes() * seconds_per_whole_note);
    for(unsigned int i = 0; i < mNotes.size(); i++) {
        AudioTrack tempTrack;
        double duration = mNotes[i].getNote().getDuration() * seconds_per_whole_note;
        tempTrack.setSamplesPerSecond(samples_per_second);
        tempTrack.setSeconds(mNotes[i].getNote().getDuration() * seconds_per_whole_note);
        mInstrument->generateSamples(mNotes[i].getNote().getFrequency(), duration, samples_per_second, tempTrack);
        track.addAt(tempTrack, mNotes[i].getStart() * seconds_per_whole_note);
    }
}

std::ostream& operator<<(std::ostream& output_stream, const MusicalStaff& staff) {
    output_stream << staff.toString();
    return output_stream;
}