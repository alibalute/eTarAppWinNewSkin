#ifndef VOICECMD_H
#define VOICECMD_H

#include "config.h"

void startVoiceRecog();
void *voice_listen_thread(void *);

#endif