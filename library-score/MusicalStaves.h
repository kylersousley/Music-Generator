#ifndef _MUSICALSTAVES_H_
#define _MUSICALSTAVES_H_
#include <map>
#include <string>
#include "MusicalStaff.h"

class MusicalStaves {
    public:
    MusicalStaves();
    virtual ~MusicalStaves();
    void addStaff(const std::string& name, const MusicalStaff& staff);
    void removeStaff(const std::string& name);
    MusicalStaff& getStaff(const std::string& name);
    const MusicalStaff& getStaff(const std::string& name) const;
    unsigned int size() const;
    typedef std::map<std::string, MusicalStaff>::iterator iterator;
    typedef std::map<std::string, MusicalStaff>::const_iterator const_iterator;
    iterator begin();
    const_iterator begin() const;
    iterator end();
    const_iterator end() const;

    private:
    std::map<std::string, MusicalStaff> mStaves;
};



#endif /* _MUSICALSTAVES_H_ */