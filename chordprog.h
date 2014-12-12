#ifndef CHORDPROG_H
#define CHORDPROG_H
#include "config.h"

void queueChord();
void newChord();
void playChordProg();
void saveChordProg();
void undoChordProg();
void saveChordNote(unsigned int, unsigned int, unsigned int);
void saveChordLastNote(unsigned int, unsigned int, unsigned int);

void *chordPlayThread(void *);

#endif