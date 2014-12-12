#ifndef SCALE_H
#define SCALE_H
#include "mainwindowimpl.h"

void loadProfileScaleTonic(char*, char*);
int getKeySigValue(int);
unsigned int quantizeToScale(unsigned int, int);
bool scaleOn(int);
void fillScale(int, int);

#endif