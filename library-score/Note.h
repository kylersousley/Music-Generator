#ifndef _NOTE_H_
#define _NOTE_H_
#include <string>
#include <iostream>
#include <vector>
#include <unordered_map>
#include "Frequency.h"

constexpr double SIXTEENTH_NOTE = 0.0625;
constexpr double EIGHTH_NOTE = 0.125;
constexpr double QUARTER_NOTE = 0.25;
constexpr double HALF_NOTE = 0.50;
constexpr double WHOLE_NOTE = 1.00;

class Note {
    public:
    Note();
    Note(const std::string& full_note);
    Note(const std::string& name, const double& duration);
    Note(const std::string& name, const std::string& duration_str);
    const std::string& getName() const;
    const double& getDuration() const;
    double getFrequency() const;
    void setName(const std::string& name);
    void setDuration(const double duration);
    void setDuration(const std::string& duration_str);
    void set(const std::string& full_note);

    std::string keyName() const;
    int octaveNumber() const;
    unsigned int findKeyPosition() const;
    std::string relativeNoteName(unsigned int semitones) const;
    void transpose_note(unsigned int semitones, std::string direction);

    protected:
    void splitString(const std::string& full_note, std::string& name, std::string& duration);

    private:
    std::string mNoteName;
    double mDuration;
};

std::ostream& operator<<(std::ostream& output_stream, const Note& note);

#endif /* _NOTE_H_ */