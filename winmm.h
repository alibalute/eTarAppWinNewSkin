#ifndef WINMM_H
#define WINMM_H
#include "mainwindowimpl.h"

#ifdef winmm_lib

#include <MMSystem.h>
#include <MMReg.h>

//winMM midi callbacks
void CALLBACK midiCallback(HMIDIIN handle, UINT uMsg, DWORD dwInstance, DWORD dwParam1, DWORD dwParam2);
void CALLBACK midiOutCallback(HMIDIIN handle, UINT uMsg, DWORD dwInstance, DWORD dwParam1, DWORD dwParam2);

void updateMidiDevList(void);
void sendWinmmData(unsigned char, unsigned char);
void closeWinmm();

bool midiInConnected();
bool midiOutConnected();

#endif

#endif


