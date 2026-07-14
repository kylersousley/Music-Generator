#include "instrument_designer_aux.h"

void listWaveformsUI(ApplicationData& app_data) {
    Waveforms::iterator m;
    for(m = app_data.getWaveforms().begin(); m != app_data.getWaveforms().end(); m++) {
        app_data.getOutputStream() << m->first << " : " << m->second->getName() << " " << m->second->getTypeName() << " " << m->second->getAmplitude() << std::endl;
    }
}

void addWaveformUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Waveform name: ");
    std::string type = app_data.getString("Waveform type: ");
    WaveformFactory waveformfactory;
    if (waveformfactory.validStringId(type)) {
        double amplitude = app_data.getDouble("Amplitude: ");
        std::shared_ptr<Waveform> waveform = waveformfactory.create(type, name);
        waveform->setAmplitude(amplitude);
        app_data.getWaveforms().addWaveform(name, waveform);
    } else {
        app_data.getOutputStream() << "Unable to create a waveform of type \'" << type << "\'." << std::endl;
    }
}

void editWaveformUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Waveform name: ");
    if (app_data.getWaveforms().getWaveform(name)) {
        std::stringstream ss;
        ss << "Amplitude(" << app_data.getWaveforms().getWaveform(name)->getAmplitude() << "): ";
        std::string s = ss.str();
        double amplitude = app_data.getDouble(s);
        app_data.getWaveforms().getWaveform(name)->setAmplitude(amplitude);
    } else {
        app_data.getOutputStream() << "Unable to find a waveform with name \'" << name << "\'." << std::endl;
    }
}

void listEnvelopesUI(ApplicationData& app_data) {
    Envelopes::iterator m;
    for(m = app_data.getEnvelopes().begin(); m != app_data.getEnvelopes().end(); m++) {
        app_data.getOutputStream() << m->first << " : " << m->second->getName() <<  " " << m->second->getTypeName() << " " << m->second->getMaximumAmplitude() << std::endl;
    }
}

void addEnvelopeUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Envelope name: ");
    std::string type = app_data.getString("Envelope type: ");
    EnvelopeFactory envelopefactory;
    if (envelopefactory.validStringId(type)) {
        std::shared_ptr<Envelope> envelope = envelopefactory.create(type, name);
        std::shared_ptr<ADEnvelope> adEnv = std::dynamic_pointer_cast<ADEnvelope>(envelope);
        std::shared_ptr<AREnvelope> arEnv = std::dynamic_pointer_cast<AREnvelope>(envelope);
        std::shared_ptr<ADREnvelope> adrEnv = std::dynamic_pointer_cast<ADREnvelope>(envelope);
        std::shared_ptr<ADSREnvelope> adsrEnv = std::dynamic_pointer_cast<ADSREnvelope>(envelope);
        //check AD first!!!!!!!!!
        if (adEnv) {
            double maxAmplitude = app_data.getDouble("Maximum amplitude: ");
            double aSeconds = app_data.getDouble("Attack seconds: ");
            adEnv->setMaximumAmplitude(maxAmplitude);
            adEnv->setAttackSeconds(aSeconds);
            app_data.getEnvelopes().addEnvelope(name, adEnv);
        } else if (arEnv) {
            double maxAmplitude = app_data.getDouble("Maximum amplitude: ");
            double aSeconds = app_data.getDouble("Attack seconds: ");
            double sAmplitude = app_data.getDouble("Sustain amplitude: ");
            double rSeconds = app_data.getDouble("Release seconds: ");
            arEnv->setMaximumAmplitude(maxAmplitude);
            arEnv->setAttackSeconds(aSeconds);
            arEnv->setSustainAmplitude(sAmplitude);
            arEnv->setReleaseSeconds(rSeconds);
            app_data.getEnvelopes().addEnvelope(name, arEnv);
        } else if (adrEnv) {
            double maxAmplitude = app_data.getDouble("Maximum amplitude: ");
            double aSeconds = app_data.getDouble("Attack seconds: ");
            double sAmplitude = app_data.getDouble("Sustain amplitude: ");
            double rSeconds = app_data.getDouble("Release seconds: ");
            adrEnv->setMaximumAmplitude(maxAmplitude);
            adrEnv->setAttackSeconds(aSeconds);
            adrEnv->setSustainAmplitude(sAmplitude);
            adrEnv->setReleaseSeconds(rSeconds);
            app_data.getEnvelopes().addEnvelope(name, adrEnv);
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
            app_data.getEnvelopes().addEnvelope(name, adsrEnv);
        }
    } else {
        app_data.getOutputStream() << "Unable to create an envelope of type \'" << type << "\'." << std::endl;
    }
}

void editEnvelopeUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Envelope name: ");
    if (app_data.getEnvelopes().getEnvelope(name)) {
        std::shared_ptr<Envelope> envelope = app_data.getEnvelopes().getEnvelope(name);
        std::shared_ptr<ADEnvelope> adEnv = std::dynamic_pointer_cast<ADEnvelope>(envelope);
        //std::shared_ptr<AREnvelope> arEnv = std::dynamic_pointer_cast<AREnvelope>(envelope);
        std::shared_ptr<ADREnvelope> adrEnv = std::dynamic_pointer_cast<ADREnvelope>(envelope);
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
        } else if (adrEnv) {
            std::stringstream ss;
            ss << "Maximum amplitude(" << adrEnv->getMaximumAmplitude() << "): ";
            std::string s = ss.str();
            double maxAmplitude = app_data.getDouble(s);
            adrEnv->setMaximumAmplitude(maxAmplitude);
            ss.str("");

            ss << "Attack seconds(" << adrEnv->getAttackSeconds() << "): ";
            s = ss.str();
            double aSeconds = app_data.getDouble(s);
            adrEnv->setAttackSeconds(aSeconds);

            ss.str("");
            ss << "Sustain amplitude(" << adrEnv->getSustainAmplitude() << "): ";
            s = ss.str();
            double sAmplitude = app_data.getDouble(s);
            adrEnv->setSustainAmplitude(sAmplitude);

            ss.str("");
            ss << "Release seconds(" << adrEnv->getReleaseSeconds() << "): ";
            s = ss.str();
            double rSeconds = app_data.getDouble(s);
            adrEnv->setReleaseSeconds(rSeconds);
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
void removeEnvelopeUI(ApplicationData& app_data) {
    std::string name = app_data.getString("Envelope name: ");
    if (app_data.getEnvelopes().getEnvelope(name)) {
        app_data.getEnvelopes().removeEnvelope(name);
    } else {
        app_data.getOutputStream() << "Unable to find an envelope with name \'" << name << "\'." << std::endl;
    }
}

void listInstrumentsUI(ApplicationData& app_data) {
    Instrumentarium::iterator m;
    for(m = app_data.getInstrumentarium().begin(); m != app_data.getInstrumentarium().end(); m++) {
        app_data.getOutputStream() << m->first << " : " << m->second->getWaveform()->getName() <<  " " << m->second->getEnvelope()->getName() << std::endl;
    }
}

void addInstrumentUI(ApplicationData& app_data) {
    std::string I_name = app_data.getString("Instrument name: ");
    std::string W_name = app_data.getString("Waveform name: ");
    std::string E_name = app_data.getString("Envelope name: ");
    if (app_data.getWaveforms().getWaveform(W_name)) {
        if (app_data.getEnvelopes().getEnvelope(E_name)) {
            std::shared_ptr<Waveform> waveform = app_data.getWaveforms().getWaveform(W_name);
            std::shared_ptr<Envelope> envelope = app_data.getEnvelopes().getEnvelope(E_name);
            std::shared_ptr<Instrument> instrument = std::make_shared<Instrument>(I_name, waveform, envelope);
            app_data.getInstrumentarium().addInstrument(I_name, instrument);

        } else {
            app_data.getOutputStream() << E_name << " does not name an envelope in this application." << std::endl;
        }
    } else {
        app_data.getOutputStream() << W_name << " does not name a waveform in this application." << std::endl;
    }
}

void editInstrumentUI(ApplicationData& app_data) {
    std::string I_name = app_data.getString("Instrument name: ");
    std::string W_name = app_data.getString("Waveform name: ");
    std::string E_name = app_data.getString("Envelope name: ");
    if (app_data.getInstrumentarium().getInstrument(I_name)) {
        if (app_data.getWaveforms().getWaveform(W_name)) {
            if (app_data.getEnvelopes().getEnvelope(E_name)) {
                std::shared_ptr<Waveform> waveform = app_data.getWaveforms().getWaveform(W_name);
                std::shared_ptr<Envelope> envelope = app_data.getEnvelopes().getEnvelope(E_name);
                std::shared_ptr<Instrument> instrument = app_data.getInstrumentarium().getInstrument(I_name);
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

void put_frequency_in_register(ApplicationData& app_data) {
    double frequency = app_data.getDouble("Frequency: ");
    app_data.setDoubleRegister(0, frequency);
}

void recordInstrumentNoteUI(ApplicationData& app_data) {
    std::string I_name = app_data.getString("Instrument name: ");
    if (app_data.getInstrumentarium().getInstrument(I_name)) {
        std::shared_ptr<Instrument> instrument = app_data.getInstrumentarium().getInstrument(I_name);
        put_frequency_in_register(app_data);
        fill_audio_track_from_instrument(app_data, instrument);
        app_data.getChannels().resize(2);
        app_data.getChannels()[0] = app_data.getAudioTrack();
        app_data.getChannels()[1] = app_data.getAudioTrack();
        save_wav_file(app_data);

    } else {
        app_data.getOutputStream() << I_name << " does not name an instrument in this application." << std::endl;
    }
}

int register_instrument_designer_commands(ApplicationData& app_data) {
    register_menu_test_commands(app_data);
    app_data.addAction(ActionFunctionData("list-waveforms", &listWaveformsUI, "List waveforms in the inventory."));
    app_data.addAction(ActionFunctionData("add-waveform", &addWaveformUI, "Add waveform to the inventory."));
    app_data.addAction(ActionFunctionData("edit-waveform", &editWaveformUI, "Edit waveform in the inventory."));
    app_data.addAction(ActionFunctionData("list-envelopes", &listEnvelopesUI, "List envelopes in the inventory."));
    app_data.addAction(ActionFunctionData("add-envelope", &addEnvelopeUI, "Add envelope to the inventory."));
    app_data.addAction(ActionFunctionData("remove-envelope", &removeEnvelopeUI, "Remove envelope from the inventory."));
    app_data.addAction(ActionFunctionData("edit-envelope", &editEnvelopeUI, "Edit envelope in the inventory."));
    app_data.addAction(ActionFunctionData("list-instruments", &listInstrumentsUI, "List instruments in the inventory."));
    app_data.addAction(ActionFunctionData("add-instrument", &addInstrumentUI, "Add instrument to the inventory."));
    app_data.addAction(ActionFunctionData("edit-instrument", &editInstrumentUI, "Edit instrument in the inventory."));
    app_data.addAction(ActionFunctionData("record-instrument-note", &recordInstrumentNoteUI, "Record a note for an instrument to a WAV file."));
    app_data.addAction(ActionFunctionData("configure-audio-track-and-wav-file", &configure_audio_track_and_wav_file, "Configure meta data for the audio track and WAV file."));
    app_data.addAction(ActionFunctionData("display-audio-track-and-wav-file-meta-data", &display_audio_track_and_wav_file_meta_data, "Display meta data configured in the audio track and WAV file."));
    return 0;
}

int instrument_designer(ApplicationData& app_data) {
    register_instrument_designer_commands(app_data);
    app_data.mainLoop();
    return 0;
}

void display_audio_track_and_wav_file_meta_data(ApplicationData& app_data) {
    app_data.getOutputStream() << "Audio track Samples/Second: " << app_data.getAudioTrack().getSamplesPerSecond() << '\n';
    app_data.getOutputStream() << "Audio track Seconds: " << app_data.getAudioTrack().getSeconds() << '\n';
    app_data.getOutputStream() << "WAV file Samples/Second: " << app_data.getWAVFile().getSamplesPerSecond() << '\n';
    app_data.getOutputStream() << "WAV file Bits/Sample: " << app_data.getWAVFile().getBitsPerSample() << '\n';
}
