#include "StdAfx.h"
#include "soundfont.h"
#include "bluetooth.h"
//#include "libusb2.h"
#include "winmm.h"
#include "sustain.h"
#include "percussion.h"
#include "recording.h"

////#include "mac_bluetooth.h"

const int on = 0;
const int off = 1;

QString sfFilePath = NULL;
QByteArray sfByteArray;
const char * soundFontFile = NULL;

fluid_synth_t *sf_synth;
#ifdef synthApp
fluid_synth_t *instPlaybackSynth;
#endif
MainWindowImpl *sfMe;

QVector<int> curAppInstIndex (1, 0); //program Index, (which instrument in list of app instruments)
QVector<int> curEtarInstIndex (1, 0); //which instrument in list of etar instruments
/*****************************************************************************************\
 * SoundFont Functions																	  *
\*****************************************************************************************/
/***************************************************************\
* Name: etarInstrumentListSelected(int)						    *
* Parameters: int index - index value from drop down menu	    *
* Description: When the user selects an on board instrument     *
* from the drop down menu on the GUI, this function gets	    *
* passed the index value, which then gets transferred over USB  *
* to the eTar. The eTar will use that value to change the	    *
* on board synth instrument.								    *
\***************************************************************/
void MainWindowImpl::etarInstrumentListSelected(int progIndex)
{
    

    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::instDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

	changeEtarSynthProgram(progIndex , eNum);

 

    //USB Command, BT Command, Data
    sendMessageToEtar(0x9B, 0x16, (unsigned char)progIndex, eNum);
}
/////changeEtarSynthProgram
////
void MainWindowImpl::changeEtarSynthProgram(int progIndex , int eNum)
{
	etarInstrumentList->setCurrentIndex(progIndex);

	curEtarInstIndex[eNum] = (unsigned char)progIndex;
	profileCurEtarSynth->setNum(progIndex + 1);

	


	
}

///////////
///////////
void syncSynthInst(int btNum){
    //USB Command, BT Command, Data
    sendMessageToEtar(0x9B, 0x16, curEtarInstIndex[btNum], btNum);
}

/***************************************************************\
* Name: loadSoundFontPressed()									    *
* Parameters: ---											    *
* Description: When the user presses the button to load a	    *
* SoundFont file from the GUI, this function is called. It	    *
* will open a file browser and prompt the user to select a	    *
* *.sf2 file. It will then take the file path returned and	    *
* load the SoundFont file located there.					    *
\***************************************************************/
void MainWindowImpl::loadSoundFontPressed() {
    QByteArray fileNameArray;
    char * mySfFileName;

    sf_synth = getActiveSynth();

    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::instDevSelect->currentText();
        eNum = getEtarNum(eName);
        sf_synth = getConcertSynth(eNum);
#endif
    } else {
        sf_synth = getActiveSynth();
        eNum = 0;
    }



    appInstrumentList->setCurrentIndex(0);

#ifdef ubuntu_dev
    sfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "./soundfonts", tr("Soundfont File(*.sf2)"));
#elif defined ubuntu
	#ifdef freeVersion
		sfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "/usr/share/vTar Lite/Data/soundfonts", tr("Soundfont File(*.sf2)"));
	#else
		sfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "/usr/share/vTar/Data/soundfonts", tr("Soundfont File(*.sf2)"));
	#endif
#elif defined macosx
	#ifdef freeVersion
		sfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "vTar Lite.app/Contents/Resources/soundfonts", tr("Soundfont File(*.sf2)"));
	#else
		sfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "eTarApp.app/Contents/Resources/soundfonts", tr("Soundfont File(*.sf2)"));
	#endif
#elif defined mini6410
    sfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "/home/balute/soundfonts", tr("Soundfont File(*.sf2)"));
#else
	sfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "./soundfonts", tr("Soundfont File(*.sf2)"));
#endif

    if (sfFilePath != NULL){
        QFileInfo sfFileInfo(sfFilePath);
        QString sfFileName = sfFileInfo.fileName();

        fileNameArray = sfFileName.toLocal8Bit();
        mySfFileName = fileNameArray.data();

        sfByteArray = sfFilePath.toLocal8Bit();
        soundFontFile = sfByteArray.data();

#ifdef withConsole
        cout << "Loading " << mySfFileName << "...\n";
#endif

#ifndef mini6410
        MainWindowImpl::curSfLbl->setText(sfFileName);
#endif
        MainWindowImpl::profileCurSf->setText(sfFileName);
				
       
		if (sfont_id)
			fluid_synth_sfunload	(	sf_synth, sfont_id , true ); //if sfont is already loaded, unload it befor loadin a new one
		sfont_id = fluid_synth_sfload(sf_synth, soundFontFile, 1);
		

        char* fsError = fluid_synth_error(sf_synth);
#ifdef withConsole
        cout << "FluidSynth Error: " << fsError << "\n";
#endif

	// when a soundfont is selected if the percussion instrument is on should turn off
	if (percussionEnabled(eNum) == true) 
		doPercussionToggle(eNum) ;

    } else {
#ifdef withConsole
        cout << "No SoundFont Selected.\n";
#endif
    }
}

//this funtion is called when application instrument list is selected
//#ifdef syntapp
void MainWindowImpl::appInstrumentListSelected(int progIndex)
{
	  int eNum = 0;
	  

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::instDevSelect->currentText();
        eNum = getEtarNum(eName);
        sf_synth = getConcertSynth(eNum);
#endif
    } else {
        sf_synth = getActiveSynth();
        eNum = 0;
    }

	changeAppSynthProgram(progIndex , eNum);

		// when an instrument is selected if the percussion instrument is on, should turn off
	if (percussionEnabled(eNum) == true) 
		doPercussionToggle(eNum) ;

}
//#endif

/***************************************************************\
* Name: void changeAppSynthProgram								    *
* Parameters: int progIndex - index of program				    *
* Description: This function will change the current program of	*
* the loaded SoundFont for the instrument selected by the		*
* Concert Mode drop down menu on the SoundFont page.			*
\***************************************************************/
#ifdef synthApp
void MainWindowImpl::changeAppSynthProgram(int progIndex , int eNum){

	



    appInstrumentList->setCurrentIndex(progIndex);
#ifndef mini6410

    instPlaybackSynth = getPlaybackSynth();
    curSfLbl->setText(appInstrumentList->currentText());
#endif
    profileCurAppSynth->setNum(progIndex + 1);
	profileCurSf->setText("TimGM6mb.sf2");

#ifndef mini6410
    if (recordingOn() == true){
        writeProgramChange(progIndex, eNum);
    }
#endif

#ifdef windows
	
	if (sfont_id)
			fluid_synth_sfunload	(	sf_synth,sfont_id,true); //if sfont is already loaded, unload it befor loadin a new one
    sfont_id = fluid_synth_sfload(sf_synth, ".//soundfonts//TimGM6mb.sf2", 1);
	cout << " sf id after loading :" << sfont_id << "\n";

	
	if (play_sfont_id)
			fluid_synth_sfunload	(	instPlaybackSynth,play_sfont_id,true); //if sfont is already loaded, unload it befor loadin a new one
	play_sfont_id = fluid_synth_sfload(instPlaybackSynth, ".//soundfonts//TimGM6mb.sf2", 1);
	cout << " sf play id after loading :" << play_sfont_id << "\n";
#elif defined macosx
	#ifdef freeVersion
		if (sfMe->sfont_id)
			fluid_synth_sfunload	(	sf_synth,sfMe->sfont_id,true); //if sfont is already loaded, unload it befor loadin a new one
		sfMe->sfont_id = fluid_synth_sfload(sf_synth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);

		if (sfMe->play_sfont_id)
			fluid_synth_sfunload	(	instPlaybackSynth,sfMe->play_sfont_id,true); //if sfont is already loaded, unload it befor loadin a new one		
		sfMe->play_sfont_id = fluid_synth_sfload(instPlaybackSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
	#else
		if (sfont_id)
			fluid_synth_sfunload	(	sf_synth,sfont_id,true); //if sfont is already loaded, unload it befor loadin a new one
		sfont_id = fluid_synth_sfload(sf_synth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);

		if (play_sfont_id)
			fluid_synth_sfunload	(	instPlaybackSynth,play_sfont_id,true); //if sfont is already loaded, unload it befor loadin a new one
		play_sfont_id = fluid_synth_sfload(instPlaybackSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		//MainWindowImpl::sfont_id = fluid_synth_sfload(sf_synth, "../Resources/soundfonts/TimGM6mb.sf2", 1);
		//MainWindowImpl::play_sfont_id = fluid_synth_sfload(instPlaybackSynth, "../Resources/soundfonts/TimGM6mb.sf2", 1);

	#endif
#elif defined ubuntu_dev
    sfMe->sfont_id = fluid_synth_sfload(sf_synth, "./soundfonts/TimGM6mb.sf2", 1);
    sfMe->play_sfont_id = fluid_synth_sfload(instPlaybackSynth, "./soundfonts/TimGM6mb.sf2", 1);
#elif defined ubuntu
	#ifdef freeVersion
		sfMe->sfont_id = fluid_synth_sfload(sf_synth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
		sfMe->play_sfont_id = fluid_synth_sfload(instPlaybackSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
	#else
		sfMe->sfont_id = fluid_synth_sfload(sf_synth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
		sfMe->play_sfont_id = fluid_synth_sfload(instPlaybackSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
	#endif
#else
    sfont_id = fluid_synth_sfload(sf_synth, "/home/balute/soundfonts/TimGM6mb.sf2", 1);
#endif

    fluid_synth_program_select(sf_synth, 0, sfont_id, 0, progIndex);
    fluid_synth_program_select(sf_synth, 1, sfont_id, 0, progIndex);
    fluid_synth_program_select(sf_synth, 2, sfont_id, 0, progIndex);
    fluid_synth_program_select(sf_synth, 3, sfont_id, 0, progIndex);

#ifndef mini6410
    fluid_synth_program_select(instPlaybackSynth, 0, play_sfont_id, 0, progIndex);
    fluid_synth_program_select(instPlaybackSynth, 1, play_sfont_id, 0, progIndex);
#endif
    curAppInstIndex[eNum] = progIndex;
    setSustainFor(progIndex); //some instrument need the sustain to be on
	


}
#endif

/*****************************************************************************************\
 * Profile Load Functions																  *
\*****************************************************************************************/
/***************************************************************\
* Name: loadProfileSoundfont(char*)							    *
* Parameters: char* soundFontName - saved soundfont in profile  *
* Description: When the user loads a profile, this function is	*
* called and passed the name of the SoundFont saved in the		*
* profile. It checks if it matches any of the SoundFonts in the *
* drop down menu and sets it appropriately if so, otherwise it  *
* attempts to look for the saved SoundFont in the default		*
* SoundFont folder and loads it to the main synth.				*
\***************************************************************/
void loadProfileSoundfont(char *soundFontName){
    sfMe = getWindowPointer();

    if (sfMe->isConcertMode() == true){
#ifndef mini6410
        QString eName = sfMe->profDevSelect->currentText();
        int eNum = getEtarNum(eName);
        sf_synth = getConcertSynth(eNum);
#endif
    } else {
        sf_synth = getActiveSynth();
    }

#ifdef windows
        char loadSoundFont[100] = "./soundfonts/";
#elif defined macosx
	 char loadSoundFont[100] = "eTarApp.app/Contents/Resources/soundfonts/";
#endif
        strcat(loadSoundFont, soundFontName);
#ifdef withConsole
        cout << loadSoundFont << "\n";
#endif
		if (sfMe->sfont_id)
			fluid_synth_sfunload	(	sf_synth,sfMe->sfont_id , true); //if sfont is already loaded, unload it befor loadin a new one	
		sfMe->sfont_id = fluid_synth_sfload(sf_synth, loadSoundFont, 1);
    
}

/***************************************************************\
* Name: loadProfileAppSynth(char*)									*
* Parameters: char* synthNumChar - index value for synth inst   *
* Description: When the user loads a profile, this function is	*
* called and passed the index value of the on-board synth		*
* instrument selection. It converts it to int, subtracts 1 to	*
* match the index starting at 0, and then sets the synth		*
* instrument drop down menu to the approriate index. This will	*
* activate the signal connected to that drop down menu and		*
* effectively change the on board synth instrument based on the *
* saved value.													*
\***************************************************************/
void loadProfileAppSynth(char* synthNumChar){

    int synthNum = atoi(synthNumChar);
    synthNum = synthNum - 1;
    sfMe = getWindowPointer();


    int eNum = 0;

    if (sfMe->isConcertMode() == true){
#ifndef mini6410
        QString eName = sfMe->profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    sfMe->appInstrumentList->setCurrentIndex(synthNum);
    sfMe->changeAppSynthProgram(synthNum , eNum);
#ifndef mini6410
    sfMe->curSfLbl->setText(sfMe->appInstrumentList->currentText());
#endif
    sfMe->profileCurAppSynth->setNum(synthNum + 1);
}


/***************************************************************\
* Name: loadProfileEtarSynth(char*)									*
* Parameters: char* synthNumChar - index value for synth inst   *
* Description: When the user loads a profile, this function is	*
* called and passed the index value of the on-board synth		*
* instrument selection. It converts it to int, subtracts 1 to	*
* match the index starting at 0, and then sets the synth		*
* instrument drop down menu to the approriate index. This will	*
* activate the signal connected to that drop down menu and		*
* effectively change the on board synth instrument based on the *
* saved value.													*
\***************************************************************/
void loadProfileEtarSynth(char* synthNumChar){

    int synthNum = atoi(synthNumChar);
	 synthNum = synthNum - 1;
    sfMe = getWindowPointer();


    int eNum = 0;

    if (sfMe->isConcertMode() == true){
#ifndef mini6410
        QString eName = sfMe->profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }


    sfMe->etarInstrumentList->setCurrentIndex(synthNum);
    sfMe->profileCurEtarSynth->setNum(synthNum );
	sfMe->changeEtarSynthProgram(synthNum , eNum);
}


/***************************************************************\
* Name: updateAppInstProfile										*
* Parameters: N/A												*
* Description: Updates all the labels on the profile page with	*
* the current instrument settings for the selected device on the*
* profile page.													*
\***************************************************************/


void MainWindowImpl::updateAppInstProfile(){
    int eNum = 0;


    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    MainWindowImpl::profileCurAppSynth->setNum(curAppInstIndex[eNum]);
}

/***************************************************************\
* Name: updateEtarInstProfile										*
* Parameters: N/A												*
* Description: Updates all the labels on the profile page with	*
* the current instrument settings for the selected device on the*
* profile page.													*
\***************************************************************/


void MainWindowImpl::updateEtarInstProfile(){
    int eNum = 0;


    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    MainWindowImpl::profileCurEtarSynth->setNum(curEtarInstIndex[eNum] );
}

/***************************************************************\
* Name:	getInstStatus()											*
* Parameters: N/A												*
* Description: This function is called when the user selects a	*
* new device from the drop down menu on the SoundFont page. It	*
* will update the SoundFont GUI with the currently selected		*
* options for that device.										*
\***************************************************************/
void MainWindowImpl::getInstStatus(){
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::instDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    MainWindowImpl::appInstrumentList->setCurrentIndex(curAppInstIndex[eNum]);
#ifndef mini6410
    MainWindowImpl::curSfLbl->setText(appInstrumentList->currentText());
#endif
    MainWindowImpl::etarInstrumentList->setCurrentIndex(curEtarInstIndex[eNum]);
}

int MainWindowImpl::getSfIndex(int btNum){
    return curAppInstIndex[btNum];
}

/*****************************************************************************************\
 * Vector Functions																	   	  *
\*****************************************************************************************/
/***************************************************************\
* Name:void newSfVectorElement								    *
* Parameters: N/A												*
* Description: This function will resize all vectors used in	*
* soundfont.cpp to be 1 element larger. If the vector needs a	*
* default value, that value is passed to it though append().	*
\***************************************************************/
void newSfVectorElement(){
    curAppInstIndex.append(0);
    curEtarInstIndex.append(0);
}

/***************************************************************\
* Name: void delSfVectorElement								    *
* Parameters: int vPos - vector position						*
* Description: This function will remove the element at position*
* vPos in all vectors used by soundfont.cpp						*
\***************************************************************/
void delSfVectorElement(int vPos){
    curAppInstIndex.remove(vPos);
    curEtarInstIndex.remove(vPos);
}

/***************************************************************\
* Name:	void delBtVector									    *
* Parameters: N/A												*
* Description: This function will clear all vectors used in		*
* soundfont.cpp and release all memory used by them.			*
\***************************************************************/
void delSfVector(){
    curAppInstIndex.clear();
    curEtarInstIndex.clear();
}
