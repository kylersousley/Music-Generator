#include "StaffNote.h"

StaffNote::StaffNote()
    : mNote(), mPosition(0.0) {}

StaffNote::StaffNote(const Note& note, const double start)
    : mNote(note), mPosition(start) {}

Note& StaffNote::getNote() {
    return mNote;
}

const Note& StaffNote::getNote() const {
    return mNote;
}

double StaffNote::getStart() const {
    return mPosition;
}

void StaffNote::setStart(const double start) {
    if(start >= 0) {
        mPosition = start;
    }
}

std::ostream& operator<<(std::ostream& os, const StaffNote& staff_note) {
    //os << staff_note.getStart() << " " << staff_note.getNote().getName() << " " << staff_note.getNote().getDuration();
    os << staff_note.getStart() << " " << staff_note.getNote();
    return os;
}