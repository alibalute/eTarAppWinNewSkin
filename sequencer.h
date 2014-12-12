#ifndef SEQUENCER_H
#define SEQUENCER_H
#include "mainwindowimpl.h"

#ifdef sequencer
void parseMidiFile(std::string);
void seq_callback(unsigned int time, fluid_event_t* event, fluid_sequencer_t* seq, void* data);
void sendNoteOn(int chan, short key, short vel, unsigned int dTime);
void sendNoteOff(int chan, short key, unsigned int dTime);
void sendPitchBend(int chan, int pitch, unsigned int dTime);
void createSeq();
void changeSeqVolume(int seqGain);
#endif

#endif