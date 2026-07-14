#ifndef _TIMESIGNATURE_H_
#define _TIMESIGNATURE_H_

class TimeSignature {
    public:
    TimeSignature();
    TimeSignature(const int beats_per_bar, const int beat_value);
    int getBeatsPerBar() const;
    int getBeatValue() const;
    void setBeatsPerBar(const int beats_per_bar);
    void setBeatValue(const int beat_value);

    private:
    int mBeatsPerBar;
    int mBeatValue;
};


#endif /* _TIMESIGNATURE_H_ */