#ifndef CONVERSION_H
#define CONVERSION_H
#include "mainwindowimpl.h"


unsigned int get24NoteNumber(unsigned int, unsigned int);
unsigned int get12NoteNumber(unsigned int);
int indexToNoteNum(int, int);
int noteNameToIndex(char*);

int getScaleIndex(char*);
QString getScaleName(int);
QString getTonicName(int);

#ifdef windows
wchar_t* convertCharToWchar(char *);
#endif

#endif
