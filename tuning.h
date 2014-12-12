#ifndef TUNING_H
#define TUNING_H
#include "mainwindowimpl.h"

void loadProfileTuning(char*);
int getOctave(char*);
int getIndexFromName(char*);
void updateProfileTuning(int, int, int);
void syncTuning(int);
int *getCurrentTuning();
QString *getCurrentOctaves();
void fillCurOct(int);

#endif