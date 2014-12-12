#ifndef METRONOME_H
#define METRONOME_H
#include "mainwindowimpl.h"

    void schedule_timer_event ();
    void schedule_pattern ();
    void schedule_noteon (int , short , unsigned int);
    void schedule_noteoff (int , short , unsigned int);
    void sequencer_callback (unsigned int time, fluid_event_t *event, fluid_sequencer_t *seq, void *data);
    void changeMetroVolume(int metGain);

#endif
