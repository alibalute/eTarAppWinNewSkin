#ifndef PERCUSSION_H
#define PERCUSSION_H
#include "mainwindowimpl.h"

bool percussionEnabled(int);
void percussion(int, int);
void loadProfilePercussion(char*);
void syncPercussion(int);
void setPercussionFor(int);

bool getPercussionValueFor(int);

#endif
