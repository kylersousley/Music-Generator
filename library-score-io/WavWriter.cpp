#include "WavWriter.h"

WavWriter::WavWriter() {}

WavWriter::~WavWriter() {}

void WavWriter::writeWavFromScore(const MusicalScore& score, const int samples_per_second, const int bits_per_sample, const std::string& wav_filename) const {
    WAVFile wavFile(samples_per_second, bits_per_sample);
    std::vector<AudioTrack> channels(score.getStaves().size());
    score.renderWavChannels(samples_per_second, channels);
    wavFile.writeFile(wav_filename, channels);
}