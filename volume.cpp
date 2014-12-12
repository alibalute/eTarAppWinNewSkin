#include "StdAfx.h"
#include "mainwindowimpl.h"
#include "volume.h"
//#include "libusb2.h"
#include "winmm.h"
#include "bluetooth.h"

/****************************************************************************************\
* Volume Variables																	     *
\****************************************************************************************/
fluid_synth_t *vol_synth;
MainWindowImpl *volMe;

QVector<bool> isMuted(1, false);
QVector<int> currentVolume(1, 5);
QVector<int> curSyncVolume(1, 5);
QVector<int> curTapVolume(1, 30);

/****************************************************************************************\
* Volume Functions																	     *
\****************************************************************************************/
/***************************************************************\
* Name: volumeSliderChange(int)									*
* Parameters: int gain - value from the volume slider			*
* Description: When the user move the volume slider this		*
* function is called and passed the value from the slider. It	*
* will pass that value to a function that changes the			*
* MIDI Volume. It will also send this value to the eTar so it	*
* can change the volume of the on board synth.					*
\***************************************************************/
void MainWindowImpl::volumeSliderChange(int gain)
{
   

    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::volDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

 

    changeVolume(gain , eNum);

    //USB Command, BT Command, Data
    sendMessageToEtar(0x9C, 0x17, (unsigned char)gain, eNum);
}

/***************************************************************\
* Name: changeVolume(int)										*
* Parameters: int gain - value from the volume slider			*
* Description: When the user move the volume slider this		*
* function is passed the slider value from related function.	*
* It will pass the value to a FluidSynth MIDI Volume Control	*
* Change message.												*
\***************************************************************/
void changeVolume(int gain , int eNum)
{
	 QString currVolume;

    volMe = getWindowPointer();


	currVolume.setNum(gain);

#ifndef mini6410
    volMe->curVolLbl->setText(currVolume);
#endif
    volMe->profileCurVol->setText(currVolume);

    currentVolume[eNum] = gain;
    curSyncVolume[eNum] = gain;

	volMe->volumeSlider->setValue(currentVolume[eNum]);

/*//this section used to change the volume on the app synth as well, but since the volume command is processed on PIC we shouldnt need this here, otherwise, volume will be controlled twice
    if (volMe->isConcertMode() == false){
        vol_synth  = getActiveSynth();
    } else {
#ifndef mini6410
       // QString eName = volMe->volDevSelect->currentText();
     //   int eNum = getEtarNum(eName);
        vol_synth  = getConcertSynth(eNum);
#endif
    }

    gain = gain * 12.7;
    for (int x = 0; x < 16; x++) {
        fluid_synth_cc(vol_synth, x, 0x07, gain);
    }
	*/
}

/***************************************************************\
* Name: volumeMutePressed()										*
* Parameters: N/A												*
* Description: This function is called when the user presses the*
* mute button for the main volume. It toggles the flag and then	*
* depending if muting was turned on or off it takes different	*
* actions. If muting was turned on, it sends the control change	*
* message to turn the main volume to 0 and reflects the			*
* muted status in the GUI. If muting was turned off, it uses	*
* the current volume variable which holds the last value of the *
* slider, calculates the gain needed and sends the control		*
* change message to acheive this. It then reflects the unmuting *
* in the GUI.													*
\***************************************************************/
void MainWindowImpl::volumeMutePressed(){
    int currentGain;
    int eNum = 0;

    if (isConcertMode() == false){
        eNum = 0;
        vol_synth  = getActiveSynth();
    } else {
#ifndef mini6410
        QString eName = MainWindowImpl::volDevSelect->currentText();
        eNum = getEtarNum(eName);
        vol_synth  = getConcertSynth(eNum);
#endif
    }

    isMuted[eNum] = !isMuted[eNum];
    if (isMuted[eNum] == true){
        for (int x = 0; x < 16; x++) {
            fluid_synth_cc(vol_synth, x, 0x07, 0);
        }

        //mute on-board synth as well
        sendMessageToEtar(0x9C, 0x17, 0, eNum);

        curSyncVolume[eNum] = 0;

        volumeLabel->setText("MUTED");
#ifndef mini6410
        curVolLbl->setText("Muted");
#endif
        volumeMuteBtn->setText("UNMUTE");
        profileCurVol->setText("Mute");
        volumeSlider->setEnabled(false);
    } else {
        currentGain = currentVolume[eNum] * 12.7;
        for (int x = 0; x < 16; x++) {
            fluid_synth_cc(vol_synth, x, 0x07, currentGain);
        }

        //unmute on-board synth
        sendMessageToEtar(0x9C, 0x17, (unsigned char)currentVolume[eNum], eNum);

        curSyncVolume[eNum] = currentVolume[eNum];

        volumeLabel->setNum(currentVolume[eNum]);
        profileCurVol->setNum(currentVolume[eNum]);
#ifndef mini6410
        curVolLbl->setNum(currentVolume[eNum]);
#endif
        volumeMuteBtn->setText("MUTE");
        volumeSlider->setEnabled(true);
    }
}

void MainWindowImpl::setVolumeMute(bool volFlag){
    vol_synth  = getActiveSynth();

    isMuted[0] = volFlag;
    if (isMuted[0] == true){
        for (int x = 0; x < 16; x++) {
            fluid_synth_cc(vol_synth, x, 0x07, 0);
        }

        //mute on-board synth as well
        sendMessageToEtar(0x9C, 0x17, 0, 0);

        curSyncVolume[0] = 0;

        volumeLabel->setText("MUTED");
#ifndef mini6410
        curVolLbl->setText("Muted");
#endif
        volumeMuteBtn->setText("UNMUTE");
        profileCurVol->setText("Mute");
        volumeSlider->setEnabled(false);
    } else {
        int currentGain = currentVolume[0] * 12.7;
        for (int x = 0; x < 16; x++) {
            fluid_synth_cc(vol_synth, x, 0x07, currentGain);
        }

        //unmute on-board synth
        sendMessageToEtar(0x9C, 0x17, (unsigned char)currentVolume[0], 0);

        curSyncVolume[0] = currentVolume[0];

        volumeLabel->setNum(currentVolume[0]);
        profileCurVol->setNum(currentVolume[0]);
#ifndef mini6410
        curVolLbl->setNum(currentVolume[0]);
#endif
        volumeMuteBtn->setText("MUTE");
        volumeSlider->setEnabled(true);
    }
}

/***************************************************************\
* Name: syncVolume()											*
* Parameters: N/A												*
* Description: Whent this function is called it syncs the		*
* volume settings on the PIC with the setting selected on the	*
* app.															*
\***************************************************************/
void syncVolume(int btNum){
    //Synth Volume
    sendMessageToEtar(0x9C, 0x17, (unsigned char)curSyncVolume[btNum], btNum);
}

/****************************************************************************************\
* Load Profile Functions															     *
\****************************************************************************************/
/***************************************************************\
* Name: loadProfileVolume(char*)								*
* Parameters: char* loadVol - volume value from profile			*
* Description: When the user loads a profile, this function is	*
* called and passed the vibrato value, which is "On" or "Off".	*
* It sets the vibratoEnabled flag to the OPPOSITE of what is	*
* desired, because the toggle function inverts the flag before	*
* anything. After the flag is set appropriately, the toggle		*
* vibrato function is called.									*
\***************************************************************/
void loadProfileVolume(char* loadVol){
    volMe = getWindowPointer();
    int eNum = 0;

    if (volMe->isConcertMode() == true) {
#ifndef mini6410
        QString eName = volMe->volDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (strcmp(loadVol, "Mute") == 0){
        isMuted[eNum] = false;
        volMe->volumeMutePressed();
    } else {
        if (isMuted[eNum] == true){
            volMe->volumeMutePressed();
        }

        int loadGain = atoi(loadVol);
        volMe->volumeSlider->setValue(loadGain);
    }
}

/***************************************************************\
* Name: updateVolumeProfile										*
* Parameters: N/A												*
* Description: Updates all the labels on the profile page with	*
* the current volume settings for the selected device on the	*
* profile page.													*
\***************************************************************/
void MainWindowImpl::updateVolumeProfile(){
    int eNum = 0;

    if (isConcertMode() == true) {
#ifndef mini6410
        QString eName = MainWindowImpl::profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (isMuted[eNum] == true){
        profileCurVol->setText("Mute");
    } else {
        profileCurVol->setNum(currentVolume[eNum]);
    }
}

/***************************************************************\
* Name:	getVolStatus()											*
* Parameters: N/A												*
* Description: This function is called when the user selects a	*
* new device from the drop down menu on the volume page. It		*
* will update the volume GUI with the currently selected		*
* options for that device.										*
\***************************************************************/
void MainWindowImpl::getVolStatus(){
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::volDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (isMuted[eNum] == true){
        volumeLabel->setText("MUTED");
#ifndef mini6410
        curVolLbl->setText("Muted");
#endif
        volumeMuteBtn->setText("UNMUTE");
        profileCurVol->setText("Mute");
        volumeSlider->setEnabled(false);
        volMe->volumeSlider->setValue(currentVolume[eNum]);
    } else {
        volumeLabel->setNum(currentVolume[eNum]);
        profileCurVol->setNum(currentVolume[eNum]);
#ifndef mini6410
        curVolLbl->setNum(currentVolume[eNum]);
#endif
        volumeMuteBtn->setText("MUTE");
        volumeSlider->setEnabled(true);
        volMe->volumeSlider->setValue(currentVolume[eNum]);
    }
}

/*****************************************************************************************\
 * Vector Functions																	   	  *
\*****************************************************************************************/
/***************************************************************\
* Name:void newVolumeVectorElement							    *
* Parameters: N/A												*
* Description: This function will resize all vectors used in	*
* volume.cpp to be 1 element larger. If the vector needs a		*
* default value, that value is passed to it though append().	*
\***************************************************************/
void newVolumeVectorElement(){
    isMuted.append(false);
    currentVolume.append(5);
    curSyncVolume.append(5);
    curTapVolume.append(30);
}

/***************************************************************\
* Name: void delBtVectorElement								    *
* Parameters: int vPos - vector position						*
* Description: This function will remove the element at position*
* vPos in all vectors used by volume.cpp						*
\***************************************************************/
void delVolumeVectorElement(int vPos){
    isMuted.remove(vPos);
    currentVolume.remove(vPos);
    curSyncVolume.remove(vPos);
    curTapVolume.remove(vPos);
}

/***************************************************************\
* Name:	void delBtVector									    *
* Parameters: N/A												*
* Description: This function will clear all vectors used in		*
* volume.cpp and release all memory used by them.				*
\***************************************************************/
void delVolumeVector(){
    isMuted.clear();
    currentVolume.clear();
    curSyncVolume.clear();
    curTapVolume.clear();
}
