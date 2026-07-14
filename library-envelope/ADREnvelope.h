#ifndef _ADRENVELOPE_H_
#define _ADRENVELOPE_H_
#include "ADSREnvelope.h"

class ADREnvelope : public ADSREnvelope {
    public:
    ADREnvelope(const std::string& name);
    ADREnvelope(const std::string& name, const double maximum_amplitude, const double attack_seconds, const double sustain_amplitude, const double release_seconds);
    virtual ~ADREnvelope();
    void generateAmplitudes(const double seconds, const int samples_per_second, AudioTrack& track) const;

};


#endif /* _ADRENVELOPE_H_ */