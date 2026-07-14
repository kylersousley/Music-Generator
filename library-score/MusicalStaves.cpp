#include "MusicalStaves.h"

MusicalStaves::MusicalStaves() {}

MusicalStaves::~MusicalStaves() {}

void MusicalStaves::addStaff(const std::string& name, const MusicalStaff& staff) {
    mStaves[name] = staff;
}

void MusicalStaves::removeStaff(const std::string& name) {
    mStaves.erase(name);
}

MusicalStaff& MusicalStaves::getStaff(const std::string& name) {
    if(mStaves.find(name) != mStaves.end()) {
        return mStaves[name];
    } else {
        static MusicalStaff dummy;
        return dummy;
    }
}

const MusicalStaff& MusicalStaves::getStaff(const std::string& name) const {
    if(mStaves.find(name) != mStaves.end()) {
        return mStaves.at(name);
    } else {
        static MusicalStaff dummy;
        return dummy;
    }
}

unsigned int MusicalStaves::size() const {
    return mStaves.size();
}

MusicalStaves::iterator MusicalStaves::begin() {
    return mStaves.begin();
}

MusicalStaves::const_iterator MusicalStaves::begin() const {
    return mStaves.begin();
}

MusicalStaves::iterator MusicalStaves::end() {
    return mStaves.end();
}

MusicalStaves::const_iterator MusicalStaves::end() const {
    return mStaves.end();
}