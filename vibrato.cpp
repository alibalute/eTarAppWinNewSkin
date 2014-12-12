#include "StdAfx.h"
#include "mainwindowimpl.h"
#include "vibrato.h"
//#include "libusb2.h"
#include "winmm.h"
#include "bluetooth.h"

/****************************************************************************************\
* Vibrato Variables																	     *
\****************************************************************************************/
fluid_synth_t *vib_synth;
MainWindowImpl *vibMe;


bool vibratoEnabled = false;
int curVibSampleTime = 25;

QVector<int> currentVibrato(1, 5);
QVector<int> curSyncVibrato(1, 5);
QVector<int> curTapVibrato(1, 30);

/****************************************************************************************\
* Vibrato Functions																	     *
\****************************************************************************************/
/***************************************************************\
* Name: vibratoDialChange(int)									*
* Parameters: int gain - value from the vibrato slider			*
* Description: When the user move the vibrato slider this		*
* function is called and passed the value from the slider. It	*
* will pass that value to a function that changes the			*
* MIDI Vibrato. It will also send this value to the eTar so it	*
* can change the vibrato of the on board synth.					*
\***************************************************************/
void MainWindowImpl::vibratoDialChanged(int value)
{
   

    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::setDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

 

    changeVibrato(value , eNum);

    //USB Command, BT Command, Data
    sendMessageToEtar(0x92, 0xD, (unsigned char)value, eNum);
}

/***************************************************************\
* Name: changeVibrato(int)										*
* Parameters: int gain - value from the vibrato slider			*
* Description: When the user move the vibrato slider this		*
* function is passed the slider value from related function.	*
* It will pass the value to a FluidSynth MIDI Vibrato Control	*
* Change message.												*
\***************************************************************/
void changeVibrato(int value , int eNum)
{
	 QString currVibrato;

    vibMe = getWindowPointer();


	currVibrato.setNum(value);


    vibMe->profileCurVib->setText(currVibrato);
	vibMe->vibratoDial->setValue(value);

    currentVibrato[eNum] = value;
    curSyncVibrato[eNum] = value;

/*//this section used to change the vibrato on the app synth as well, but since the vibrato command is processed on PIC we shouldnt need this here, otherwise, vibrato will be controlled twice
    if (vibMe->isConcertMode() == false){
        vib_synth  = getActiveSynth();
    } else {
#ifndef mini6410
       // QString eName = vibMe->vibDevSelect->currentText();
     //   int eNum = getEtarNum(eName);
        vib_synth  = getConcertSynth(eNum);
#endif
    }

    gain = gain * 12.7;
    for (int x = 0; x < 16; x++) {
        fluid_synth_cc(vib_synth, x, 0x07, gain);
    }
	*/
}


/***************************************************************\
* Name: syncVibrato()											*
* Parameters: N/A												*
* Description: Whent this function is called it syncs the		*
* vibrato settings on the PIC with the setting selected on the	*
* app.															*
\***************************************************************/
void syncVibrato(int btNum){
    //Synth Vibrato
    sendMessageToEtar(0x9C, 0x17, (unsigned char)curSyncVibrato[btNum], btNum);
}

/****************************************************************************************\
* Load Profile Functions															     *
\****************************************************************************************/
/***************************************************************\
* Name: loadProfileVibrato(char*)								*
* Parameters: char* loadVib - vibrato value from profile			*
* Description: When the user loads a profile, this function is	*
* called and passed the vibrato value, which is "On" or "Off".	*
* It sets the vibratoEnabled flag to the OPPOSITE of what is	*
* desired, because the toggle function inverts the flag before	*
* anything. After the flag is set appropriately, the toggle		*
* vibrato function is called.									*
\***************************************************************/
void loadProfileVibrato(char* loadVib){
    vibMe = getWindowPointer();
    int eNum = 0;

    if (vibMe->isConcertMode() == true) {
#ifndef mini6410
        QString eName = vibMe->setDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }



        int loadGain = atoi(loadVib);
        vibMe->vibratoDial->setValue(loadGain);
    
}

/***************************************************************\
* Name: updateVibratoProfile										*
* Parameters: N/A												*
* Description: Updates all the labels on the profile page with	*
* the current vibrato settings for the selected device on the	*
* profile page.													*
\***************************************************************/
void MainWindowImpl::updateVibratoProfile(){
    int eNum = 0;

    if (isConcertMode() == true) {
#ifndef mini6410
        QString eName = MainWindowImpl::profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

 
        profileCurVib->setNum(currentVibrato[eNum]);
 
}

/***************************************************************\
* Name:	getVibStatus()											*
* Parameters: N/A												*
* Description: This function is called when the user selects a	*
* new device from the drop down menu on the vibrato page. It		*
* will update the vibrato GUI with the currently selected		*
* options for that device.										*
\***************************************************************/
void MainWindowImpl::getVibStatus(){
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::setDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }


        vibratoLabel->setNum(currentVibrato[eNum]);
        profileCurVib->setNum(currentVibrato[eNum]);


        vibratoDial->setEnabled(true);
        vibMe->vibratoDial->setValue(currentVibrato[eNum]);
    
}

/*****************************************************************************************\
 * Vector Functions																	   	  *
\*****************************************************************************************/
/***************************************************************\
* Name:void newVibratoVectorElement							    *
* Parameters: N/A												*
* Description: This function will resize all vectors used in	*
* vibrato.cpp to be 1 element larger. If the vector needs a		*
* default value, that value is passed to it though append().	*
\***************************************************************/
void newVibratoVectorElement(){
    
    currentVibrato.append(5);
    curSyncVibrato.append(5);
    curTapVibrato.append(30);
}

/***************************************************************\
* Name: void delBtVectorElement								    *
* Parameters: int vPos - vector position						*
* Description: This function will remove the element at position*
* vPos in all vectors used by vibrato.cpp						*
\***************************************************************/
void delVibratoVectorElement(int vPos){
  
    currentVibrato.remove(vPos);
    curSyncVibrato.remove(vPos);
    curTapVibrato.remove(vPos);
}

/***************************************************************\
* Name:	void delBtVector									    *
* Parameters: N/A												*
* Description: This function will clear all vectors used in		*
* vibrato.cpp and release all memory used by them.				*
\***************************************************************/
void delVibratoVector(){
   
    currentVibrato.clear();
    curSyncVibrato.clear();
    curTapVibrato.clear();
}


/***************************************************************\
* Name: toggleVibrato()											*
* Parameters: ---												*
* Description: When the user presses the toggle vibrato button	*
* this function is called. It toggles the vibrato enable flag	*
* and reflects this change in the GUI. It then tells the eTar	*
* to either begin reading the accelerometer values or to stop	*
* reading the accelerometer values.								*
\***************************************************************/
void MainWindowImpl::toggleVibrato(){
    unsigned char vibToggleVal;

    //toggle vibrato enable flag
    vibratoEnabled = !vibratoEnabled;

    //show vibrato status in GUI
    if (vibratoEnabled) {
        MainWindowImpl::vibratoToggleLabel->setText("ON");
       // MainWindowImpl::profileCurVib->setText("On");
        vibToggleVal = 0x01;
    } else {
        MainWindowImpl::vibratoToggleLabel->setText("OFF");
       // MainWindowImpl::profileCurVib->setText("Off");
        vibToggleVal = 0x00;
    }

    //USB Command, BT Command, Data
    if (isConcertMode() == false){
        sendMessageToEtar(0x91, 0x0C, vibToggleVal, 0);
    } else {
#ifndef mini6410
        QString eName = MainWindowImpl::setDevSelect->currentText();
        int eNum = getEtarNum(eName);
        sendMessageToEtar(0x91, 0x0C, vibToggleVal, eNum);
#endif
    }
}

void MainWindowImpl::setVibratoFlag(bool vibFlag){
    vibratoEnabled = vibFlag;

    //show vibrato status in GUI
    if (vibratoEnabled) {
        MainWindowImpl::vibratoToggleLabel->setText("ON");
       // MainWindowImpl::profileCurVib->setText("On");
        sendMessageToEtar(0x91, 0x0C, 0x01, 0);
    } else {
        MainWindowImpl::vibratoToggleLabel->setText("OFF");
        //MainWindowImpl::profileCurVib->setText("Off");
        sendMessageToEtar(0x91, 0x0C, 0x00, 0);
    }
}


/****************************************************************************************\
* Vibrato Value Functions															     *
\****************************************************************************************/
/***************************************************************\
* Name: setVibratoSampleTime(int)								*
* Parameters: int sampleTime - time in ms to wait between		*
* accelerometer samples											*
* Description: When the user moves the vibrato sample time dial	*
* this function is called and passed the dial value. It will	*
* transfer this value to the eTar which will use it as the time	*
* to wait between sampling the accelerometer ADC value.			*
\***************************************************************/
void MainWindowImpl::setVibratoSampleTime(int sampleTime) {
    curVibSampleTime = sampleTime;
	/*
    //USB Command, BT Command, Data
    if (isConcertMode() == false){
        sendMessageToEtar(0x92, 0x0D, (unsigned char)sampleTime, 0);
    } else {
#ifndef mini6410
        QString eName = MainWindowImpl::setDevSelect->currentText();
        int eNum = getEtarNum(eName);
        sendMessageToEtar(0x92, 0x0D, (unsigned char)sampleTime, eNum);
#endif
    }*/
}