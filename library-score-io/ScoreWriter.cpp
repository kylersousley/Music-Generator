#include "ScoreWriter.h"

ScoreWriter::ScoreWriter() {}

ScoreWriter::~ScoreWriter() {}

void ScoreWriter::writeScore(std::ostream& output_stream, const MusicalScore& score) const {
    Instrumentarium::const_iterator Im;
    Envelopes::const_iterator Em;
    Waveforms::const_iterator Wm;
    MusicalStaves::const_iterator MSm;
    output_stream << "SCORE" << std::endl;
    output_stream << "  TIME-SIGNATURE" << " " << score.getTimeSignature().getBeatsPerBar() << " " << score.getTimeSignature().getBeatValue() << std::endl;
    output_stream << "  TEMPO" << " " << score.getTempo() << "\n" << std::endl;
    for (Wm = score.getWaveforms().begin(); Wm != score.getWaveforms().end(); Wm++) {
        writeWaveform(output_stream, score, *Wm->second);
    }
    for (Em = score.getEnvelopes().begin(); Em != score.getEnvelopes().end(); Em++) {

        writeEnvelope(output_stream, score, *Em->second);
    }
    for (Im = score.getInstrumentarium().begin(); Im != score.getInstrumentarium().end(); Im++) {
        writeInstrument(output_stream, score, *Im->second);
    }
    for (MSm = score.getStaves().begin(); MSm != score.getStaves().end(); MSm++) {
        writeStaff(output_stream, score, MSm->second);
    }
    output_stream << "SCORE-END" << std::endl;
}
void ScoreWriter::writeInstrument(std::ostream& output_stream, const MusicalScore& score, const Instrument& instrument) const {
    output_stream << "  INSTRUMENT" << " " << instrument.getName() << std::endl;
    writeWaveform(output_stream, score, *instrument.getWaveform());
    writeEnvelope(output_stream, score, *instrument.getEnvelope());
    output_stream << "  INSTRUMENT-END" << "\n" << std::endl;
}
void ScoreWriter::writeWaveform(std::ostream& output_stream, const MusicalScore& score, const Waveform& waveform) const {
    output_stream << "    WAVEFORM" << " " << waveform.getName() << " " << waveform.getTypeName() << std::endl;
    output_stream << "      " << AMPLITUDE << " " << waveform.getAmplitude() << std::endl;
    output_stream << "    WAVEFORM-END" << "\n" << std::endl;
}
void ScoreWriter::writeEnvelope(std::ostream& output_stream, const MusicalScore& score, const Envelope& envelope) const {
    output_stream << "    ENVELOPE" << " " << envelope.getName() << " " << envelope.getTypeName() << std::endl;
    if (envelope.getTypeName() == "AD") {
        const ADEnvelope adEnv = static_cast<const ADEnvelope&>(envelope);
        output_stream << "      " << MAXIMUM_AMPLITUDE << " " << adEnv.getMaximumAmplitude() << std::endl;
        output_stream << "      " << ATTACK_SECONDS << " " << adEnv.getAttackSeconds() << std::endl;
    } else if (envelope.getTypeName() == "ADSR") {
        const ADSREnvelope adsrEnv = static_cast<const ADSREnvelope&>(envelope);
        output_stream << "      " << MAXIMUM_AMPLITUDE << " " << adsrEnv.getMaximumAmplitude() << std::endl;
        output_stream << "      " << ATTACK_SECONDS << " " << adsrEnv.getAttackSeconds() << std::endl;
        output_stream << "      " << DECAY_SECONDS << " " << adsrEnv.getDecaySeconds() << std::endl;
        output_stream << "      " << SUSTAIN_AMPLITUDE << " " << adsrEnv.getSustainAmplitude() << std::endl;
        output_stream << "      " << RELEASE_SECONDS << " " << adsrEnv.getReleaseSeconds() << std::endl;
    }
    output_stream << "    ENVELOPE-END" << "\n" << std::endl;
}

void ScoreWriter::writeStaff(std::ostream& os, const MusicalScore& score, const MusicalStaff& staff) const {
    os << "  STAFF" << " " << staff.getName() << " " << staff.getInstrument()->getName() << std::endl;
    for(unsigned int i = 0; i < staff.getNotes().size(); i++) {
        writeStaffNote(os, score, staff.getNotes()[i]);
    }
    os << "  STAFF-END" << '\n' << std::endl;
}

void ScoreWriter::writeStaffNote(std::ostream& os, const MusicalScore& score, const StaffNote& staff_note) const {
    os << "    " << staff_note.getStart() << " " << formatNote(staff_note.getNote()) << std::endl;
}

std::string ScoreWriter::getDurationLetter(const double duration) const {
    std::string duration_letter;
    if(duration >= 0.124/2 && duration <= 0.126/2) {
        duration_letter = "s";
    } else if(duration >= 0.124 && duration <= 0.126) {
        duration_letter = "e";
    } else if(duration >= 0.24 && duration <= 0.26) {
        duration_letter = "q";
    } else if(duration >= 0.4 && duration <= 0.6) {
        duration_letter = "h";
    } else {
        duration_letter = "w";
    }
    return duration_letter;
}

std::string ScoreWriter::formatNote(const Note& note) const {
    std::string duration_letter = getDurationLetter(note.getDuration());
    std::string note_name = note.getName();
    std::string full_note = duration_letter + note_name;
    return full_note;
}
