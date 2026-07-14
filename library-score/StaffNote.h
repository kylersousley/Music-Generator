#ifndef _STAFFNOTE_H_
#define _STAFFNOTE_H_
#include "Note.h"
#include <iostream>
#include <string>

class StaffNote {
    public:
    StaffNote();
    StaffNote(const Note& note, const double start);
    Note& getNote();
    const Note& getNote() const;
    double getStart() const;
    void setStart(const double start);

    private:
    Note mNote;
    double mPosition;
};

std::ostream& operator<<(std::ostream& os, const StaffNote& staff_note);

#endif /* _STAFFNOTE_H_ */