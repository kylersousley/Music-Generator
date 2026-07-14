#include "ApplicationData.h"
#include <string>
#include <iostream>
#include <cmath>
#include <vector>

ApplicationData::ApplicationData(std::istream& input_stream, std::ostream& output_stream) 
  : mInputStream(input_stream), mOutputStream(output_stream), audiotrack(), doubleRegisters(5), mWAVFile(1, 8), mChannels(0), mIsDone(false), mCommands_Supported() {
}

int ApplicationData::getInteger(const std::string& prompt) {
  int value{};
  promptUser(prompt);
  mInputStream >> value;
  return value;
}

double ApplicationData::getDouble(const std::string& prompt) {
  double value{};
  promptUser(prompt);
  mInputStream >> value;
  return value;
}

std::string ApplicationData::getString(const std::string& prompt) {
  std::string value;
  promptUser(prompt);
  mInputStream >> value;
  return value;
}

void ApplicationData::promptUser(const std::string& prompt) {
  mOutputStream << prompt;
}

AudioTrack& ApplicationData::getAudioTrack() {
  return audiotrack;
}

const AudioTrack& ApplicationData::getAudioTrack() const {
  return audiotrack;
}

std::istream& ApplicationData::getInputStream() {
  return mInputStream;
}
std::ostream& ApplicationData::getOutputStream() {
  return mOutputStream;
}

double ApplicationData::getDoubleRegister(const unsigned int position) const {
  if (position < doubleRegisters.size()) {
    return doubleRegisters[position];
  }
  return -INFINITY;
}
void ApplicationData::setDoubleRegister(const unsigned int position, const double value) {
  if (position < doubleRegisters.size()) {
    doubleRegisters[position] = value;
  }
}

WAVFile& ApplicationData::getWAVFile() {
  return mWAVFile;
}
const WAVFile& ApplicationData::getWAVFile() const {
  return mWAVFile;
}
std::vector<AudioTrack>& ApplicationData::getChannels() {
  return mChannels;
}
const std::vector<AudioTrack>& ApplicationData::getChannels() const {
  return mChannels;
}

void ApplicationData::addAction(const ActionFunctionData& action) {
  mCommands_Supported.addAction(action);
}
void ApplicationData::setDone(bool done) {
  mIsDone = done;
}
void ApplicationData::printActionHelp() {
  mCommands_Supported.printActionHelp(mOutputStream);
}
void ApplicationData::clearToEOL() {
  char c = 0;
  while (!mInputStream.eof() && c != '\n') {
    mInputStream.read(&c, 1);
  }
}
void ApplicationData::takeAction(const std::string& choice) {
  if (mCommands_Supported.actionExists(choice)) {
    ActionFunctionData::ActionFunctionType function = mCommands_Supported.getAction(choice).getFunction();
    ApplicationData d = ApplicationData(mInputStream, mOutputStream);
    function(*this);
  } else {
    mOutputStream << "Unknown action \'" << choice << "\'. Use \'help\' for a list of valid actions" << "\n";
    clearToEOL();
  }
}
void ApplicationData::mainLoop() {
  while (mInputStream.good() && mIsDone == false) {
    std::string choice = getString("Choice? ");
    takeAction(choice);
  }
}

Waveforms& ApplicationData::getWaveforms() {
  return mWaveforms;
}
const Waveforms& ApplicationData::getWaveforms() const {
  return mWaveforms;
}
Envelopes& ApplicationData::getEnvelopes() {
  return mEnvelopes;
}
const Envelopes& ApplicationData::getEnvelopes() const {
  return mEnvelopes;
}
Instrumentarium& ApplicationData::getInstrumentarium() {
  return mInstrumentarium;
}
const Instrumentarium& ApplicationData::getInstrumentarium() const {
  return mInstrumentarium;
}

const MusicalScore& ApplicationData::getScore() const {
  return mScore;
}
MusicalScore& ApplicationData::getScore() {
  return mScore;
}

