#ifndef SUSTAIN_H
#define SUSTAIN_H
#include "mainwindowimpl.h"

//bool sustainEnabled(int); //it is in mainWidowImpl.h now
//void sustain(int, int);  //moved to mainWidowImpl.h
void loadProfileSustain(char*);
void syncSustain(int);
//void setSustainFor(int);///moved to mainWidowImpl.h

bool getSustainValueFor(int);

#endif
