#include "EnvelopeFactory.h"
#include <iostream>

const std::vector<std::string> EnvelopeFactory::EnvelopeName {"AD", "ADSR", "AR", "ADR", "error"};

std::unique_ptr<Envelope> EnvelopeFactory::create(EnvelopeId id, const std::string& name) {
    std::unique_ptr<Envelope> e;
    switch(id) {
        case EN_AD:
            e = std::make_unique<ADEnvelope>(name);
            break;
        case EN_ADSR:
            e = std::make_unique<ADSREnvelope>(name);
            break;
        case EN_AR:
            e = std::make_unique<AREnvelope>(name);
            break;
        case EN_ADR:
            e = std::make_unique<ADREnvelope>(name);
            break;
        case EN_ERROR:
        default:
            e = nullptr;
            break;
    }
    return e;
}

std::unique_ptr<Envelope> EnvelopeFactory::create(const std::string& id, const std::string& name) {
    EnvelopeId id_num = stringToEnvelopeId(id);
    return create(id_num, name);
}

EnvelopeFactory::EnvelopeId EnvelopeFactory::stringToEnvelopeId(const std::string& id) {
    int e_id;
    for (e_id = EN_AD; e_id < EN_ERROR; e_id++) {
        if (id == EnvelopeName[e_id]) {
            break;
        }
    }
    return static_cast<EnvelopeId>(e_id);
}

bool EnvelopeFactory::validStringId(const std::string& id) {
    return stringToEnvelopeId(id) != EN_ERROR;
}