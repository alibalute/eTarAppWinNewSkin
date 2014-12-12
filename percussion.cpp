#include "StdAfx.h"
#include "mainwindowimpl.h"
#include "percussion.h"
#include "bluetooth.h"
#include "winmm.h"
//#include "libusb2.h"


//#include "mac_bluetooth.h"

QVector<bool> percussionEnable(1, false);
const int on = 0;
const int off = 1;

MainWindowImpl *percussionMe;


/****************************************************************************************\
* percussion Functions																	     *
\****************************************************************************************/
/***************************************************************\
* Name: percussionButtonPressed()									*
* Parameters: ---												*
* Description: When the user pressed the button to toggle the	*
* percussion effect this function is called. It will check the		*
* percussion enable flag and pass the percussion function the correct	*
* parameter.													*
\***************************************************************/
void MainWindowImpl::percussionButtonPressed() {
    int eNum = 0;
    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::instDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

	doPercussionToggle(eNum);
 
}

void MainWindowImpl::doPercussionToggle(int eNum)
{

	   cout << "eNum = " << eNum << endl;
    // toggele the percussion
    if (percussionEnabled(eNum) == false) {
        percussion(on, eNum);
    } else  {
        percussion(off, eNum);
    }
}

/***************************************************************\
* Name: percussion(int)											*
* Parameters: int onOff - Tells function to turn percussion on or	*
* off															*
* Description: When this function is called it is passed either	*
* 'on' or 'off' which is defined as '0' or '1'. This function	*
* will then send the percussion change command to the PIC with the	*
* correct parameters to turn it on or off.						*
\***************************************************************/
void percussion(int onOff, int btNum){
	

    unsigned char percussionToggleVal;
    percussionMe = getWindowPointer();

    //if you want to turn the percussion on but percussion is already on , return
    if(onOff == on && percussionEnabled(btNum) == true){
        return;
    }
    //if you want to turn the percussion off but percussion is already off , return
    if(onOff == off && percussionEnabled(btNum) == false){
        return;
    }

    if(onOff == on){
        percussionEnable[btNum] = true;
        percussionMe->percussionLbl->setText("Percussion : On ");
        percussionMe->profileCurPercussion->setText("On");
        percussionMe->consoleWriteStatus("Percussion On");
        percussionToggleVal = 0x01;
		//when percussion instrument is enabled, the soundfont should be TimGM6Mb, by calling this function it will be loaded
		percussionMe->changeAppSynthProgram(0 , btNum);

    }else{
        percussionEnable[btNum] = false;
        percussionMe->percussionLbl->setText("percussion : Off ");
        percussionMe->profileCurPercussion->setText("Off");
        percussionMe->consoleWriteStatus("percussion Off");
        percussionToggleVal = 0x00;
    }

    //USB Command, BT Command, Data
    sendMessageToEtar(0xAF, 0x32, percussionToggleVal, btNum);

}



/***************************************************************\
* Name: percussionEnabled()									    *
* Parameters: N/A												*
* Description: This function will return the status of the		*
* percussion enabled flag. It is used by other functions to obtain	*
* the status of the percussion feature.							*
\***************************************************************/
bool percussionEnabled(int btNum){
    if (percussionEnable[btNum] == true) {
        return true;
    } else {
        return false;
    }
}

/***************************************************************\
* Name:	getpercussionStatus()										*
* Parameters: N/A												*
* Description: This function is called when the user selects a	*
* new device from the drop down menu on the SoundFont page. It	*
* will update the percussion GUI with the currently selected		*
* options for that device.										*
\***************************************************************/
void MainWindowImpl::getPercussionStatus(){
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::instDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (percussionEnable[eNum] == true){
        MainWindowImpl::percussionLbl->setText("percussion : On ");
        MainWindowImpl::profileCurPercussion->setText("On");
    } else {
        MainWindowImpl::percussionLbl->setText("percussion : Off ");
        MainWindowImpl::profileCurPercussion->setText("Off");
    }
}

/***************************************************************\
* Name: syncpercussion()										    *
* Parameters: N/A												*
* Description: This function will sync the percussion value on the *
* PIC with the selected option in the app.						*
\***************************************************************/
void syncPercussion(int btNum){
    unsigned char percussionSyncVal;
    if(percussionEnabled(btNum) == true){
        percussionSyncVal = 0x01;
    } else if (percussionEnabled(btNum) == false) {
        percussionSyncVal = 0x00;
    }

    sendMessageToEtar(0xAF, 0x32, percussionSyncVal, btNum);
}

/****************************************************************************************\
* Load Profile Functions															     *
\****************************************************************************************/
/***************************************************************\
* Name: loadProfilepercussion(char*)							    *
* Parameters: char* loadPercussion - the percussion value from profile	*
* Description: When the user loads a profile, this function is	*
* called and passed the value of the percussion setting, which is	*
* either "On" or "Off". It will check if the percussion function	*
* is not already in the desired state, and then change it if	*
* need be.														*
\***************************************************************/
void loadProfilePercussion(char* loadPercussion){
    int eNum = 0;

    percussionMe = getWindowPointer();

    if (percussionMe->isConcertMode() == true){
#ifndef mini6410
        QString eName = percussionMe->profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (strcmp(loadPercussion, "On") == 0) {
        if (percussionEnabled(eNum) == false){
            percussion(on,eNum);
        }
    } else if (strcmp(loadPercussion, "Off") == 0){
        if (percussionEnabled(eNum) == true){
            percussion(off,eNum);
        }
    }
}

/***************************************************************\
* Name: updatepercussionProfile									*
* Parameters: N/A												*
* Description: Updates all the labels on the profile page with	*
* the current percussion settings for the selected device on the	*
* profile page.													*
\***************************************************************/
void MainWindowImpl::updatePercussionProfile(){
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (percussionEnable[eNum] == true){
        MainWindowImpl::profileCurPercussion->setText("On");
    } else {
        MainWindowImpl::profileCurPercussion->setText("Off");
    }
}

/*****************************************************************************************\
 * Vector Functions																	   	  *
\*****************************************************************************************/
/***************************************************************\
* Name:void newpercussionVectorElement							    *
* Parameters: N/A												*
* Description: This function will resize all vectors used in	*
* percussion.cpp to be 1 element larger. If the vector needs a		*
* default value, that value is passed to it though append().	*
\***************************************************************/
void newPercussionVectorElement(){
    percussionEnable.append(false);
}

/***************************************************************\
* Name: void delpercussionVectorElement						    *
* Parameters: int vPos - vector position						*
* Description: This function will remove the element at position*
* vPos in all vectors used by percussion.cpp						*
\***************************************************************/
void delPercussionVectorElement(int vPos){
    percussionEnable.remove(vPos);
}

/***************************************************************\
* Name:	void delBtVector									    *
* Parameters: N/A												*
* Description: This function will clear all vectors used in		*
* percussion.cpp and release all memory used by them.			*
\***************************************************************/
void delPercussionVector(){
    percussionEnable.clear();
}
