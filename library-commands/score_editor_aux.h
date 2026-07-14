#ifndef _SCORE_EDITOR_AUX_H_
#define _SCORE_EDITOR_AUX_H_
#include "ApplicationData.h"
#include "WaveformFactory.h"
#include "menu_test_aux.h"
#include "ScoreReader.h"
#include "ScoreWriter.h"
#include "Note.h"
#include "WavWriter.h"
#include <sstream>

void listScoreWaveformsUI(ApplicationData& app_data);
void addScoreWaveformUI(ApplicationData& app_data);
void editScoreWaveformUI(ApplicationData& app_data);

void listScoreEnvelopesUI(ApplicationData& app_data);
void addScoreEnvelopeUI(ApplicationData& app_data);
void editScoreEnvelopeUI(ApplicationData& app_data);

void listScoreInstrumentsUI(ApplicationData& app_data);
void addScoreInstrumentUI(ApplicationData& app_data);
void editScoreInstrumentUI(ApplicationData& app_data);

void readScoreUI(ApplicationData& app_data);
void writeScoreUI(ApplicationData& app_data);

void setScoreTimeSignatureUI(ApplicationData& app_data);
void setScoreTempoUI(ApplicationData& app_data);

void setStaffInstrumentUI(ApplicationData& app);
void listScoreStavesUI(ApplicationData& app);
void addStaffUI(ApplicationData& app);
void showStaffUI(ApplicationData& app);
void addStaffNoteUI(ApplicationData& app);
void removeStaffUT(ApplicationData& app);
void renderScoreUI(ApplicationData& app);
void addStaffNoteChordUI(ApplicationData& app);
void transposeStaffNotesUI(ApplicationData& app);

std::shared_ptr<Waveform> buildScoreSineWaveform(ApplicationData& app);
std::shared_ptr<Waveform> buildScoreSquareWaveform(ApplicationData& app);
std::shared_ptr<Envelope> buildScoreADEnvelope(ApplicationData& app);
std::shared_ptr<Envelope> buildScoreADSREnvelope(ApplicationData& app);
void buildScoreInstrumentFromWaveformAndEnvelope(ApplicationData& app, std::shared_ptr<Waveform> w, std::shared_ptr<Envelope> e);
void buildScoreDefaultInstrumentsUI(ApplicationData& app);

int register_score_editor_commands(ApplicationData& app_data);
int score_editor(ApplicationData& app_data);

#endif /* _SCORE_EDITOR_AUX_H_ */