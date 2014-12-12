#include "StdAfx.h"
#include "virtual.h"
#include "mainwindowimpl.h"
#include "playback.h"

/*****************************************************************************************\
 * Virtual Playback Variables														   	  *
\*****************************************************************************************/
MainWindowImpl* virPlayerMe;
bool virIsPlayerOn = false;
bool isPlayerOpen = false;

/*****************************************************************************************\
 * Virtual Playback Functions														   	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void setPlayerFlag(bool)								*
* Parameters: pFlag - player status								*
* Description: This function sets the global variable			*
* indicating if the player is active.							*
\***************************************************************/
void setPlayerFlag(bool pFlag){
    virIsPlayerOn = pFlag;
}

/***************************************************************\
* Name: void virMidiPlayerOpen()								*
* Parameters: N/A												*
* Description: When this function is called it will call the	*
* function that will open up a file dialog to select a midi file*
* to play.														*
\***************************************************************/
void Virtual::virMidiPlayerOpen(){
    virPlayerMe = getWindowPointer();
    virPlayerMe->midiSelectPressed();
}

/***************************************************************\
* Name: void virMidiPlayerPlayStop()							*
* Parameters: N/A												*
* Description: When this function is called it with either start*
* or stop the MIDI player, depending on the current status of	* 
* the player. It will also change the icon of the button that	*
* controls this toggle to either the Play symbol or Stop symbol.*
\***************************************************************/
void Virtual::virMidiPlayerPlayStop(){
    virPlayerMe = getWindowPointer();
    virIsPlayerOn = !virIsPlayerOn;
    if(virIsPlayerOn == true){
#ifdef withConsole
        cout << "MIDI Player ON\n";
#endif
        virPlayerMe->midiPlayPressed();
        Virtual::virMidiPlayStop->setIcon(QIcon(":/icons/stop.png"));
    } else if (virIsPlayerOn == false){
#ifdef withConsole
        cout << "MIDI Player OFF\n";
#endif
        virPlayerMe->midiStopPressed();
        Virtual::virMidiPlayStop->setIcon(QIcon(":/icons/play.png"));
    }
}

/***************************************************************\
* Name: void virMidiPlayerMore()								*
* Parameters: N/A												*
* Description: When this function is called it will check if	*
* the MIDI Player more screen is already open. If it is not,	*
* it will set the flag to indicate it is now, change the page	*
* of the stacked widget to that of the MIDI Player, remove the	*	
* return to menu button and then show the screen.				*
\***************************************************************/
void Virtual::virMidiPlayerMore(){
    if (isPlayerOpen == false){
        isPlayerOpen = true;
        virPlayerMe = getWindowPointer();
        virPlayerMe->stackedWidget->setCurrentIndex(7);
        virPlayerMe->playerMainRtn->setVisible(false);
        virPlayerMe->playerRtn->setText("Close");
        virPlayerMe->show();
    } else {
#ifdef withConsole
        cout << "Player already open\n";
#endif
    }
}

/***************************************************************\
* Name: void virMidiPlayerVol(int)								*
* Parameters: int virGain - selected volume of the MIDI player	*
* Description: When the user moves the volume dial for the MIDI	*
* Player, this function is called and passed the value it has	*
* been changed to. It then changes the other volume slider on	*
* the "More.." page to this value, and when that gets changed,	*
* it triggers a signal that passes the volume value to the		*
* connected slot, which handles actually changing the volume.	*	
\***************************************************************/
void Virtual::virMidiPlayerVol(int virGain){
    virPlayerMe = getWindowPointer();
    virPlayerMe->volumePlayerSliderChanged(virGain);
}

/***************************************************************\
* Name: void virPlayerClose()									*
* Parameters: N/A												*
* Description: When this function is called it will attempt to	*
* close the MIDI Player "More.." window. If the flag indicating	*
* the window is open is set to true, it will set it to false and*
* then hide the window.											*
\***************************************************************/
void virPlayerClose(){
    if (isPlayerOpen == true){
        virPlayerMe = getWindowPointer();
        isPlayerOpen = false;
        virPlayerMe->hide();
    }
}
