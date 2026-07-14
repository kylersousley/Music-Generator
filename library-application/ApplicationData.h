#ifndef _APPLICATIONDATA_H_
#define _APPLICATIONDATA_H_

#include "../library-audiofiles/AudioTrack.h"
#include "../library-audiofiles/WAVFile.h"
#include "MenuData.h"
#include <iostream>
#include <string>
#include <map>
#include <vector>
#include "ActionFunctionData.h"
#include "Envelopes.h"
#include "Waveforms.h"
#include "Instrumentarium.h"
#include "MusicalScore.h"

class ApplicationData {
public:
  ApplicationData(std::istream& input_stream, std::ostream& output_stream);

  int getInteger(const std::string& prompt);
  double getDouble(const std::string& prompt);
  std::string getString(const std::string& prompt);
  void promptUser(const std::string& prompt);

  std::istream& getInputStream();
  std::ostream& getOutputStream();

  AudioTrack& getAudioTrack();
  const AudioTrack& getAudioTrack() const;

  double getDoubleRegister(const unsigned int position) const;
  void setDoubleRegister(const unsigned int position, const double value);

  WAVFile& getWAVFile();
  const WAVFile& getWAVFile() const;
  std::vector<AudioTrack>& getChannels();
  const std::vector<AudioTrack>& getChannels() const;

  void addAction(const ActionFunctionData& action);
  void setDone(bool done);
  void printActionHelp();
  void clearToEOL();
  void takeAction(const std::string& choice);
  void mainLoop();

  Waveforms& getWaveforms();
  const Waveforms& getWaveforms() const;
  Envelopes& getEnvelopes();
  const Envelopes& getEnvelopes() const;
  Instrumentarium& getInstrumentarium();
  const Instrumentarium& getInstrumentarium() const;

  const MusicalScore& getScore() const;
  MusicalScore& getScore();

protected:
  std::istream& mInputStream;
  std::ostream& mOutputStream;
  AudioTrack audiotrack;
  std::vector<double> doubleRegisters;
  WAVFile mWAVFile;
  std::vector<AudioTrack> mChannels;

  bool mIsDone;
  MenuData mCommands_Supported;

  Waveforms mWaveforms;
  Envelopes mEnvelopes;
  Instrumentarium mInstrumentarium;

  MusicalScore mScore;


private:

};

#endif /* _APPLICATIONDATA_H_ */
