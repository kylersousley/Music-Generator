#include "score_editor_aux.h"

void listScoreWaveformsUI(ApplicationData& app_data) {
    Waveforms::iterator m;
    for(m = app_data.getScore().getWaveforms().begin(); m != app_data.getScore().getWaveforms().end(); m++) {
        app_data.getOutputStream() << m->first << " : " << m->second->getName() << " " << m->second->getTypeName() << " " << m->second->getAmplitude() << std::endl;
    }
}
void addScoreWaveformUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Waveform name: ");
    std::string type = app_data.getString("Waveform type: ");
    WaveformFactory waveformfactory;
    if (waveformfactory.validStringId(type)) {
        double amplitude = app_data.getDouble("Amplitude: ");
        std::shared_ptr<Waveform> waveform = waveformfactory.create(type, name);
        waveform->setAmplitude(amplitude);
        app_data.getScore().getWaveforms().addWaveform(name, waveform);
    } else {
        app_data.getOutputStream() << "Unable to create a waveform of type \'" << type << "\'." << std::endl;
    }
}
void editScoreWaveformUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Waveform name: ");
    if (app_data.getScore().getWaveforms().getWaveform(name)) {
        std::stringstream ss;
        ss << "Amplitude(" << app_data.getScore().getWaveforms().getWaveform(name)->getAmplitude() << "): ";
        std::string s = ss.str();
        double amplitude = app_data.getDouble(s);
        app_data.getScore().getWaveforms().getWaveform(name)->setAmplitude(amplitude);
    } else {
        app_data.getOutputStream() << "Unable to find a waveform with name \'" << name << "\'." << std::endl;
    }
}

void listScoreEnvelopesUI(ApplicationData& app_data) {
    Envelopes::iterator m;
    for(m = app_data.getScore().getEnvelopes().begin(); m != app_data.getScore().getEnvelopes().end(); m++) {
        app_data.getOutputStream() << m->first << " : " << m->second->getName() <<  " " << m->second->getTypeName() << " " << m->second->getMaximumAmplitude() << std::endl;
    }
}
void addScoreEnvelopeUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Envelope name: ");
    std::string type = app_data.getString("Envelope type: ");
    EnvelopeFactory envelopefactory;
    if (envelopefactory.validStringId(type)) {
        std::shared_ptr<Envelope> envelope = envelopefactory.create(type, name);
        std::shared_ptr<ADEnvelope> adEnv = std::dynamic_pointer_cast<ADEnvelope>(envelope);
        std::shared_ptr<ADSREnvelope> adsrEnv = std::dynamic_pointer_cast<ADSREnvelope>(envelope);
        //check AD first!!!!!!!!!
        if (adEnv) {
            double maxAmplitude = app_data.getDouble("Maximum amplitude: ");
            double aSeconds = app_data.getDouble("Attack seconds: ");
            adEnv->setMaximumAmplitude(maxAmplitude);
            adEnv->setAttackSeconds(aSeconds);
            app_data.getScore().getEnvelopes().addEnvelope(name, adEnv);
        } else if (adsrEnv) {
            double maxAmplitude = app_data.getDouble("Maximum amplitude: ");
            double aSeconds = app_data.getDouble("Attack seconds: ");
            double dSeconds = app_data.getDouble("Decay seconds: ");
            double sAmplitude = app_data.getDouble("Sustain amplitude: ");
            double rSeconds = app_data.getDouble("Release seconds: ");
            adsrEnv->setMaximumAmplitude(maxAmplitude);
            adsrEnv->setAttackSeconds(aSeconds);
            adsrEnv->setDecaySeconds(dSeconds);
            adsrEnv->setSustainAmplitude(sAmplitude);
            adsrEnv->setReleaseSeconds(rSeconds);
            app_data.getScore().getEnvelopes().addEnvelope(name, adsrEnv);
        }
    } else {
        app_data.getOutputStream() << "Unable to create an envelope of type \'" << type << "\'." << std::endl;
    }
}
void editScoreEnvelopeUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Envelope name: ");
    if (app_data.getScore().getEnvelopes().getEnvelope(name)) {
        std::shared_ptr<Envelope> envelope = app_data.getScore().getEnvelopes().getEnvelope(name);
        std::shared_ptr<ADEnvelope> adEnv = std::dynamic_pointer_cast<ADEnvelope>(envelope);
        std::shared_ptr<ADSREnvelope> adsrEnv = std::dynamic_pointer_cast<ADSREnvelope>(envelope);
        if (adEnv) {
            std::stringstream ss;
            ss << "Maximum amplitude(" << adEnv->getMaximumAmplitude() << "): ";
            std::string s = ss.str();
            double maxAmplitude = app_data.getDouble(s);
            adEnv->setMaximumAmplitude(maxAmplitude);
            ss.str("");
            ss << "Attack seconds(" << adEnv->getAttackSeconds() << "): ";
            s = ss.str();
            double aSeconds = app_data.getDouble(s);
            adEnv->setAttackSeconds(aSeconds);
        } else if (adsrEnv) {
            std::stringstream ss;
            ss << "Maximum amplitude(" << adsrEnv->getMaximumAmplitude() << "): ";
            std::string s = ss.str();
            double maxAmplitude = app_data.getDouble(s);
            adsrEnv->setMaximumAmplitude(maxAmplitude);
            ss.str("");

            ss << "Attack seconds(" << adsrEnv->getAttackSeconds() << "): ";
            s = ss.str();
            double aSeconds = app_data.getDouble(s);
            adsrEnv->setAttackSeconds(aSeconds);
            ss.str("");

            ss << "Decay seconds(" << adsrEnv->getDecaySeconds() << "): ";
            s = ss.str();
            double dSeconds = app_data.getDouble(s);
            adsrEnv->setDecaySeconds(dSeconds);

            ss.str("");
            ss << "Sustain amplitude(" << adsrEnv->getSustainAmplitude() << "): ";
            s = ss.str();
            double sAmplitude = app_data.getDouble(s);
            adsrEnv->setSustainAmplitude(sAmplitude);

            ss.str("");
            ss << "Release seconds(" << adsrEnv->getReleaseSeconds() << "): ";
            s = ss.str();
            double rSeconds = app_data.getDouble(s);
            adsrEnv->setReleaseSeconds(rSeconds);
        }
    } else {
        app_data.getOutputStream() << "Unable to find an envelope with name \'" << name << "\'." << std::endl;
    }
}

void listScoreInstrumentsUI(ApplicationData& app_data) {
    Instrumentarium::iterator m;
    for(m = app_data.getScore().getInstrumentarium().begin(); m != app_data.getScore().getInstrumentarium().end(); m++) {
        app_data.getOutputStream() << m->first << " : " << m->first << " : " << m->second->getWaveform()->getName() <<  " " << m->second->getEnvelope()->getName() << std::endl;
    }
}
void addScoreInstrumentUI(ApplicationData& app_data) {
    std::string I_name = app_data.getString("Instrument name: ");
    std::string W_name = app_data.getString("Waveform name: ");
    std::string E_name = app_data.getString("Envelope name: ");
    if (app_data.getScore().getWaveforms().getWaveform(W_name)) {
        if (app_data.getScore().getEnvelopes().getEnvelope(E_name)) {
            std::shared_ptr<Waveform> waveform = app_data.getScore().getWaveforms().getWaveform(W_name);
            std::shared_ptr<Envelope> envelope = app_data.getScore().getEnvelopes().getEnvelope(E_name);
            std::shared_ptr<Instrument> instrument = std::make_shared<Instrument>(I_name, waveform, envelope);
            app_data.getScore().getInstrumentarium().addInstrument(I_name, instrument);

        } else {
            app_data.getOutputStream() << E_name << " does not name an envelope in this application." << std::endl;
        }
    } else {
        app_data.getOutputStream() << W_name << " does not name a waveform in this application." << std::endl;
    }
}
void editScoreInstrumentUI(ApplicationData& app_data) {
    std::string I_name = app_data.getString("Instrument name: ");
    std::string W_name = app_data.getString("Waveform name: ");
    std::string E_name = app_data.getString("Envelope name: ");
    if (app_data.getScore().getInstrumentarium().getInstrument(I_name)) {
        if (app_data.getScore().getWaveforms().getWaveform(W_name)) {
            if (app_data.getScore().getEnvelopes().getEnvelope(E_name)) {
                std::shared_ptr<Waveform> waveform = app_data.getScore().getWaveforms().getWaveform(W_name);
                std::shared_ptr<Envelope> envelope = app_data.getScore().getEnvelopes().getEnvelope(E_name);
                std::shared_ptr<Instrument> instrument = app_data.getScore().getInstrumentarium().getInstrument(I_name);
                instrument->setWaveform(waveform);
                instrument->setEnvelope(envelope);
    
            } else {
                app_data.getOutputStream() << E_name << " does not name an envelope in this application." << std::endl;
            }
        } else {
            app_data.getOutputStream() << W_name << " does not name a waveform in this application." << std::endl;
        }

    } else {
        app_data.getOutputStream() << I_name << " does not name an instrument in this application." << std::endl;
    }
}

void readScoreUI(ApplicationData& app_data) {
    std::string filename = app_data.getString("Filename: ");
    std::ifstream input_file;
    input_file.open(filename);
    if(input_file.is_open()) {
        ScoreReader scoreReader;
        scoreReader.readScore(input_file, app_data.getScore());
    }
}
void writeScoreUI(ApplicationData& app_data) {
    std::string filename = app_data.getString("Filename: ");
    std::ofstream output_file;
    output_file.open(filename);
    if(output_file.is_open()) {
        ScoreWriter scoreWriter;
        scoreWriter.writeScore(output_file, app_data.getScore());
    } else {
        app_data.getOutputStream() << filename << " failed to open" << std::endl;
    }
}

void setScoreTimeSignatureUI(ApplicationData& app_data) {
    int beats_per_bar = app_data.getInteger("Beats per bar: ");
    int beat_value = app_data.getInteger("Beat value: ");
    app_data.getScore().getTimeSignature().setBeatsPerBar(beats_per_bar);
    app_data.getScore().getTimeSignature().setBeatValue(beat_value);
}
void setScoreTempoUI(ApplicationData& app_data) {
    double tempo = app_data.getDouble("Beats per minute: ");
    app_data.getScore().setTempo(tempo);
}

void setStaffInstrumentUI(ApplicationData& app) {
    std::string staff_name = app.getString("Staff name: ");
    std::string instrument_name = app.getString("Instrument name: ");
    auto instrument = app.getScore().getInstrumentarium().getInstrument(instrument_name);
    app.getScore().getStaff(staff_name).setInstrument(instrument);
}

void listScoreStavesUI(ApplicationData& app) {
    MusicalStaves::iterator m;
    for(m = app.getScore().getStaves().begin(); m != app.getScore().getStaves().end(); m++) {
        app.getOutputStream() << m->first << " " << m->second.getInstrument()->getName() << std::endl;
    }
}

void addStaffUI(ApplicationData& app) {
    std::string staff_name = app.getString("Staff name: ");
    std::string instrument_name = app.getString("Instrument name: ");
    MusicalStaff staff(staff_name, app.getScore().getInstrumentarium().getInstrument(instrument_name));
    app.getScore().addStaff(staff);
}

void removeStaffUI(ApplicationData& app) {
    std::string staff_name = app.getString("Staff name: ");
    MusicalStaff staff = app.getScore().getStaff(staff_name);
    app.getScore().removeStaff(staff);
}

void showStaffUI(ApplicationData& app) {
    std::string staff_name = app.getString("Staff name: ");
    auto staff = app.getScore().getStaff(staff_name);
    app.getOutputStream() << staff.getName() << " " << staff.getInstrument()->getName() << std::endl;
    for(unsigned int i = 0; i < staff.getNotes().size(); i++) {
        app.getOutputStream() << staff.getNotes()[i].getStart() << " " << staff.getNotes()[i].getNote().getDuration() << " " << staff.getNotes()[i].getNote().getName() << std::endl;
    }
    app.getOutputStream() << '\n';
}

void addStaffNoteUI(ApplicationData& app) {
    std::string staff_name = app.getString("Staff name: ");
    double start = app.getDouble("Start: ");
    std::string duration = app.getString("Duration: ");
    std::string note_name = app.getString("Note: ");
    Note note(note_name, duration);
    StaffNote staff_note(note, start);
    app.getScore().getStaff(staff_name).addNote(staff_note);
}

void renderScoreUI(ApplicationData& app) {
    std::string filename = app.getString("Filename: ");
    int samples_per_second = app.getInteger("Samples per second: ");
    int bits_per_sample = app.getInteger("Bits per sample: ");
    WavWriter wavWriter;
    wavWriter.writeWavFromScore(app.getScore(), samples_per_second, bits_per_sample, filename);
}

void addStaffNoteChordUI(ApplicationData& app) {
    std::string staff_name = app.getString("Staff name: ");
    double start = app.getDouble("Start: ");
    std::string duration = app.getString("Duration: ");
    std::string first_note = app.getString("First note: ");
    Note note1(first_note, duration);
    std::string second_note = note1.relativeNoteName(4);
    std::string third_note = note1.relativeNoteName(7);
    Note note2(second_note, duration);
    Note note3(third_note, duration);
    StaffNote staff_note1(note1, start);
    StaffNote staff_note2(note2, start);
    StaffNote staff_note3(note3, start);
    app.getScore().getStaff(staff_name).addNote(staff_note1);
    app.getScore().getStaff(staff_name).addNote(staff_note2);
    app.getScore().getStaff(staff_name).addNote(staff_note3);
}

void transposeStaffNotesUI(ApplicationData& app) {
    std::string staff_name = app.getString("Staff name: ");
    unsigned int semitones = app.getInteger("Semitones: ");
    std::string direction = app.getString("Direction[up or down]: ");
    auto& staff = app.getScore().getStaff(staff_name);
    for(unsigned int i = 0; i < staff.getNotes().size(); i++) {
        staff.getNotes()[i].getNote().transpose_note(semitones, direction);
    }
}

std::shared_ptr<Waveform> buildScoreSineWaveform(ApplicationData& app) {
    std::string name1 = "w1";
    std::string type1 = "sine";
    WaveformFactory waveformfactory;
    std::shared_ptr<Waveform> waveform1 = waveformfactory.create(type1, name1);
    waveform1->setAmplitude(1.0);
    app.getScore().getWaveforms().addWaveform(name1, waveform1);
    return waveform1;
}
std::shared_ptr<Waveform> buildScoreSquareWaveform(ApplicationData& app) {
    std::string name = "w2";
    std::string type = "square";
    WaveformFactory waveformfactory;
    std::shared_ptr<Waveform> waveform = waveformfactory.create(type, name);
    waveform->setAmplitude(1.0);
    app.getScore().getWaveforms().addWaveform(name, waveform);
    return waveform;
}
std::shared_ptr<Envelope> buildScoreADEnvelope(ApplicationData& app) {
    std::string name = "e1";
    std::string type = "AD";
    EnvelopeFactory envelopefactory;
    std::shared_ptr<Envelope> envelope = envelopefactory.create(type, name);
    std::shared_ptr<ADEnvelope> adEnv = std::dynamic_pointer_cast<ADEnvelope>(envelope);
    adEnv->setMaximumAmplitude(1.0);
    adEnv->setAttackSeconds(0.1);
    app.getScore().getEnvelopes().addEnvelope(name, adEnv);
    //std::shared_ptr<ADEnvelope> Env = std::dynamic_pointer_cast<Envelope>(adEnv);
    return envelope;
}
std::shared_ptr<Envelope> buildScoreADSREnvelope(ApplicationData& app) {
    std::string name = "e2";
    std::string type = "ADSR";
    EnvelopeFactory envelopefactory;
    std::shared_ptr<Envelope> envelope = envelopefactory.create(type, name);
    std::shared_ptr<ADSREnvelope> adsrEnv = std::dynamic_pointer_cast<ADSREnvelope>(envelope);
    adsrEnv->setMaximumAmplitude(1.0);
    adsrEnv->setAttackSeconds(0.05);
    adsrEnv->setDecaySeconds(0.05);
    adsrEnv->setSustainAmplitude(0.6);
    adsrEnv->setReleaseSeconds(0.1);
    app.getScore().getEnvelopes().addEnvelope(name, adsrEnv);
    return envelope;
}

void buildScoreInstrumentFromWaveformAndEnvelope(ApplicationData& app, std::shared_ptr<Waveform> w, std::shared_ptr<Envelope> e) {
    std::string name;
    name += w->getName();
    name += e->getName();
    std::shared_ptr<Instrument> instrument = std::make_shared<Instrument>(name, w, e);
    app.getScore().getInstrumentarium().addInstrument(name, instrument);
}
void buildScoreDefaultInstrumentsUI(ApplicationData& app) {
    std::shared_ptr<Waveform> w1 = buildScoreSineWaveform(app);
    std::shared_ptr<Waveform> w2 = buildScoreSquareWaveform(app);
    std::shared_ptr<Envelope> e1 = buildScoreADEnvelope(app);
    std::shared_ptr<Envelope> e2 = buildScoreADSREnvelope(app);
    buildScoreInstrumentFromWaveformAndEnvelope(app, w1, e1);
    buildScoreInstrumentFromWaveformAndEnvelope(app, w2, e2);
}

int register_score_editor_commands(ApplicationData& app_data) {
    register_menu_test_commands(app_data);
    app_data.addAction(ActionFunctionData("score-read", &readScoreUI, "Read score from file."));
    app_data.addAction(ActionFunctionData("score-write", &writeScoreUI, "Write score to score file."));
    app_data.addAction(ActionFunctionData("score-list-waveforms", &listScoreWaveformsUI, "List waveforms in the score."));
    app_data.addAction(ActionFunctionData("score-add-waveform", &addScoreWaveformUI, "Add waveform to the score."));
    app_data.addAction(ActionFunctionData("score-edit-waveform", &editScoreWaveformUI, "Edit waveform in the score."));
    app_data.addAction(ActionFunctionData("score-list-envelopes", &listScoreEnvelopesUI, "List envelopes in the score."));
    app_data.addAction(ActionFunctionData("score-add-envelope", &addScoreEnvelopeUI, "Add envelope to the score."));
    app_data.addAction(ActionFunctionData("score-edit-envelope", &editScoreEnvelopeUI, "Edit envelope in the score."));
    app_data.addAction(ActionFunctionData("score-list-instruments", &listScoreInstrumentsUI, "List instruments in the score."));
    app_data.addAction(ActionFunctionData("score-add-instrument", &addScoreInstrumentUI, "Add instrument to the score."));
    app_data.addAction(ActionFunctionData("score-edit-instrument", &editScoreInstrumentUI, "Edit instrument in the score."));
    app_data.addAction(ActionFunctionData("score-set-time-signature", &setScoreTimeSignatureUI, "Edit the time signature of a score."));
    app_data.addAction(ActionFunctionData("score-set-tempo", &setScoreTempoUI, "Edit the tempo of a score."));
    app_data.addAction(ActionFunctionData("score-staff-set-instrument", &setStaffInstrumentUI, "Change instrument assigned to a staff in the score."));
    app_data.addAction(ActionFunctionData("score-list-staves", &listScoreStavesUI, "List staves in the score."));
    app_data.addAction(ActionFunctionData("score-add-staff", &addStaffUI, "Add a staff to the score."));
    app_data.addAction(ActionFunctionData("score-show-staff", &showStaffUI, "Display staff details."));
    app_data.addAction(ActionFunctionData("score-staff-add-note", &addStaffNoteUI, "Add a note to a staff."));
    app_data.addAction(ActionFunctionData("score-render", &renderScoreUI, "Render score to wav file."));
    app_data.addAction(ActionFunctionData("score-remove-staff", &removeStaffUI, "Remove a staff from the score."));
    app_data.addAction(ActionFunctionData("score-staff-add-chord", &addStaffNoteChordUI, "Add a chord of notes to a staff."));
    app_data.addAction(ActionFunctionData("score-build-default-instruments", &buildScoreDefaultInstrumentsUI, "Build default waveforms, envelopes, and instrument in the score."));
    app_data.addAction(ActionFunctionData("score-transpose-staff", &transposeStaffNotesUI, "Transpose all notes in a staff."));
    app_data.addAction(ActionFunctionData("srd", &readScoreUI, "Short-cut for score-read."));
    app_data.addAction(ActionFunctionData("srn", &renderScoreUI, "Short-cut for score-render."));
    app_data.addAction(ActionFunctionData("st", &transposeStaffNotesUI, "Short-cut for score-transpose-staff."));
    return 0;
}
int score_editor(ApplicationData& app_data) {
    register_score_editor_commands(app_data);
    app_data.mainLoop();
    return 0;
}
