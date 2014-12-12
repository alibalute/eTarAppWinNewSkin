#ifndef RECORDING_H
#define RECORDING_H
#include "mainwindowimpl.h"

bool recordingOn();
bool recPlaybackOn();

void writeNoteOn(unsigned int, unsigned int, int);
void writeNoteOff(unsigned int, unsigned int, int);
void writePitchBend(unsigned int, int);
void writeProgramChange(unsigned int, int);
void writeSustainEvent(bool, int);

void writeChordOn(unsigned int, unsigned int);
void writeChordOff(unsigned int, unsigned int);

void createMidiFile();

void setChordFlag(bool);
unsigned int getTimeInMsec();
float convertToTicks(int);
int getKeyValue();
void changePlaybackVolume(int);
fluid_synth_t* getPlaybackSynth();

#endif