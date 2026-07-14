#include "Frequency.h"

double Frequency::trt = std::pow(2.0, 1.0 / 12.0);
std::map<std::string, double> Frequency::smFrequencies = Frequency::generateFrequencies();

double Frequency::getFrequency(const std::string& note) {
    if (smFrequencies.find(note) != smFrequencies.end()) {
        return smFrequencies[note];
    } else {
        return 0.0;
    }
}

double Frequency::computeFactor(const unsigned int& octaves, const unsigned int& keys) {
    return std::pow(2, octaves) * std::pow(trt, keys);
}

double Frequency::moveLeft(const double& frequency, const unsigned int& octaves, const unsigned int& keys) {
    return frequency / computeFactor(octaves, keys);
}

double Frequency::moveRight(const double& frequency, const unsigned int& octaves, const unsigned int& keys) {
    return frequency * computeFactor(octaves, keys);
}

std::map<std::string, double> Frequency::generateFrequencies() {
    std::map<std::string, double> frequencies;
    double note_freq;
    double A4 = 440.0;
    frequencies["A4"] = A4;
    double C0 = moveLeft(A4, 4, 9);
    frequencies["C0"] = C0;
    for (int i = 0; i <= 9; i++) {
        std::string str = std::to_string(i);
        std::string str2 = std::to_string(i + 1);
        std::string note = std::string("C") + str;

        note_freq = moveRight(C0, i, 0);
        frequencies[note] = note_freq;

        note = std::string("C#") + str;
        note_freq = moveRight(note_freq, 0, 1);
        frequencies[note] = note_freq;

        note = std::string("Db") + str;
        frequencies[note] = note_freq;

        note = std::string("D") + str;
        note_freq = moveRight(note_freq, 0, 1);
        frequencies[note] = note_freq;

        note = std::string("D#") + str;
        note_freq = moveRight(note_freq, 0, 1);
        frequencies[note] = note_freq;

        note = std::string("Eb") + str;
        frequencies[note] = note_freq;

        note = std::string("E") + str;
        note_freq = moveRight(note_freq, 0, 1);
        frequencies[note] = note_freq;

        note = std::string("F") + str;
        note_freq = moveRight(note_freq, 0, 1);
        frequencies[note] = note_freq;

        note = std::string("F#") + str;
        note_freq = moveRight(note_freq, 0, 1);
        frequencies[note] = note_freq;

        note = std::string("Gb") + str;
        frequencies[note] = note_freq;

        note = std::string("G") + str;
        note_freq = moveRight(note_freq, 0, 1);
        frequencies[note] = note_freq;

        note = std::string("G#") + str;
        note_freq = moveRight(note_freq, 0, 1);
        frequencies[note] = note_freq;

        note = std::string("Ab") + str;
        frequencies[note] = note_freq;

        note = std::string("A") + str;
        note_freq = moveRight(note_freq, 0, 1);
        frequencies[note] = note_freq;

        note = std::string("A#") + str;
        note_freq = moveRight(note_freq, 0, 1);
        frequencies[note] = note_freq;

        note = std::string("Bb") + str;
        frequencies[note] = note_freq;

        note = std::string("B") + str;
        note_freq = moveRight(note_freq, 0, 1);
        frequencies[note] = note_freq;

        if (i != 9) {
            note = std::string("C") + str2;
            note_freq = moveRight(note_freq, 0, 1);
            frequencies[note] = note_freq;
        }
    }
    return frequencies;
}