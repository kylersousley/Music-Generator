#ifndef _ENVELOPE_TEST_AUX_H_
#define _ENVELOPE_TEST_AUX_H_
#include "ApplicationData.h"
#include "../library-envelope/ADSREnvelope.h"
#include "../library-envelope/ADEnvelope.h"
#include "wav_file_creator_aux.h"
#include "audio_track_creator_aux.h"

void fill_audio_track_with_envelope(ApplicationData& app_data);
int envelope_test(ApplicationData& app_data);


#endif /* _ENVELOPE_TEST_AUX_H_ */