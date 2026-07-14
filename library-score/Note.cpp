#include "Note.h"

static const std::vector<std::string> g_names1 = {"C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"};
static const std::vector<std::string> g_names2 = {"C", "Db", "D", "Eb", "E", "F", "Gb", "G", "Ab", "A", "Bb", "B"};
std::unordered_map<std::string, int> noteToIndex = {
    {"C", 0}, {"C#", 1}, {"Db", 1},
    {"D", 2}, {"D#", 3}, {"Eb", 3},
    {"E", 4}, {"Fb", 4}, {"E#", 5},
    {"F", 5}, {"F#", 6}, {"Gb", 6},
    {"G", 7}, {"G#", 8}, {"Ab", 8},
    {"A", 9}, {"A#", 10}, {"Bb", 10},
    {"B", 11}, {"Cb", 11}, {"B#", 0}
};

Note::Note()
    : mNoteName(""), mDuration(0) {}

Note::Note(const std::string& full_note)
    : mNoteName(""), mDuration(0) {
        set(full_note);
    }

Note::Note(const std::string& name, const double& duration)
    : mNoteName(name), mDuration(duration) {}

Note::Note(const std::string& name, const std::string& duration_str)
    : mNoteName(name), mDuration(0) {
        setDuration(duration_str);
    }

const std::string& Note::getName() const {
    return mNoteName;
}

const double& Note::getDuration() const {
    return mDuration;
}

double Note::getFrequency() const {
    double frequency = Frequency::getFrequency(mNoteName);
    if (frequency) {
        return frequency;
    } else {
        return 0.0;
    }
}

void Note::setName(const std::string& name) {
    if (Frequency::getFrequency(name)) {
        mNoteName = name;
    }
}

void Note::setDuration(const double duration) {
    if (duration > 0) {
        mDuration = duration;
    }
}

void Note::setDuration(const std::string& duration_str) {
    double current_duration = 0.0;
    for (unsigned int i = 0; i < duration_str.size(); i++) {
        if (duration_str[i] == 'w') {
            current_duration += WHOLE_NOTE;
        } else if (duration_str[i] == 'h') {
            current_duration += HALF_NOTE;
        } else if (duration_str[i] == 'q') {
            current_duration += QUARTER_NOTE;
        } else if (duration_str[i] == 'e') {
            current_duration += EIGHTH_NOTE;
        } else if (duration_str[i] == 's') {
            current_duration += SIXTEENTH_NOTE;
        } else if (duration_str[i] == '.') {
            current_duration *= 1.5;
        } else if (duration_str[i] == 't') {
            current_duration *= 1.0/3.0;
        } else if (duration_str[i] == 'i') {
            mDuration += current_duration;
            current_duration = 0.0;
            continue;
        }
    }
    mDuration += current_duration;
    /* if (duration_str[0] == 'w') {
        if (duration_str.size() == 2) {
            if (duration_str[1] == '.') {
                mDuration = WHOLE_NOTE;
                mDuration *= 1.5;
            } else if (duration_str[1] == 't') {
                mDuration = WHOLE_NOTE;
                mDuration *= 1.0 / 3.0;
            }
        } else {
            if (duration_str.size() == 1) {
                mDuration = WHOLE_NOTE;
            }
        }

    } else if (duration_str[0] == 'h') {
        if (duration_str.size() == 2) {
            if (duration_str[1] == '.') {
                mDuration = HALF_NOTE;
                mDuration *= 1.5;
            } else if (duration_str[1] == 't') {
                mDuration = HALF_NOTE;
                mDuration *= 1.0 / 3.0;
            }
        } else {
            if (duration_str.size() == 1) {
                mDuration = HALF_NOTE;
            }
        }
    
    } else if (duration_str[0] == 'q') {
        if (duration_str.size() == 2) {
            if (duration_str[1] == '.') {
                mDuration = QUARTER_NOTE;
                mDuration *= 1.5;
            } else if (duration_str[1] == 't') {
                mDuration = QUARTER_NOTE;
                mDuration *= 1.0 / 3.0;
            }
        } else {
            if (duration_str.size() == 1) {
                mDuration = QUARTER_NOTE;
            }
        }

    } else if (duration_str[0] == 'e') {
        if (duration_str.size() == 2) {
            if (duration_str[1] == '.') {
                mDuration = EIGHTH_NOTE;
                mDuration *= 1.5;
            } else if (duration_str[1] == 't') {
                mDuration = EIGHTH_NOTE;
                mDuration *= 1.0 / 3.0;
            }
        } else {
            if (duration_str.size() == 1) {
                mDuration = EIGHTH_NOTE;
            }
        }

    } else if (duration_str[0] == 's') {
        if (duration_str.size() == 2) {
            if (duration_str[1] == '.') {
                mDuration = SIXTEENTH_NOTE;
                mDuration *= 1.5;
            } else if (duration_str[1] == 't') {
                mDuration = SIXTEENTH_NOTE;
                mDuration *= 1.0 / 3.0;
            }
        } else {
            if (duration_str.size() == 1) {
                mDuration = SIXTEENTH_NOTE;
            }
        }

    } */
    std::cout << duration_str << " " << mDuration << std::endl;
}

void Note::set(const std::string& full_note) {
    std::string name, duration;
    splitString(full_note, name, duration);
    setDuration(duration);
    setName(name);
}

void Note::splitString(const std::string& full_note, std::string& name, std::string& duration) {
    if (full_note[full_note.size() - 2] == '#' || full_note[full_note.size() - 2] == 'b') {
        duration = full_note;
        name = full_note.substr(full_note.size() - 3, full_note.size());
    } else {
        duration = full_note;
        name = full_note.substr(full_note.size() - 2, full_note.size());
    }
    /* if (full_note[1] == 't' || full_note[1] == '.') {
        duration = full_note.substr(0, 2);
        name = full_note.substr(2, full_note.size());
    } else {
        duration = full_note[0];
        name = full_note.substr(1, full_note.size());
    } */
}

std::ostream& operator<<(std::ostream& output_stream, const Note& note) {
    output_stream << note.getDuration() << " " << note.getName() << "(" << note.getFrequency() << ")";
    return output_stream;
}

std::string Note::keyName() const {
    std::string note_name;
    if (mNoteName.size() == 2) {
        note_name = mNoteName[0];
    } else {
        note_name = mNoteName.substr(0, 2);
    }
    return note_name;
}
int Note::octaveNumber() const {
    int octave;
    if (mNoteName.size() == 2) {
        octave = mNoteName[1] - '0';
        //octave = std::stoi(mNoteName.substr(1,1));
    } else {
        octave = mNoteName[2] - '0';
        //octave = std::stoi(mNoteName.substr(2));
    }
    return octave;
}
unsigned int Note::findKeyPosition() const {
    std::string key_name = Note::keyName();
    //int position = -1;
    auto it = noteToIndex.find(key_name);
    if (it != noteToIndex.end()) {
        return it->second;
    }

    throw std::invalid_argument("Unknown key name: " + key_name);
    /*for(unsigned int i = 0; i < g_names1.size(); i++) {
        if(key_name == g_names1[i]) {
            position = i;
            break;
        }
    }
    if(position == -1) {
        return g_names1.size();
    }
    return position;*/
}
std::string Note::relativeNoteName(unsigned int semitones) const {
    int octave = Note::octaveNumber();
    unsigned int position = Note::findKeyPosition();
    std::string relative_note_name;
    for(unsigned int i = 0; i < semitones; i++) {
        position += 1;
        if(position >= g_names1.size()) {
            position = 0;
            octave += 1;
        }
    }
    relative_note_name += g_names1[position];
    relative_note_name += std::to_string(octave);
    return relative_note_name;
}

void Note::transpose_note(unsigned int semitones, std::string direction) {
    int octave = Note::octaveNumber();
    int position = Note::findKeyPosition();
    std::string transposed_note;
    if (direction == "up") {
        for(unsigned int i = 0; i < semitones; i++) {
            position += 1;
            if(static_cast<unsigned int>(position) >= g_names1.size()) {
                position = 0;
                octave += 1;
            }
        }
    } else if (direction == "down") {
        for(unsigned int i = 0; i < semitones; i++) {
            position -= 1;
            if(position < 0) {
                position = g_names1.size() - 1;
                octave -= 1;
            }
        }
    }
    transposed_note += g_names1[position];
    transposed_note += std::to_string(octave);
    setName(transposed_note);
    //return transposed_note;
}
