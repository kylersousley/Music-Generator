#ifndef _WAVEFORM_TEST_AUX_H_
#define _WAVEFORM_TEST_AUX_H_
#include "ApplicationData.h"
#include "../library-waveform/SineWaveform.h"
#include "../library-waveform/SquareWaveform.h"
#include "wav_file_creator_aux.h"
#include <string>

void fill_audio_track_with_waveform(ApplicationData& app_data);
void fill_channels_with_waveforms(ApplicationData& app_data);
int waveform_test(ApplicationData& app_data);



#endif /*_WAVEFORM_TEST_AUX_H_*/