#ifndef SETTINGS_H
#define SETTINGS_H
#include "mainwindowimpl.h"

void synchronizeWithEtar(int);
void loadProfileQTones(char*);
void loadProfileTapping(char*);
void loadProfileLefthand(char*);
void loadProfileChord(char*);
void syncSettings(int);
void setDefaultSettings(int);

#endif