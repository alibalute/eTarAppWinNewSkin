#ifndef FREQTABLE_H
#define FREQTABLE_H
#include "mainwindowimpl.h"

void getFreqTable(int, int);
unsigned int getPitchBend(unsigned int, int);
void setPitchBend(int);
void loadProfileFreqTable(char*);
int getFreqTableIndexFromName(char*);

#endif