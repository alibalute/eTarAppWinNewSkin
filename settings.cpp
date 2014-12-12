#include "StdAfx.h"
#include "settings.h"
//#include "libusb2.h"
#include "winmm.h"
#include "bluetooth.h"

//sync includes
#include "sustain.h"
#include "percussion.h"
#include "soundfont.h"
#include "tuning.h"
#include "transpose.h"
#include "volume.h"
#include "effects.h"
#include "vibrato.h"

/****************************************************************************************\
* Settings Variables																     *
\****************************************************************************************/
bool devSwitch = false;
MainWindowImpl *settingsMe;

unsigned char tapToggleVal;
unsigned char tapWithoutStrumToggleVal;
unsigned char quartToggleVal;
unsigned char leftToggleVal;
unsigned char chordToggleVal;

//Vectors
QVector<bool> tappingEnabled(1, false);
QVector<bool> tapWithoutStrumEnabled(1, false);
QVector<bool> quarterToneEnabled(1, true);
QVector<bool> leftHandMode(1, false);
QVector<bool> chordModeEnabled(1, false);

QVector<bool> resonateEnabled(1, false);//disabled in the gui
QVector<QVector<int> > curSettings (1, QVector<int>(0));

/****************************************************************************************\
* Settings Functions																     *
\****************************************************************************************/


/****************************************************************************************\
* Toggle Functions																	     *
\****************************************************************************************/
/***************************************************************\
* Name: tappingToggle()									*	
* Parameters: N/A											    *
* Description: When the user toggles the Tapping option			*
* in the GUI, the function is called. It toggles to tapping		*
* enabled flag, and then passes the tapping message to the PIC	*
* over the active connection.									*
\***************************************************************/
void MainWindowImpl::tappingToggle(){
    
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::setDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

	doTappingToggle(eNum);

	//USB Command, BT Command, Data
    sendMessageToEtar(0x85, 0x06, tapToggleVal, eNum);



}

void MainWindowImpl::doTappingToggle(int eNum)
{
	
	 tappingEnabled[eNum] = !tappingEnabled[eNum];

    if(tappingEnabled[eNum]) {
        MainWindowImpl::tappingLabel->setText("ON");
        MainWindowImpl::profileCurTap->setText("On");
        tapToggleVal = 0x01;
    } else {
        MainWindowImpl::tappingLabel->setText("OFF");
        MainWindowImpl::profileCurTap->setText("Off");
        tapToggleVal = 0x00;
    }
}

/***************************************************************\
* Name: setTappingFlag 											*	
* Parameters: bool tapFlag - what to set tapping to 			*
* Description: This function allows you to turn tapping on or	*
* off without having to toggle									*
\***************************************************************/
void MainWindowImpl::setTappingFlag(bool tapFlag){

	    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::setDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }
    tappingEnabled[eNum] = tapFlag;

    if(tappingEnabled[eNum]) {
        MainWindowImpl::tappingLabel->setText("ON");
        MainWindowImpl::profileCurTap->setText("On");
        sendMessageToEtar(0x85, 0x06, 0x01, eNum );
    } else {
        MainWindowImpl::tappingLabel->setText("OFF");
        MainWindowImpl::profileCurTap->setText("Off");
        sendMessageToEtar(0x85, 0x06, 0x00, eNum);
    }
}

/***************************************************************\
* Name: tapWithoutStrumToggle()									*	
* Parameters: N/A											    *
* Description: When the user toggles the Tapping option			*
* in the GUI, the function is called. It toggles to tap-without-strum		*
* enabled flag, and then passes the tapping message to the PIC	*
* over the active connection.									*
\***************************************************************/
void MainWindowImpl::tapWithoutStrumToggle(){
   
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::setDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }
	doTapWithoutStrumToggle(eNum);


	//USB Command, BT Command, Data
	
	sendMessageToEtar(0xB0, 0x33, tapWithoutStrumToggleVal, eNum);

}
/***************************************************************\
*doTapWithoutStrumToggle(int eNum)
\***************************************************************/

void MainWindowImpl::doTapWithoutStrumToggle(int eNum){

	

    tapWithoutStrumEnabled[eNum] = !tapWithoutStrumEnabled[eNum];

    if(tapWithoutStrumEnabled[eNum]) {
		setTappingFlag(true); //when tap withou strum is enabled, tapping should be enabled too
        MainWindowImpl::tapWithoutStrumLbl->setText("ON");
        MainWindowImpl::profileCurTapWithoutStrum->setText("On");
        tapWithoutStrumToggleVal = 0x01;
    } else {
        MainWindowImpl::tapWithoutStrumLbl->setText("OFF");
        MainWindowImpl::profileCurTapWithoutStrum->setText("Off");
        tapWithoutStrumToggleVal = 0x00;
    }


}


/***************************************************************\
* Name: setTapWithoutStrumFlag 											*	
* Parameters: bool tapFlag - what to set tapping to 			*
* Description: This function allows you to turn tapping on or	*
* off without having to toggle									*
\***************************************************************/
void MainWindowImpl::setTapWithoutStrumFlag(bool tapFlag){
 int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::setDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }
	
    tapWithoutStrumEnabled[eNum] = tapFlag;

    if(tapWithoutStrumEnabled[eNum]) {
        MainWindowImpl::tapWithoutStrumLbl->setText("ON");
        MainWindowImpl::profileCurTapWithoutStrum->setText("On");
        sendMessageToEtar(0xB0, 0x33, 0x01, eNum);
    } else {
        MainWindowImpl::tapWithoutStrumLbl->setText("OFF");
        MainWindowImpl::profileCurTapWithoutStrum->setText("Off");
        sendMessageToEtar(0xB0, 0x33, 0x00, eNum);
    }
}

/***************************************************************\
* Name: quarterToneToggle()										*	
* Parameters: N/A											    *
* Description: When the user toggles the Quarter Tone option	*
* in the GUI, the function is called. It toggles the Quarter	*
* Tone enabled flag, and then passes the Quarter Tone message	* 
* to the PIC over the active connection.						*
\***************************************************************/
void MainWindowImpl::quarterToneToggle() {
     int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::setDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }
	doQuarterToneToggle(eNum);
			   //USB Command, BT Command, Data
    sendMessageToEtar(0x9A, 0x15, quartToggleVal, eNum);



}
void MainWindowImpl::doQuarterToneToggle(int eNum)
{
	

   
	    quarterToneEnabled[eNum] = !quarterToneEnabled[eNum];
    if (quarterToneEnabled[eNum]) {
        MainWindowImpl::quarterLbl->setText("ON");
        MainWindowImpl::profileCurQuart->setText("On");
#ifndef mini6410
        MainWindowImpl::curQuartLbl->setText("Quarter Tones:\nOn");
#endif
        quartToggleVal = 0x01;
    } else {
        MainWindowImpl::quarterLbl->setText("OFF");
        MainWindowImpl::profileCurQuart->setText("Off");
#ifndef mini6410
        MainWindowImpl::curQuartLbl->setText("Quarter Tones:\nOff");
#endif
        quartToggleVal = 0x00;
    }



 

}

	/***************************************************************\
* Name: setQuarterToneFlag 										*	
* Parameters: bool qToneFlag - what to set quarter tones to 	*
* Description: This function allows you to turn quarter tones on*
* or off without having to toggle								*
\***************************************************************/
void MainWindowImpl::setQuarterToneFlag(bool qToneFlag){
    quarterToneEnabled[0] = qToneFlag;

    if (quarterToneEnabled[0]) {
        MainWindowImpl::quarterLbl->setText("ON");
        MainWindowImpl::profileCurQuart->setText("On");
#ifndef mini6410
        MainWindowImpl::curQuartLbl->setText("Quarter Tones:\nOn");
#endif
        sendMessageToEtar(0x9A, 0x15, 0x01, 0);
    } else {
        MainWindowImpl::quarterLbl->setText("OFF");
        MainWindowImpl::profileCurQuart->setText("Off");
#ifndef mini6410
        MainWindowImpl::curQuartLbl->setText("Quarter Tones:\nOff");
#endif
        sendMessageToEtar(0x9A, 0x15, 0x00, 0);
    }
}

/***************************************************************\
* Name: leftHandToggle()										*	
* Parameters: N/A											    *
* Description: When the user toggles the Left Hand option		*
* in the GUI, the function is called. It toggles the Left Handed*
* enabled flag, and then passes the Left Handed message to the  *
* PIC over the active connection.								*
\***************************************************************/
void MainWindowImpl::leftHandToggle(){
	QString tmpNum;
    
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::setDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

	doLeftHandToggle(eNum);
	//USB Command, BT Command, Data
    sendMessageToEtar(0x99, 0x14, leftToggleVal, eNum);
	tmpNum.setNum(leftToggleVal);
	consoleWriteStatus("leftToggleVal = " + tmpNum);
 

}

void MainWindowImpl::doLeftHandToggle(int eNum)
{
	

    leftHandMode[eNum] = !leftHandMode[eNum];

    if (leftHandMode[eNum] == true) {
        MainWindowImpl::leftHandLbl->setText("ON");
        MainWindowImpl::profileCurLeft->setText("On");
        leftToggleVal = 0x01;
    } else {
        MainWindowImpl::leftHandLbl->setText("OFF");
        MainWindowImpl::profileCurLeft->setText("Off");
        leftToggleVal = 0x00;
    }

}
/***************************************************************\
* Name: toggleResonate()										*	
* Parameters: N/A											    *
* Description: When the user toggles the Resonate option		*
* in the GUI, the function is called. It toggles the Resonation *
* enabled flag, and then passes the Resonation message to the	*
* PIC over the active connection.								*
\***************************************************************/
void MainWindowImpl::toggleResonate(){
    unsigned char resToggleVal;
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::setDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    resonateEnabled[eNum] = !resonateEnabled[eNum];

    if (resonateEnabled[eNum] == true) {
        resLbl->setText("ON");
        resToggleVal = 0x01;
    } else {
        resLbl->setText("OFF");
        resToggleVal = 0x00;
    }
    //USB Command, BT Command, Data
    sendMessageToEtar(0x8A, 0x1A, resToggleVal, eNum);
}

/***************************************************************\
* Name: setResonateFlag 										*	
* Parameters: bool resFlag - what to set resonation to 			*
* Description: This function allows you to turn resonation on	*
* or off without having to toggle								*
\***************************************************************/
void MainWindowImpl::setResonateFlag(bool resFlag){
    resonateEnabled[0] = resFlag;

    if (resonateEnabled[0] == true) {
        resLbl->setText("ON");
        sendMessageToEtar(0x8A, 0x1A, 0x01, 0);
    } else {
        resLbl->setText("OFF");
        sendMessageToEtar(0x8A, 0x1A, 0x00, 0);
    }
}
#ifdef windows
/***************************************************************\
* Name: changeDevName 											*	
* Parameters: N/A												*
* Description: This function is called when the user presses the*
* button to change the bluetooth device name. It gets the chosen*
* name from the text box and connects to the selected device. It*
* then sends the name change command to the device and closes	*
* the connection.												*
\***************************************************************/
#ifdef synthApp
void MainWindowImpl::changeDevName(){

    int tmpRet;
    int eNum = 0;
    SOCKET tmpSocket = getConfigSocket(0);
    QString tmpErr;
    QString newDevName("SN,");
    QString tmpDevName = devNameEdit->text();
    const char configMode[3] = { '$', '$', '$' };
    char recvMessage[6];

    newDevName.append(tmpDevName);
    newDevName.append('\n');

    if (isConcertMode() == false){
        eNum = 0;
    } else {
        QString eName = setDevSelect->currentText();
        eNum = getEtarNum(eName);
    }

    if (btConnected(eNum) == true){
        QByteArray devNameBA = newDevName.toLocal8Bit();
        const char * devNameCmd = devNameBA.data();
        int nameLen = strlen(devNameCmd);

        //Enter Config Mode - "$$$"
        tmpRet = send(tmpSocket, configMode, 3, 0);
        if (tmpRet == SOCKET_ERROR){
            tmpErr.setNum(WSAGetLastError());
            consoleWriteError("send() error = " + tmpErr);
        }

        tmpRet = recv(tmpSocket, recvMessage, 6, 0);
        if (tmpRet == SOCKET_ERROR){
            tmpErr.setNum(WSAGetLastError());
            consoleWriteError("recv() error = " + tmpErr);
        } else  {
            cout << recvMessage << endl;
            consoleWriteStatus("Bluetooth Config Mode");
        }

        //Device Name - "SN,<name>\n"
        tmpRet = send(tmpSocket, devNameCmd, nameLen, 0);
        if (tmpRet == SOCKET_ERROR){
            tmpErr.setNum(WSAGetLastError());
            consoleWriteError("send() error = " + tmpErr);
        }

        tmpRet = recv(tmpSocket, recvMessage, 6, 0);
        if (tmpRet == SOCKET_ERROR){
            tmpErr.setNum(WSAGetLastError());
            consoleWriteError("recv() error = " + tmpErr);
        } else {
            cout << recvMessage << endl;
            consoleWriteStatus("Device Name Changed to " + tmpDevName);
        }
    }

}
#endif
#endif
/****************************************************************************************\
* Calibrate & Sync Functions														     *
\****************************************************************************************/
/***************************************************************\
* Name: calibrateButtonPressed()								*	
* Parameters: N/A											    *
* Description: When the user presses the Calibrate button on	*
* the GUI this function is called. It sends the correct message *
* to the PIC over the active connection to tell it to calibrate *
* the system.													*
\***************************************************************/
void MainWindowImpl::calibrateButtonPressed()
{
    //USB Command, BT Command, Data
    if (isConcertMode() == false){
        sendMessageToEtar(0x81, 0x02, 0x81, 0);
    } else {
#ifndef mini6410
        QString eName = MainWindowImpl::setDevSelect->currentText();
        int eNum = getEtarNum(eName);
        sendMessageToEtar(0x81, 0x02, 0x81, eNum);
#endif
    }
}

/***************************************************************\
* Name: syncButtonPressed()										*	
* Parameters: N/A											    *
* Description: When the user pressed the synchronize button		*
* this function is called. It calls a non-member function that	*
* synchronizes the eTar with the applications current settings. *
\***************************************************************/
void MainWindowImpl::syncButtonPressed(){
#ifndef mini6410
    QString eName = MainWindowImpl::setDevSelect->currentText();
    int eNum = getEtarNum(eName);
#else
    int eNum = 0;
#endif
    synchronizeWithEtar(eNum);
}

/***************************************************************\
* Name: synchronizeWithEtar()									*	
* Parameters: N/A											    *
* Description: When this function is called it will synchronize *
* the eTar with the application. It uses the application		*
* settings and makes the eTar match it. Each thing has a		*
* different function to call to synchronize it, and this		*
* calls them all in sequence.									*
\***************************************************************/
void synchronizeWithEtar(int devNum){
    settingsMe = getWindowPointer();

    settingsMe->consoleWriteStatus("Beginning Synchronization..");
    if (settingsMe->isConcertMode() == false){
        settingsMe->consoleWriteStatus("Sync Settings..");
        syncSettings(0);

        settingsMe->consoleWriteStatus("Sync Vibrato..");
        syncVibrato(0);

        settingsMe->consoleWriteStatus("Sync Volume..");
        syncVolume(0);

        settingsMe->consoleWriteStatus("Sync Reverb..");
        syncReverb(0);

        settingsMe->consoleWriteStatus("Sync Synth Instrument..");
        syncSynthInst(0);

        settingsMe->consoleWriteStatus("Sync Tuning..");
        syncTuning(0);

        settingsMe->consoleWriteStatus("Sync Transpose..");
        syncTranspose(0);

        settingsMe->consoleWriteStatus("Sync Sustain..");
        syncSustain(0);

		settingsMe->consoleWriteStatus("Sync Percussion..");
        syncPercussion(0);


    } else {
        settingsMe->consoleWriteStatus("Sync Settings..");
        syncSettings(devNum);

        settingsMe->consoleWriteStatus("Sync Vibrato..");
        syncVibrato(devNum);

        settingsMe->consoleWriteStatus("Sync Volume..");
        syncVolume(devNum);

        settingsMe->consoleWriteStatus("Sync Reverb..");
        syncReverb(devNum);

        settingsMe->consoleWriteStatus("Sync Synth Instrument..");
        syncSynthInst(devNum);

        settingsMe->consoleWriteStatus("Sync Tuning..");
        syncTuning(devNum);

        settingsMe->consoleWriteStatus("Sync Transpose..");
        syncTranspose(devNum);

        settingsMe->consoleWriteStatus("Sync Sustain..");
        syncSustain(devNum);

		settingsMe->consoleWriteStatus("Sync Percussion..");
        syncPercussion(devNum);
    }

}

/***************************************************************\
* Name: syncSettings()											*	
* Parameters: N/A											    *
* Description: This function is used to synchronize the settings*
* with the eTar.
\***************************************************************/
void syncSettings(int btNum){
    //Tap Toggle
    if(tappingEnabled[btNum]) {
        sendMessageToEtar(0x85, 0x06, 0x01, btNum);	//Tapping ON
    } else {
        sendMessageToEtar(0x85, 0x06, 0x00, btNum);	//Tapping OFF
    }

    //Quarter Tone Toggle
    if (quarterToneEnabled[btNum]) {
        sendMessageToEtar(0x9A, 0x15, 0x01, btNum);	//Quarter Tones ON
    } else {
        sendMessageToEtar(0x9A, 0x15, 0x00, btNum);	//Quarter Tones OFF
    }

	   //Chord mode Toggle
    if (chordModeEnabled[btNum]) {
        sendMessageToEtar(0xB2, 0x35, 0x01, btNum);	//Quarter Tones ON
    } else {
        sendMessageToEtar(0xB2, 0x35, 0x00, btNum);	//Quarter Tones OFF
    }

    //Left Hand Toggle
    if (leftHandMode[btNum]) {
        sendMessageToEtar(0x99, 0x14, 0x01, btNum);	//Left Hand ON
    } else {
        sendMessageToEtar(0x99, 0x14, 0x00, btNum);	//Left Hand OFF
    }
}

/****************************************************************************************\
* Profile Load Functions															     *
\****************************************************************************************/
/***************************************************************\
* Name: loadProfileTapping(char*)								*	
* Parameters: char* loadTap - contains the value from profile	*
* Description: When the user loads a profile this function is	*
* called and passed the value of the Tapping status. This		*
* is either "On" or "Off". It will set the Tapping status		*
* to the saved setting. It accomplishes this by setting the		*
* tapping flag to the OPPOSITE of what you desire, then			*
* calling the toggle function, which inverts the flag before	*
* anything.														*
\***************************************************************/
void loadProfileTapping(char* loadTap){
    int eNum = 0;
    settingsMe = getWindowPointer();

    if (settingsMe->isConcertMode() == true){
#ifndef mini6410
        QString eName = settingsMe->profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }
    if (strcmp(loadTap, "On") == 0){
        if(tappingEnabled[eNum] == false)
			settingsMe->tappingToggle();
		

    } else if (strcmp(loadTap, "Off") == 0){
        if(tappingEnabled[eNum] == true)
			settingsMe->tappingToggle();
		

    }
}


/***************************************************************\
* Name: loadProfileTapWithoutStrum(char*)								*	
* Parameters: char* loadTap - contains the value from profile	*
* Description: When the user loads a profile this function is	*
* called and passed the value of the Tapping W/O strum status. This		*
* is either "On" or "Off". It will set the Tapping status		*
* to the saved setting. It accomplishes this by setting the		*
* tapping flag to the OPPOSITE of what you desire, then			*
* calling the toggle function, which inverts the flag before	*
* anything.														*
\***************************************************************/
void loadProfileTapWithoutStrum(char* loadTapW){
    int eNum = 0;
    settingsMe = getWindowPointer();

    if (settingsMe->isConcertMode() == true){
#ifndef mini6410
        QString eName = settingsMe->profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (strcmp(loadTapW, "On") == 0){
        if(tapWithoutStrumEnabled[eNum] == false)			
			settingsMe->tapWithoutStrumToggle();
		
    } else if (strcmp(loadTapW, "Off") == 0){
        if(tapWithoutStrumEnabled[eNum] == true)			
			settingsMe->tapWithoutStrumToggle();
		
    }
}

/***************************************************************\
* Name: loadProfileQTones(char*)								*	
* Parameters: char* loadQuart - contains the value from profile *
* Description: When the user loads a profile this function is	*
* called and passed the value of the Quarter Tone status. This  *
* is either "On" or "Off". It will set the Quarter Tone status  *
* to the saved setting. It accomplishes this by setting the		*
* quarter tone flag to the OPPOSITE of what you desire, then	*
* calling the toggle function, which inverts the flag before	*
* anything.														*
\***************************************************************/
void loadProfileQTones(char* loadQuart){
    int eNum = 0;
    settingsMe = getWindowPointer();

    if (settingsMe->isConcertMode() == true){
#ifndef mini6410
        QString eName = settingsMe->profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (strcmp(loadQuart, "On") == 0){
       if(quarterToneEnabled[eNum] == false){
			
			settingsMe->quarterToneToggle();
	   }
    } if (strcmp(loadQuart, "Off") == 0){
      if(quarterToneEnabled[eNum] == true){
			
			settingsMe->quarterToneToggle();
	   }
 }
}

/***************************************************************\
* Name: loadProfileLeftHand(char*)								*	
* Parameters: char* loadLeft - contains the value from profile  *
* Description: When the user loads a profile this function is	*
* called and passed the value of the Left Handed status. This is*
* either "On" or "Off". It will set the Left-Handed status to	*
* the saved setting. It accomplishes this by setting the left	*
* hand flag to the OPPOSITE of what you desire, then calling the*
* toggle function, which inverts the flag before anything.		*
\***************************************************************/
void loadProfileLefthand(char* loadLeft){
    int eNum = 0;
    settingsMe = getWindowPointer();
	QString tmpNum;

    if (settingsMe->isConcertMode() == true){
#ifndef mini6410
        QString eName = settingsMe->profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (strcmp(loadLeft, "On") == 0){

        if(leftHandMode[eNum] == false)
			settingsMe->leftHandToggle();	

		
    } else if (strcmp(loadLeft, "Off") == 0){
        if(leftHandMode[eNum] == true)
			settingsMe->leftHandToggle();	
    }
}

/***************************************************************\
* Name: loadProfileChord(char*)								*	
* Parameters: char* loadChor - contains the value from profile  *
* Description: When the user loads a profile this function is	*
* called and passed the value of the chord mode status. This is*
* either "On" or "Off". It will set the chord mode status to	*
* the saved setting. It accomplishes this by setting the chord	*
* mode flag to the OPPOSITE of what you desire, then calling the*
* toggle function, which inverts the flag before anything.		*
\***************************************************************/
void loadProfileChord(char* loadChord){
    int eNum = 0;
    settingsMe = getWindowPointer();

    if (settingsMe->isConcertMode() == true){
#ifndef mini6410
        QString eName = settingsMe->profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (strcmp(loadChord, "On") == 0){
      if(chordModeEnabled[eNum] == false)
			settingsMe->chordModeToggle();
	  

    } else if (strcmp(loadChord, "Off") == 0){
     if(chordModeEnabled[eNum] == true)
			settingsMe->chordModeToggle();
	   
    }
}


/***************************************************************\
* Name: chordModeToggle()										*	
* Parameters: N/A											    *
* Description: When the user toggles the Quarter Tone option	*
* in the GUI, the function is called. It toggles the Quarter	*
* Tone enabled flag, and then passes the Quarter Tone message	* 
* to the PIC over the active connection.						*
\***************************************************************/
void MainWindowImpl::chordModeToggle() {
     int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::setDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }
	doChordModeToggle(eNum);

	//USB Command, BT Command, Data
    sendMessageToEtar(0xB2, 0x35, chordToggleVal, eNum);

}
void MainWindowImpl::doChordModeToggle(int eNum)
{
	

   
	    chordModeEnabled[eNum] = !chordModeEnabled[eNum];
    if (chordModeEnabled[eNum]) {
        MainWindowImpl::chordModeLbl->setText("ON");
        MainWindowImpl::profileCurChord->setText("On");

        chordToggleVal = 0x01;
    } else {
        MainWindowImpl::chordModeLbl->setText("OFF");
        MainWindowImpl::profileCurChord->setText("Off");

        chordToggleVal = 0x00;
    }



 

}

	/***************************************************************\
* Name: setchordModeFlag 										*	
* Parameters: bool qToneFlag - what to set quarter tones to 	*
* Description: This function allows you to turn quarter tones on*
* or off without having to toggle								*
\***************************************************************/
void MainWindowImpl::setChordModeFlag(bool chordFlag){
    chordModeEnabled[0] = chordFlag;

    if (chordModeEnabled[0]) {
        MainWindowImpl::chordModeLbl->setText("ON");
        MainWindowImpl::profileCurChord->setText("On");

        sendMessageToEtar(0xB2, 0x35, 0x01, 0);
    } else {
        MainWindowImpl::chordModeLbl->setText("OFF");
        MainWindowImpl::profileCurChord->setText("Off");

        sendMessageToEtar(0xB2, 0x35, 0x00, 0);
    }
}





/***************************************************************\
* Name: updateSettingProfile									*
* Parameters: N/A												*
* Description: Updates all the labels on the profile page with	*
* the current settings for the selected device on the			*
* profile page.													*
\***************************************************************/
void MainWindowImpl::updateSettingProfile(){
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (leftHandMode[eNum] == true) {
        MainWindowImpl::profileCurLeft->setText("On");
    } else {
        MainWindowImpl::profileCurLeft->setText("Off");
    }

    if (quarterToneEnabled[eNum] == true) {
        MainWindowImpl::profileCurQuart->setText("On");
    } else {
        MainWindowImpl::profileCurQuart->setText("Off");
    }

    if (tappingEnabled[eNum] == true) {
        MainWindowImpl::profileCurTap->setText("On");
    } else {
        MainWindowImpl::profileCurTap->setText("Off");
    }

	  if (chordModeEnabled[eNum] == true) {
        MainWindowImpl::profileCurChord->setText("On");
    } else {
        MainWindowImpl::profileCurChord->setText("Off");
    }

	  if (tapWithoutStrumEnabled[eNum] == true) {
        MainWindowImpl::profileCurTapWithoutStrum->setText("On");
    } else {
        MainWindowImpl::profileCurTapWithoutStrum->setText("Off");
    }

}

/***************************************************************\
* Name:	getSettingStatus()										*
* Parameters: N/A												*
* Description: This function is called when the user selects a	*
* new device from the drop down menu on the settings page. It	*
* will update the settings GUI with the currently selected		*
* options for that device.										*
\***************************************************************/
void MainWindowImpl::getSetStatus(){
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::setDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    devSwitch = true;
    MainWindowImpl::vibSampleSpinBox->setValue(curSettings[eNum][0]);
    MainWindowImpl::strumTimingSpinBox->setValue(curSettings[eNum][1]);
    MainWindowImpl::tappingVolumeSpinBox->setValue(curSettings[eNum][2]);
    MainWindowImpl::fretNoiseMarginSpinBox->setValue(curSettings[eNum][3]);
    MainWindowImpl::autoCalibSpinBox->setValue(curSettings[eNum][4]);
    MainWindowImpl::startThreshSpinBox->setValue(curSettings[eNum][5]);
    MainWindowImpl::returnThreshSpinBox->setValue(curSettings[eNum][6]);
    MainWindowImpl::tappingDebounceNumSpinBox->setValue(curSettings[eNum][7]);

    if (leftHandMode[eNum] == true) {
        MainWindowImpl::leftHandLbl->setText("ON");
        MainWindowImpl::profileCurLeft->setText("On");
    } else {
        MainWindowImpl::leftHandLbl->setText("OFF");
        MainWindowImpl::profileCurLeft->setText("Off");
    }

    if (quarterToneEnabled[eNum] == true) {
        MainWindowImpl::quarterLbl->setText("ON");
        MainWindowImpl::profileCurQuart->setText("On");
#ifndef mini6410
        MainWindowImpl::curQuartLbl->setText("Quarter Tones:\nOn");
#endif
    } else {
        MainWindowImpl::quarterLbl->setText("OFF");
        MainWindowImpl::profileCurQuart->setText("Off");
#ifndef mini6410
        MainWindowImpl::curQuartLbl->setText("Quarter Tones:\nOff");
#endif
    }

    if (chordModeEnabled[eNum] == true) {
        MainWindowImpl::chordModeLbl->setText("ON");
        MainWindowImpl::profileCurChord->setText("On");

    } else {
        MainWindowImpl::chordModeLbl->setText("OFF");
        MainWindowImpl::profileCurChord->setText("Off");

    }



    if(tappingEnabled[eNum] == true) {
        MainWindowImpl::tappingLabel->setText("ON");
        MainWindowImpl::profileCurTap->setText("On");
    } else {
        MainWindowImpl::tappingLabel->setText("OFF");
        MainWindowImpl::profileCurTap->setText("Off");
    }

    devSwitch = false;
}

/*****************************************************************************************\
 * Vector Functions																	   	  *
\*****************************************************************************************/
/***************************************************************\
* Name:void newSettingVectorElement							    *
* Parameters: N/A												*
* Description: This function will resize all vectors used in	*
* settings.cpp to be 1 element larger. If the vector needs a	*
* default value, that value is passed to it though append().	*
\***************************************************************/
void newSettingVectorElement(){
    tappingEnabled.append(false);
    chordModeEnabled.append(true);
	quarterToneEnabled.append(false);
    leftHandMode.append(false);
    resonateEnabled.append(false);
    curSettings.resize(curSettings.size() + 1);
    setDefaultSettings(curSettings.size() - 1);
}

/***************************************************************\
* Name: void setDefaultSettings								    *
* Parameters: int btNum	 - vector position						*
* Description: This function will append all the default values *
* for settings into a newly created vector element.				*
\***************************************************************/
void setDefaultSettings(int btNum){
    curSettings[btNum].append(100);		//Vibrato Sample Interval
    curSettings[btNum].append(10);		//Time Between Strums
    curSettings[btNum].append(30);		//Tapping Volume
    curSettings[btNum].append(15);		//Fret Noise Margin
    curSettings[btNum].append(6);		//Auto-Calib Time
    curSettings[btNum].append(21);		//Start Thresh
    curSettings[btNum].append(17);		//Return Thresh
    curSettings[btNum].append(3);		//Tap Debounce

}

/***************************************************************\
* Name: void delSettingVectorElement						    *
* Parameters: int vPos - vector position						*
* Description: This function will remove the element at position*
* vPos in all vectors used by settings.cpp						*
\***************************************************************/
void delSettingVectorElement(int vPos){
    tappingEnabled.remove(vPos);
    quarterToneEnabled.remove(vPos);
	chordModeEnabled.remove(vPos);
    leftHandMode.remove(vPos);
    resonateEnabled.remove(vPos);
    curSettings.remove(vPos);
}

/***************************************************************\
* Name:	void delSettingVector								    *
* Parameters: N/A												*
* Description: This function will clear all vectors used in		*
* settings.cpp and release all memory used by them.				*
\***************************************************************/
void delSettingVector(){
    tappingEnabled.clear();
    quarterToneEnabled.clear();
	chordModeEnabled.clear();
    leftHandMode.clear();
    resonateEnabled.clear();
    curSettings.clear();
}

/***************************************************************\
* Name: setStrumStartThresholdInPIC()							*	
* Parameters: N/A											    *
* Description: When the user adjusts the Strum Start Threshold	*
* setting in the GUI, the function is called. It passes the		*
* user selected value to the eTar over the active connection	*
* with the correct command byte.								*
\***************************************************************/
void MainWindowImpl:: setStrumStartThresholdInPIC(){
    if (devSwitch == false){
        int eNum = 0;

        if (isConcertMode() == true){
#ifndef mini6410
            QString eName = MainWindowImpl::setDevSelect->currentText();
            eNum = getEtarNum(eName);
#endif
        } else {
            eNum = 0;
        }

        unsigned char tempVal = (unsigned char)MainWindowImpl::startThreshSpinBox->value();

        //5 = start thresh
        curSettings[eNum][5] = MainWindowImpl::startThreshSpinBox->value();

        //USB Command, BT Command, Data
        sendMessageToEtar(0x82, 0x03, tempVal, eNum);
    }
}

/***************************************************************\
* Name: setStrumReturnThresholdInPIC()							*	
* Parameters: N/A											    *
* Description: When the user adjusts the Strum Return Threshold	*
* setting in the GUI, the function is called. It passes the		*
* user selected value to the eTar over the active connection	*
* with the correct command byte.								*
\***************************************************************/
void MainWindowImpl:: setStrumReturnThresholdInPIC(){
    if (devSwitch == false){
        int eNum = 0;

        if (isConcertMode() == true){
#ifndef mini6410
            QString eName = MainWindowImpl::setDevSelect->currentText();
            eNum = getEtarNum(eName);
#endif
        } else {
            eNum = 0;
        }

        unsigned char tempVal = (unsigned char)MainWindowImpl::returnThreshSpinBox->value();

        //6 = return thresh
        curSettings[eNum][6] = MainWindowImpl::returnThreshSpinBox->value();

        //USB Command, BT Command, Data
        sendMessageToEtar(0x83, 0x04, tempVal, eNum);
    }
}

/***************************************************************\
* Name: setStrumTimeInPIC()										*	
* Parameters: N/A											    *
* Description: When the user adjusts the Strum Time				*
* setting in the GUI, the function is called. It passes the		*
* user selected value to the eTar over the active connection	*
* with the correct command byte.								*
\***************************************************************/
void MainWindowImpl::setStrumTimeInPIC(){
    if (devSwitch == false) {
        int eNum = 0;

        if (isConcertMode() == true){
#ifndef mini6410
            QString eName = MainWindowImpl::setDevSelect->currentText();
            eNum = getEtarNum(eName);
#endif
        } else {
            eNum = 0;
        }

        unsigned char tempVal = (unsigned char)MainWindowImpl::strumTimingSpinBox->value();

        //1 = time between strums
        curSettings[eNum][1] = MainWindowImpl::strumTimingSpinBox->value();
	
        //USB Command, BT Command, Data
        sendMessageToEtar(0x84, 0x05, tempVal, eNum);
    }
}

/***************************************************************\
* Name: setFretNoiseMarginPIC(int)								*	
* Parameters: int value - the user selected value			    *
* Description: When the user adjusts the Fret Noise Margin		*
* setting in the GUI, the function is called. It passes the		*
* user selected value to the eTar over the active connection	*
* with the correct command byte.								*
\***************************************************************/
void MainWindowImpl::setFretNoiseMarginInPIC(int value) {
    if (devSwitch == false) {
        int eNum = 0;

        if (isConcertMode() == true){
#ifndef mini6410
            QString eName = MainWindowImpl::setDevSelect->currentText();
            eNum = getEtarNum(eName);
#endif
        } else {
            eNum = 0;
        }

        //3 = fret noise margin
        curSettings[eNum][3] = value;

        //USB Command, BT Command, Data
        sendMessageToEtar(0x86, 0x07, (unsigned char)value, eNum);
    }
}

/***************************************************************\
* Name: setTappingDebounceNumInPIC(int)							*	
* Parameters: int value - the user selected value			    *
* Description: When the user adjusts the Tapping Debounce Num	*
* setting in the GUI, the function is called. It passes the		*
* user selected value to the eTar over the active connection	*
* with the correct command byte.								*
\***************************************************************/
void MainWindowImpl::setTappingDebounceNumInPIC(int value) {
    if (devSwitch == false) {
        int eNum = 0;

        if (isConcertMode() == true){
#ifndef mini6410
            QString eName = MainWindowImpl::setDevSelect->currentText();
            eNum = getEtarNum(eName);
#endif
        } else {
            eNum = 0;
        }

        //7 = tap debounce
        curSettings[eNum][7] = value;

        //USB Command, BT Command, Data
        sendMessageToEtar(0x87, 0x08, (unsigned char)value, eNum);
    }
}

/***************************************************************\
* Name: setCalibrationTimeoutInPIC()							*	
* Parameters: N/A											    *
* Description: When the user adjusts the Strum Time				*
* setting in the GUI, the function is called. It passes the		*
* user selected value to the eTar over the active connection	*
* with the correct command byte.								*
\***************************************************************/
void MainWindowImpl::setCalibrationTimeoutInPIC() {
    if (devSwitch == false) {
        int eNum = 0;

        if (isConcertMode() == true){
#ifndef mini6410
            QString eName = MainWindowImpl::setDevSelect->currentText();
            eNum = getEtarNum(eName);
#endif
        } else {
            eNum = 0;
        }

        unsigned char tempVal = (unsigned char)MainWindowImpl::autoCalibSpinBox->value();

        //4 = calibration timeout / auto-calibrate
        curSettings[eNum][4] = MainWindowImpl::autoCalibSpinBox->value();

        //USB Command, BT Command, Data
        sendMessageToEtar(0x90, 0x0B, tempVal, eNum);
    }
}

/***************************************************************\
* Name: setTappingVolumeInPIC()									*
* Parameters: ---												*
* Description: When the user changes the tapping volume			*
* using either the spin box or dial, this function is called.	*
* It gets the value of the volume spin box and transfers it to	*
* the eTar. The eTar uses this value for the velocity of a tap. *
\***************************************************************/
void MainWindowImpl::setTappingVolumeInPIC() {
    if (devSwitch == false){
        int eNum = 0;

        if (isConcertMode() == true){
#ifndef mini6410
            QString eName = MainWindowImpl::setDevSelect->currentText();
            eNum = getEtarNum(eName);
#endif
        } else {
            eNum = 0;
        }

        unsigned char tempVal = (unsigned char)MainWindowImpl::tappingVolumeSpinBox->value();

        //2 = Tap Volume
        curSettings[eNum][2] = MainWindowImpl::tappingVolumeSpinBox->value();

        //USB Command, BT Command, Data
        sendMessageToEtar(0x89, 0x0A, tempVal, eNum);
    }
}
