#ifndef _INSTRUMENTARIUM_H_
#define _INSTRUMENTARIUM_H_
#include "Instrument.h"
#include <string>
#include <map>
#include <memory>

class Instrumentarium {
    public:
    typedef std::map<std::string, std::shared_ptr<Instrument>>::iterator iterator;
    typedef std::map<std::string, std::shared_ptr<Instrument>>::const_iterator const_iterator;

    Instrumentarium();
    virtual ~Instrumentarium();
    void addInstrument(const std::string& name, std::shared_ptr<Instrument> instrument);
    std::shared_ptr<Instrument> getInstrument(const std::string& name);
    iterator begin();
    const_iterator begin() const;
    iterator end();
    const_iterator end() const;
    
    private:
    std::map<std::string, std::shared_ptr<Instrument>> mInstruments;
};


#endif /* _INSTRUMENTARIUM_H_ */