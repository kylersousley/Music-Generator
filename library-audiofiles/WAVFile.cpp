#include "WAVFile.h"
#include "endian_io.h"
#include <string>
#include <cmath>

WAVFile::WAVFile(int samples_per_second, int bits_per_sample)
    : mSamples_Per_Second(0), mBits_Per_Sample(0), mData_Subchunk_Position() {
        setSamplesPerSecond(samples_per_second);
        setBitsPerSample(bits_per_sample);
    }

int WAVFile::getSamplesPerSecond() const {
    return mSamples_Per_Second;
}
int WAVFile::getBitsPerSample() const {
    return mBits_Per_Sample;
}

void WAVFile::setSamplesPerSecond(const int samples_per_second) {
    if (samples_per_second >= 1) {
        mSamples_Per_Second = samples_per_second;
    }
}
void WAVFile::setBitsPerSample(const int bits_per_sample) {
    if (bits_per_sample % 8 == 0 && bits_per_sample > 0 && bits_per_sample <= 32) {
        mBits_Per_Sample = bits_per_sample;
    }
}

void WAVFile::open(const std::string& filename, std::ofstream& output_stream) {
    output_stream.open(filename, std::ios::binary);
}
void WAVFile::writeRIFFHeader(std::ostream& output_stream) {
    big_endian_io::write_string(output_stream, "RIFF");
    little_endian_io::write_4_bytes(output_stream, 0);
    big_endian_io::write_string(output_stream, "WAVE");
}
void WAVFile::writeFMTSubchunk(std::ostream& output_stream) {
    big_endian_io::write_string(output_stream, "fmt ");
    little_endian_io::write_4_bytes(output_stream, 16);
    little_endian_io::write_2_bytes(output_stream, 1);
    little_endian_io::write_2_bytes(output_stream, 2);
    little_endian_io::write_4_bytes(output_stream, mSamples_Per_Second);
    int bytes_per_second = mSamples_Per_Second * 2 * mBits_Per_Sample / 8; 
    little_endian_io::write_4_bytes(output_stream, bytes_per_second);
    int bytes_per_sample = 2 * mBits_Per_Sample / 8;
    little_endian_io::write_2_bytes(output_stream, bytes_per_sample);
    little_endian_io::write_2_bytes(output_stream, mBits_Per_Sample);
}
void WAVFile::writeDataSubchunkHeader(std::ostream& output_stream) {
    big_endian_io::write_string(output_stream, "data");
    little_endian_io::write_4_bytes(output_stream, 0);
    mData_Subchunk_Position = output_stream.tellp();
}
void WAVFile::writeOneTrackData(std::ostream& output_stream, const double track_data, int maximum_amplitude, int bytes_per_sample) {
    int value = track_data * maximum_amplitude;
    if (bytes_per_sample == 1) {
        little_endian_io::write_1_bytes(output_stream, value);
    } else if (bytes_per_sample == 2) {
        little_endian_io::write_2_bytes(output_stream, value);
    } else if (bytes_per_sample == 3) {
        little_endian_io::write_3_bytes(output_stream, value);
    } else if (bytes_per_sample == 4) {
        little_endian_io::write_4_bytes(output_stream, value);
    }
}
void WAVFile::writeTracks(std::ostream& output_stream, const std::vector<AudioTrack>& tracks) {
    unsigned int tracks_size = tracks.size();
    unsigned int maximum_amplitude = (1 << (mBits_Per_Sample - 1)) - 1;
    unsigned int bytes_per_sample = mBits_Per_Sample / 8;
    if (tracks_size == 2) {
        unsigned int individual_track_size1 = tracks[0].getSize();
        unsigned int individual_track_size2 = tracks[1].getSize();
        if (individual_track_size1 == individual_track_size2) {
            for (unsigned int i = 0; i < individual_track_size1; i++) {
                double track_data = tracks[0].getValue(i);
                writeOneTrackData(output_stream, track_data, maximum_amplitude, bytes_per_sample);

                track_data = tracks[1].getValue(i);
                writeOneTrackData(output_stream, track_data, maximum_amplitude, bytes_per_sample);
            }
        }
    }
}
void WAVFile::writeSizes(std::ostream& output_stream) {
   unsigned int current_position = output_stream.tellp();
   int RIFF_goto_position = 4;
   output_stream.seekp(RIFF_goto_position);
   int RIFF_size = current_position - 8;
   little_endian_io::write_4_bytes(output_stream, RIFF_size);

   int data_goto_position = mData_Subchunk_Position - 4;
   output_stream.seekp(data_goto_position);
   int data_size = current_position - mData_Subchunk_Position;
   little_endian_io::write_4_bytes(output_stream, data_size);
}
void WAVFile::close(std::ofstream& output_stream) {
    if (output_stream.is_open()) {
        output_stream.close();
    }
}

void WAVFile::writeFile(std::ostream& output_stream, const std::vector<AudioTrack>& tracks) {
    mData_Subchunk_Position = 0;
    writeRIFFHeader(output_stream);
    writeFMTSubchunk(output_stream);
    writeDataSubchunkHeader(output_stream);
    writeTracks(output_stream, tracks);
    writeSizes(output_stream);
}
void WAVFile::writeFile(const std::string& filename, const std::vector<AudioTrack>& tracks) {
    std::ofstream output_stream;
    open(filename, output_stream);
    writeFile(output_stream, tracks);
    close(output_stream);
}