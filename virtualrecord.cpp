#include "StdAfx.h"
#include "virtual.h"
#include "mainwindowimpl.h"
#include "recording.h"

/*****************************************************************************************\
 * Virtual Recording Variables														   	  *
\*****************************************************************************************/
MainWindowImpl* virRecMe;
Virtual* virRec;
fluid_synth_t* virRecSynth;
bool virRecOn = false;

/*****************************************************************************************\
 * Virtual Recording Functions														   	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void virStartRecPressed()								*
* Parameters: N/A												*
* Description: When the user presses the record icon on the		*
* Virtual GUI, this function is called. It calls the function	*
* that turns on recording and prepares the file, and if it was	*
* successful, it will set a flag to true, enable the stop rec	*
* button and set the icon of the record button to the lit up	*
* red circle.													*
\***************************************************************/
void Virtual::virStartRecPressed(){
    virRecMe = getWindowPointer();
    virRecMe->recordOnPressed();
    if (recordingOn() == true){
        virRecOn = true;
        virRecOffBtn->setEnabled(true);
        virRecOnBtn->setIcon(QIcon(":/icons/midirecord.png"));
    }
}

/***************************************************************\
* Name: void virStopRecPressed()								*
* Parameters: N/A												*
* Description: When the user presses the stop record icon on the*
* Virtual GUI, this function is called. It calls the function	*
* that turns off recording and finalizes the file, and if it was*
* successful, it will set a flag to false, disable the stop rec	*
* button, enable the playback button, and turn the recording	*
* icon to the non lit-up one.									*
\***************************************************************/
void Virtual::virStopRecPressed(){
    virRecMe = getWindowPointer();
    virRecMe->recordOffPressed();
    if (recordingOn() == false){
        virRecOn = false;
        virRecPlayBtn->setEnabled(true);
        virRecOffBtn->setEnabled(false);
        virRecOnBtn->setIcon(QIcon(":/icons/midirecordoff.png"));
    }
}

/***************************************************************\
* Name: void virRecPlayback()									*
* Parameters: N/A												*
* Description: The button to call this function from the GUI	*
* only becomes active after something has been sucessfully		*
* recorded. The first time you click it, playback will be false,*
* so it calls "playRecordedMidi()" and sets the icon to the		*
* stop icon to indicate the next click will stop it. The next	*
* click isRecPlaying will be true, so it calls					*
* "stopRecordedMidi()" to stop the playback, puts the icon back	*
* to 'play' and enables the record icon.						*
\***************************************************************/
void Virtual::virRecPlayback(){
    bool isRecPlaying = recPlaybackOn();
    virRecMe = getWindowPointer();

    if (isRecPlaying == false){
        virRecMe->playRecordedMidi();
        Virtual::virRecPlayBtn->setIcon(QIcon(":/icons/stop.png"));
        Virtual::virRecOnBtn->setEnabled(false);
    } else {
        virRecMe->stopRecordedMidi();
        Virtual::virRecPlayBtn->setIcon(QIcon(":/icons/play.png"));
        Virtual::virRecOnBtn->setEnabled(true);
    }
}

/***************************************************************\
* Name: void virRecVolChange(int recGain)						*
* Parameters: recGain - gain to change to						*
* Description: When the user moves the volume dial for recorded	*
* MIDI Playback, this function is called and passed the selected*
* value. It then passes that value to the function that handles	*
* the actual changing of the MIDI Volume in the synth instance. *
\***************************************************************/
void Virtual::virRecVolChange(int recGain){
    changePlaybackVolume(recGain);
}

/***************************************************************\
* Name: bool isRecOn()											*
* Parameters: N/A												*
* Description: This function returns the status of the recording*
* feature as a bool value.										*
\***************************************************************/
bool isVirRec(){
    return virRecOn;
}
