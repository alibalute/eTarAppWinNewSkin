#include "StdAfx.h"
#include "virtual.h"

/*****************************************************************************************\
 * Virtual Wheel Variables															   	  *
\*****************************************************************************************/
int wheelTravel = 0, oldWheelTravel = 0, timerCount = 0;
fluid_synth_t* wheelSynth;

/*****************************************************************************************\
 * Virtual Wheel Functions															   	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void wheelEvent(QWheelEvent*)							*
* Parameters: wheelEvent - parameters of the event				*
* Description: Whenever a mouse wheel event occurs when the		*
* Virtual GUI has focus, this function is called and passed the *
* parameters of the event. First, it checks the delta value of	*
* the event. A positive delta means the wheel was scrolled up,	*
* and a negative delta means the wheel was scrolled down. When	*
* the wheel scrolls up, the "wheelTravel" variable is			*
* is incremented by 256, and when the wheel scrolls down, the	*
* "wheelTravel" variable is decremented by 256. The range of	*
* this value is 8192 to -8192, so if it goes higher or lower	*
* than that, it gets set to the limit. The wheelTravel variable *
* is used in the QTimer function to add a pitch bend.			*
\***************************************************************/
void Virtual::wheelEvent(QWheelEvent* wheelEvent){
    if (wheelEvent->delta() > 0){
        wheelTravel = wheelTravel + 256;
    } else if (wheelEvent->delta() < 0){
        wheelTravel = wheelTravel - 256;
    }

    if (wheelTravel >= 8192) {
        wheelTravel = 8192;
    } else if (wheelTravel <= -8192){
        wheelTravel = -8192;
    }
}

/***************************************************************\
* Name: void handleTimerEvent()									*
* Parameters: N/A												*
* Description: This function is called every 100ms based on		*
* the QTimer that was created in the constructor. Every time it	*
* is called, it adds a pitch bend to any active note. If the	*
* wheel is inactive for more than 1 second, it will reset the	*
* pitch bend value to no pitch and nothing out of the ordinary	*
* will be heard during normal play. But as you move the wheel,	*
* it uses the "wheelTravel" variable to change the last pitch	*
* bend by that amount, and sends a pitch bend value. This		*
* turns your mouse wheel into a pitch wheel that can add bend	*
* to any note, or even add a vibrato effect by scrolling the	*
* wheel up and down repeatedly.									*
\***************************************************************/
void Virtual::handleTimerEvent(){
    int lastPitch, newPitch, lastNote;

    if (oldWheelTravel == wheelTravel) {
        timerCount++;
    }

    if (timerCount == 10){
        wheelTravel = 0;
        timerCount = 0;
    }

    wheelSynth = getVirtualSynth();
    lastNote = getLastNote();
    lastPitch = getLastPitch();
    newPitch = lastPitch + wheelTravel;

    if (newPitch >= 16383){
        newPitch = 16383;
    } else if (newPitch <= 0){
        newPitch = 0;
    }

    if (lastNote % 2 != 0){
        fluid_synth_pitch_bend(wheelSynth, 1, newPitch);
    } else {
        fluid_synth_pitch_bend(wheelSynth, 0, newPitch);
    }

    oldWheelTravel = wheelTravel;
}
