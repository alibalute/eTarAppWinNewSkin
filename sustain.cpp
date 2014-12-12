#include "StdAfx.h"
#include "mainwindowimpl.h"
#include "sustain.h"
#include "bluetooth.h"
#include "winmm.h"
//#include "libusb2.h"

//#include "mac_bluetooth.h"

QVector<bool> sustainEnable(1, true);
const int on = 0;
const int off = 1;

MainWindowImpl *susMe;

 unsigned char susToggleVal;

bool instSustain[128] = {
    false,	//Acoustic Grand Piano
    false,	//Bright Grand Piano
    false,	//Electric Grand Piano
    false,	//Honky Tonk Grand Piano
    false,	//Electric Piano 1
    false,	//Electric Piano 2
    false,	//Harpsichord
    false,	//Clavi
    false,	//Celesta
    false,	//Glockenspiel
    true,	//Music Box
    false,	//Vibraphone
    false,	//Marimba
    false,	//Xylophone
    false,	//Tubular Bells
    false,	//Dulcimer
    true,	//Drawbar Organ
    true,	//Percussive Organ
    true,	//Rock Organ
    true,	//Church Organ
    true,	//Reed Organ
    true,	//Accordion
    true,	//Harmonica
    true,	//Tango Accordion
    false,	//Acoustic Guitar (nylon)
    false,	//Acoustic Guitar (steel)
    false,	//Electric Guitar (jazz)
    false,	//Electric Guitar (clean)
    false,	//Electric Guitar (muted)
    true,	//Overdriven Guitar
    true,	//Distortion Guitar
    false,	//Guitar Harmonics
    false,	//Acoustic Bass
    false,	//Electric Bass (finger)
    false,	//Electric Bass (pick)
    false,	//Fretless Bass
    false,	//Slap Bass 1
    false,	//Slap Bass 2
    false,	//Synth Bass 1
    false,	//Synth Bass 2
    true,	//Violin
    true,	//Viola
    true,	//Cello
    true,	//Contrabass
    true,	//Tremolo Strings
    false,	//Pizzicato Strings
    false,	//Orchestral Harp
    false,	//Timpani
    true,	//String Ensembles 1
    true,	//String Ensembles 2
    true,	//Synth Strings 1
    true,	//Synth Strings 2
    true,	//Choir Aahs
    true,	//Voice Oohs
    true,	//Synth Voice
    false,	//Orchestra Hit
    true,	//Trumpet
    true,	//Trombone
    true,	//Tuba
    true,	//Muted Trumpet
    true,	//French Horn
    true,	//Brass Section
    true,	//Synth Brass 1
    true,	//Synth Brass 2
    true,	//Soprano Sax
    true,	//Alto Sax
    true,	//Tenor Sax
    true,	//Baritone Sax
    true,	//Oboe
    true,	//English Horn
    true,	//Bassoon
    true,	//Clarinet
    true,	//Piccolo
    true,	//Flute
    true,	//Recorder
    true,	//Pan Flute
    true,	//Blown Bottle
    true,	//Shakuhachi
    true,	//Whistle
    true,	//Ocarina
    true,	//Square Lead (Lead 1)
    true,	//Saw Lead (Lead)
    true,	//Calliope Lead (Lead 3)
    true,	//Chiff Lead (Lead 4)
    true,	//Charang Lead (Lead 5)
    true,	//Voice Lead (Lead 6)
    true,	//Fifths Lead (Lead 7)
    true,	//Bass + Lead (Lead 8)
    true,	//New Age (Pad 1)
    true,	//Warm Pad (Pad 2)
    true,	//Polysynth (Pad 3)
    true,	//Choir (Pad 4)
    false,	//Bowed (Pad 5)
    false,	//Metallic (Pad 6)
    true,	//Halo (Pad 7)
    true,	//Sweep (Pad 8)
    true,	//Rain (FX 1)
    true,	//Sound Track (FX 2)
    false,	//Crystal (FX 3)
    false,	//Atmosphere (FX 4)
    false,	//Brightness (FX 5)
    true,	//Goblins (FX 6)
    true,	//Echoes (FX 7)
    true,	//Sci-Fi (FX 8)
    false,	//Sitar
    false,	//Banjo
    false,	//Shamisen
    false,	//Koto
    false,	//Kalimba
    true,	//Bag Pipe
    true,	//Fiddle
    true,	//Shanai
    false,	//Tinkle Bell
    false,	//Agogo
    false,	//Pitched Percussion
    false,	//Woodblock
    false,	//Taiko Drum
    false,	//Melodic Tom
    false,	//Synth Drum
    false,	//Reverse Cymbal
    false,	//Guitar Fret Noise
    false,	//Breath Noise
    true,	//Seashore
    false,	//Bird Tweet
    false,	//Telephone Ring
    true,	//Helicopter
    true,	//Applause
    false	//Gunshot
};

/****************************************************************************************\
* Sustain Functions																	     *
\****************************************************************************************/
/***************************************************************\
* Name: sustainButtonPressed()									*
* Parameters: ---												*
* Description: When the user pressed the button to toggle the	*
* sustain effect this function is called. It will check the		*
* sustain enable flag and pass the sustain function the correct	*
* parameter.													*
\***************************************************************/
void MainWindowImpl::sustainButtonPressed() {
    int eNum = 0;
    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::instDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }
	doSustainToggle(eNum);
	    //USB Command, BT Command, Data
    sendMessageToEtar(0x80, 0x01, susToggleVal, eNum);
 
}


void MainWindowImpl::doSustainToggle(int eNum)
{
	 cout << "eNum = " << eNum << endl;
    // toggele the sustain
    if (sustainEnabled(eNum) == false) {
        sustain(on, eNum);
    } else  {
        sustain(off, eNum);
    }


}

/***************************************************************\
* Name: sustain(int)											*
* Parameters: int onOff - Tells function to turn sustain on or	*
* off															*
* Description: When this function is called it is passed either	*
* 'on' or 'off' which is defined as '0' or '1'. This function	*
* will then send the sustain change command to the PIC with the	*
* correct parameters to turn it on or off.						*
\***************************************************************/
void  MainWindowImpl::sustain(int onOff, int btNum){
   
    susMe = getWindowPointer();

    //if you want to turn the sustain on but sustain is already on , return
    if(onOff == on && susMe->sustainEnabled(btNum) == true){
        return;
    }
    //if you want to turn the sustain off but sustain is already off , return
    if(onOff == off && susMe->sustainEnabled(btNum) == false){
        return;
    }

    if(onOff == on){
        sustainEnable[btNum] = true;
        susMe->susLbl->setText("Sustain Pedal: On ");
        susMe->profileCurSus->setText("On");
        susMe->consoleWriteStatus("Sustain On");
        susToggleVal = 0x01;
    }else{
        sustainEnable[btNum] = false;
        susMe->susLbl->setText("Sustain Pedal: Off ");
        susMe->profileCurSus->setText("Off");
        susMe->consoleWriteStatus("Sustain Off");
        susToggleVal = 0x00;
    }



}

void MainWindowImpl::setSustainFor(int instVal){
    susMe = getWindowPointer();

    int eNum = 0;
    if (susMe->isConcertMode() ==true){
#ifndef mini6410
        QString eName = susMe->instDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    // toggele the sustain
    if (instSustain[instVal] == true) {
        sustain(off, eNum);
    } else  {
        sustain(on, eNum);
    }
}

bool getSustainValueFor(int inst){
    if (instSustain[inst] == true) {
        return true;
    } else  {
        return false;
    }
}

/***************************************************************\
* Name: sustainEnabled()									    *
* Parameters: N/A												*
* Description: This function will return the status of the		*
* sustain enabled flag. It is used by other functions to obtain	*
* the status of the sustain feature.							*
\***************************************************************/
bool  MainWindowImpl::sustainEnabled(int btNum){
    if (sustainEnable[btNum] == true) {
        return true;
    } else {
        return false;
    }
}

/***************************************************************\
* Name:	getSustainStatus()										*
* Parameters: N/A												*
* Description: This function is called when the user selects a	*
* new device from the drop down menu on the SoundFont page. It	*
* will update the Sustain GUI with the currently selected		*
* options for that device.										*
\***************************************************************/
void MainWindowImpl::getSustainStatus(){
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::instDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (sustainEnable[eNum] == true){
        MainWindowImpl::susLbl->setText("Sustain Pedal: On ");
        MainWindowImpl::profileCurSus->setText("On");
    } else {
        MainWindowImpl::susLbl->setText("Sustain Pedal: Off ");
        MainWindowImpl::profileCurSus->setText("Off");
    }
}

/***************************************************************\
* Name: syncSustain()										    *
* Parameters: N/A												*
* Description: This function will sync the sustain value on the *
* PIC with the selected option in the app.						*
\***************************************************************/
void syncSustain(int btNum){
    unsigned char susSyncVal;
    if(susMe->sustainEnabled(btNum) == true){
        susSyncVal = 0x01;
    } else if (susMe->sustainEnabled(btNum) == false) {
        susSyncVal = 0x00;
    }

    sendMessageToEtar(0x80, 0x01, susSyncVal, btNum);
}

/****************************************************************************************\
* Load Profile Functions															     *
\****************************************************************************************/
/***************************************************************\
* Name: loadProfileSustain(char*)							    *
* Parameters: char* loadSus - the sustain value from profile	*
* Description: When the user loads a profile, this function is	*
* called and passed the value of the sustain setting, which is	*
* either "On" or "Off". It will check if the sustain function	*
* is not already in the desired state, and then change it if	*
* need be.														*
\***************************************************************/
void loadProfileSustain(char* loadSus){
    int eNum = 0;

    susMe = getWindowPointer();

    if (susMe->isConcertMode() == true){
#ifndef mini6410
        QString eName = susMe->profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (strcmp(loadSus, "On") == 0) {
        if (susMe->sustainEnabled(eNum) == false){
            susMe->sustain(on,eNum);
        }
    } else if (strcmp(loadSus, "Off") == 0){
        if (susMe->sustainEnabled(eNum) == true){
            susMe->sustain(off,eNum);
        }
    }
}

/***************************************************************\
* Name: updateSustainProfile									*
* Parameters: N/A												*
* Description: Updates all the labels on the profile page with	*
* the current sustain settings for the selected device on the	*
* profile page.													*
\***************************************************************/
void MainWindowImpl::updateSustainProfile(){
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (sustainEnable[eNum] == true){
        MainWindowImpl::profileCurSus->setText("On");
    } else {
        MainWindowImpl::profileCurSus->setText("Off");
    }
}

/*****************************************************************************************\
 * Vector Functions																	   	  *
\*****************************************************************************************/
/***************************************************************\
* Name:void newSustainVectorElement							    *
* Parameters: N/A												*
* Description: This function will resize all vectors used in	*
* sustain.cpp to be 1 element larger. If the vector needs a		*
* default value, that value is passed to it though append().	*
\***************************************************************/
void newSustainVectorElement(){
    sustainEnable.append(false);
}

/***************************************************************\
* Name: void delSustainVectorElement						    *
* Parameters: int vPos - vector position						*
* Description: This function will remove the element at position*
* vPos in all vectors used by sustain.cpp						*
\***************************************************************/
void delSustainVectorElement(int vPos){
    sustainEnable.remove(vPos);
}

/***************************************************************\
* Name:	void delBtVector									    *
* Parameters: N/A												*
* Description: This function will clear all vectors used in		*
* sustain.cpp and release all memory used by them.			*
\***************************************************************/
void delSustainVector(){
    sustainEnable.clear();
}
