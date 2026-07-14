#ifndef _ENVELOPES_H_
#define _ENVELOPES_H_
#include "Envelope.h"
#include <string>
#include <map>
#include <memory>

class Envelopes {
    public:
    typedef std::map<std::string, std::shared_ptr<Envelope>>::iterator iterator;
    typedef std::map<std::string, std::shared_ptr<Envelope>>::const_iterator const_iterator;

    Envelopes();
    virtual ~Envelopes();
    void addEnvelope(const std::string& name, std::shared_ptr<Envelope> envelope);
    void removeEnvelope(const std::string& name);
    std::shared_ptr<Envelope> getEnvelope(const std::string& name);
    iterator begin();
    const_iterator begin() const;
    iterator end();
    const_iterator end() const;
    
    private:
    std::map<std::string, std::shared_ptr<Envelope>> mEnvelopes;
};


#endif /* _ENVELOPES_H_ */