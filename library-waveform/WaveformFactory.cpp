#include "WaveformFactory.h"
#include "SineWaveform.h"
#include "SquareWaveform.h"
#include <iostream>

const std::vector<std::string> WaveformFactory::WaveformName {"sine", "square", "error"};

std::unique_ptr<Waveform> WaveformFactory::create(WaveformId id, const std::string& name) {
    std::unique_ptr<Waveform> w;
    switch(id) {
        case WF_SINE:
            w = std::make_unique<SineWaveform>(name);
            break;
        case WF_SQUARE:
            w = std::make_unique<SquareWaveform>(name);
            break;
        case WF_ERROR:
        default:
            w = nullptr;
            break;
    }
    return w;
}

std::unique_ptr<Waveform> WaveformFactory::create(const std::string& id, const std::string& name) {
    WaveformId id_num = stringToWaveformId(id);
    return create(id_num, name);
}

WaveformFactory::WaveformId WaveformFactory::stringToWaveformId(const std::string& id) {
    int w_id;
    for (w_id = WF_SINE; w_id < WF_ERROR; w_id++) {
        if (id == WaveformName[w_id]) {
            break;
        }
    }
    return static_cast<WaveformId>(w_id);
}

bool WaveformFactory::validStringId(const std::string& id) {
    return stringToWaveformId(id) != WF_ERROR;
}


