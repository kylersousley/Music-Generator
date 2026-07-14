#include "ScoreReader.h"

ScoreReader::ScoreReader() {}

ScoreReader::~ScoreReader() {}

void ScoreReader::readScore(std::istream& input_stream, MusicalScore& score) const {
    if(!input_stream) {
        return;
    }
    std::string word;
    input_stream >> word;
    if (word != "SCORE") {
        return;
    }
    while(word != "SCORE-END" && !input_stream.eof()) {
        input_stream >> word; //SCORE END?
        if(word == "WAVEFORM") {
            readWaveform(input_stream, score);
        } else if(word == "ENVELOPE") {
            readEnvelope(input_stream, score);
        } else if(word == "INSTRUMENT") {
            readInstrument(input_stream, score);
        } else if(word == "TIME-SIGNATURE") {
            int beats_per_bar, beat_value;
            input_stream >> beats_per_bar;
            input_stream >> beat_value;
            score.getTimeSignature().setBeatsPerBar(beats_per_bar);
            score.getTimeSignature().setBeatValue(beat_value);
        } else if(word == "TEMPO") {
            double tempo;
            input_stream >> tempo;
            score.setTempo(tempo);
        } else if(word == "STAFF") {
            MusicalStaff staff;
            readStaff(input_stream, score, staff);
            score.getStaves().addStaff(staff.getName(), staff);
        }
    }
}

std::shared_ptr<Waveform> ScoreReader::readWaveform(std::istream& input_stream, MusicalScore& score) const {
    std::string word, name, type;
    double amplitude = -1.0;
    input_stream >> name;
    input_stream >> type;
    if (score.getWaveforms().getWaveform(name)) {
        while (word != "WAVEFORM-END") {
            input_stream >> word;
            if (word == AMPLITUDE) {
                input_stream >> amplitude;
            } else if (word == "WAVEFORM-END") {
                return score.getWaveforms().getWaveform(name);
            } else {
                return nullptr;
            }
        }
        return nullptr;
    }
    WaveformFactory waveformfactory;
    std::shared_ptr<Waveform> waveform = waveformfactory.create(type, name);
    while(input_stream >> word) {
        if(word == AMPLITUDE) {
            input_stream >> amplitude;
            waveform->setAmplitude(amplitude);
        } else if(word == "WAVEFORM-END") {
            score.getWaveforms().addWaveform(name, waveform);
            return score.getWaveforms().getWaveform(name);
        } else {
            return nullptr;
        }
    }
    return nullptr;
}

std::shared_ptr<Envelope> ScoreReader::readEnvelope(std::istream& input_stream, MusicalScore& score) const {
    std::string word, name, type;
    double MaxAmplitude = -1.0;
    double AttackSeconds = -1.0;
    double DecaySeconds = -1.0;
    double SustainAmplitude = -1.0;
    double ReleaseSeconds = -1.0;
    input_stream >> name;
    input_stream >> type;
    if (score.getEnvelopes().getEnvelope(name)) {
        while (word != "ENVELOPE-END") {
            input_stream >> word;
            if (word == "ENVELOPE-END") {
                return score.getEnvelopes().getEnvelope(name);
            }
        }
        return nullptr;
    }
    EnvelopeFactory envelopefactory;
    std::shared_ptr<Envelope> envelope = envelopefactory.create(type, name);
    std::shared_ptr<ADEnvelope> adEnv = std::dynamic_pointer_cast<ADEnvelope>(envelope);
    std::shared_ptr<ADSREnvelope> adsrEnv = std::dynamic_pointer_cast<ADSREnvelope>(envelope);
    if (adEnv) {
        while(input_stream >> word) {
            if(word == MAXIMUM_AMPLITUDE) {
                input_stream >> MaxAmplitude;
                adEnv->setMaximumAmplitude(MaxAmplitude);
            } else if (word == ATTACK_SECONDS) {
                input_stream >> AttackSeconds;
                adEnv->setAttackSeconds(AttackSeconds);
            } else if(word == "ENVELOPE-END") {
                score.getEnvelopes().addEnvelope(name, envelope);
                return score.getEnvelopes().getEnvelope(name);
            } else {
                return nullptr;
            }
        }
    }
    if (adsrEnv) {
        while(input_stream >> word) {
            if(word == MAXIMUM_AMPLITUDE) {
                input_stream >> MaxAmplitude;
                adsrEnv->setMaximumAmplitude(MaxAmplitude);
            } else if (word == ATTACK_SECONDS) {
                input_stream >> AttackSeconds;
                adsrEnv->setAttackSeconds(AttackSeconds);
            } else if (word == DECAY_SECONDS) {
                input_stream >> DecaySeconds;
                adsrEnv->setDecaySeconds(DecaySeconds);
            } else if (word == SUSTAIN_AMPLITUDE) {
                input_stream >> SustainAmplitude;
                adsrEnv->setSustainAmplitude(SustainAmplitude);
            } else if (word == RELEASE_SECONDS) {
                input_stream >> ReleaseSeconds;
                adsrEnv->setReleaseSeconds(ReleaseSeconds);
            } else if(word == "ENVELOPE-END") {
                score.getEnvelopes().addEnvelope(name, envelope);
                return score.getEnvelopes().getEnvelope(name);
            } else {
                return nullptr;
            }
        }
    }
    return nullptr;
}
std::shared_ptr<Instrument> ScoreReader::readInstrument(std::istream& input_stream, MusicalScore& score) const {
    std::string word, name;
    input_stream >> name;
    if (score.getInstrumentarium().getInstrument(name)) {
        while (word != "INSTRUMENT-END") {
            input_stream >> word;
            if (word == "INSTRUMENT-END") {
                return score.getInstrumentarium().getInstrument(name);
            }
        }
        return nullptr;
    }
    std::shared_ptr<Waveform> waveform;
    std::shared_ptr<Envelope> envelope;
    while (input_stream >> word) {
        if (word == "WAVEFORM") {
            waveform = readWaveform(input_stream, score);
            if (!waveform) {
                return nullptr;
            }
        } else if (word == "ENVELOPE") {
            envelope = readEnvelope(input_stream, score);
            if (!envelope) {
                return nullptr;
            }
        } else if (word == "INSTRUMENT-END" && waveform && envelope) {
            std::shared_ptr<Instrument> instrument = std::make_shared<Instrument>(name, waveform, envelope);
            score.getInstrumentarium().addInstrument(name, instrument);
            return score.getInstrumentarium().getInstrument(name);
        } else {
            return nullptr;
        }
    }
    return nullptr;
}

void ScoreReader::readStaff(std::istream& is, MusicalScore& score, MusicalStaff& staff) const {
    if(staff.getNotes().size() != 0) {
        return;
    }
    std::string word, staff_name, instrument_name, full_note;
    is >> staff_name;
    is >> instrument_name;
    if(!score.getInstrumentarium().getInstrument(instrument_name)) {
        return;
    }
    staff.setInstrument(score.getInstrumentarium().getInstrument(instrument_name));
    staff.setName(staff_name);
    while(is >> word) {
        if(word == "STAFF-END") {
            return;
        }
        double start = std::stod(word);
        is >> full_note;
        Note note(full_note);
        StaffNote staff_note(note, start);
        staff.addNote(staff_note);
    }
}
