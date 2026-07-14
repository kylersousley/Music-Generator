#ifndef _MUSICALSTAFF_H_
#define _MUSICALSTAFF_H_
#include <string>
#include <iostream>
#include "Instrument.h"
#include "StaffNote.h"
#include "TimeSignature.h"
//#include "AudioTrack.h"
#include <memory>

class MusicalStaff {
    public:
    MusicalStaff();
    MusicalStaff(std::shared_ptr<Instrument> instrument);
    MusicalStaff(const std::string& name, std::shared_ptr<Instrument> instrument);
    MusicalStaff(const MusicalStaff& src);
    virtual ~MusicalStaff();
    MusicalStaff& operator=(const MusicalStaff& rhs) = default;
    virtual std::string toString() const;
    const std::string& getName() const;
    void setName(const std::string& name);
    std::shared_ptr<Instrument> getInstrument();
    std::shared_ptr<const Instrument> getInstrument() const;
    void setInstrument(std::shared_ptr<Instrument> instrument);
    void addNote(const StaffNote& note);
    std::vector<StaffNote>& getNotes();
    const std::vector<StaffNote>& getNotes() const;
    double getDurationInWholeNotes() const;
    void render(const TimeSignature& time_signature, const double tempo, const int samples_per_second, AudioTrack& track) const;

    private:
    std::string mName;
    std::shared_ptr<Instrument> mInstrument;
    std::vector<StaffNote> mNotes;
};

std::ostream& operator<<(std::ostream& output_stream, const MusicalStaff& staff);

#endif /* _MUSICALSTAFF_H_ */