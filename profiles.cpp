#include "StdAfx.h"
#include "profiles.h"
#include "soundfont.h"
#include "tuning.h"
#include "sustain.h"
#include "percussion.h"
#include "settings.h"
#include "vibrato.h"
#include "effects.h"
#include "volume.h"
#include "scale.h"
#include "transpose.h"
#include "freqtable.h"


#include <fstream>

void delay();
/*****************************************************************************************\
 * Profile Variables																	  *
\*****************************************************************************************/
MainWindowImpl *profileMe;		//pointer to GUI Window
//console *profConsole;
QString profileName;			//name of current profile

#define PROFSEPARATORS " "		//token sparators
char *profLoadSettings[20];		//array to hold profile tokens
char profileArray[2000];		//array to hold profile settings

//the current settings are kept in these arrays as a string to save
char profName[100], profSoundFont[100], profAppSynth[100], profSus[100], profTune[100], profQTone[100], \
	profVibrato[100], profTap[100], profLeftHand[100], profChorus[100], profReverb[100], \
	profMod[100], profVolume[100], profScale[100], profTonic[100], profTrans[100], profFreqTable[100] , \
	profPercussion[100] , profChord[100] ,  profEtarSynth[100];

/*****************************************************************************************\
 * New Profile Functions																  *
\*****************************************************************************************/
/***************************************************************\
* Name: profileNewPressed()									    *
* Parameters: N/A											    *
* Description: When the user pressed the new profile button,	*
* this function will change the page of the profile stacked		*
* widget to the new profile page.								*
\***************************************************************/
void MainWindowImpl::profileNewPressed(){
    MainWindowImpl::profileStacked->setCurrentIndex(1);
}

/***************************************************************\
* Name: profileCreatePressed()								    *
* Parameters: N/A											    *
* Description: When the user presses the create button on the	*
* new profile page, this function is called. It obtains the		*
* name typed into the text box, and checks if it is blank or	*
* starts with a space. It is blank or starts with a space, it	*
* is an invalid name. Otherwise it will save the profile name,	*
* change the title to reflect the current profile, enable the	*
* profile save button, and change the profile stacked widget	*
back to the current settings page.								*
\***************************************************************/
void MainWindowImpl::profileCreatePressed(){
    profileName = MainWindowImpl::profileNameTxtBox->text();
    //checks if profile name field is blank or starts with a space
    if (profileName == "" || profileName.startsWith(" ") == true){
		consoleWriteWarning("No name or unrecognized name entered. Try again");
    } else {
        //updates the title string for the profile page
        QString curProfileLabel = "Current Settings for ";
        curProfileLabel.append(profileName);
        MainWindowImpl::profileCurSet->setText(curProfileLabel);
        MainWindowImpl::profileSave->setEnabled(true);
        MainWindowImpl::profileStacked->setCurrentIndex(0);
    }
}

/*****************************************************************************************\
 * Load Profile Functions																  *
\*****************************************************************************************/
/***************************************************************\
* Name: profileLoadPressed()									*
* Parameters: N/A											    *
* Description: When the user presses the load profile button	*
* this function is called. It first opens a file browser to		*
* the profile folder and looks for an ".epro" file for eTar		*
* profile. It will then tokenize the profile file and place		*
* each setting value into an array. Then it closes the file and *
* calls a function that will update all the settings with the	*
* values saved in the profile									*
\***************************************************************/
void MainWindowImpl::profileLoadPressed(){
    QString loadProfilePath, loadProfileName, tmpNum, tmpStr;
    QByteArray loadPathBa, loadProfNameBa;
    QFileInfo loadProfileInfo;
    char *loadPath, *loadProfName;

    fstream profLoadFile;
    char * args[17];            // pointers to arg strings
    char ** arg;                // working pointer thru args
    int count, table;

    //gets the user selected profile to load
	#ifdef ubuntu
		loadProfilePath = QFileDialog::getOpenFileName(this, tr("Load Profile"), "./profiles", tr("eTar Profile(*.epro)"));
	#elif defined macosx
		#ifdef freeVersion
			loadProfilePath = QFileDialog::getOpenFileName(this, tr("Load Profile"), "vTar Lite.app/Contents/Resources/profiles", tr("eTar Profile(*.epro)"));
		#else
			loadProfilePath = QFileDialog::getOpenFileName(this, tr("Load Profile"), "eTarApp.app/Contents/Resources/profiles", tr("eTar Profile(*.epro)"));
		#endif
	#else
		loadProfilePath = QFileDialog::getOpenFileName(this, tr("Load Profile"), "./profiles", tr("eTar Profile(*.epro)"));
	#endif

    //loadProfilePath will be NULL if the user presses 'Cancel'
    if (loadProfilePath != NULL){
        //get profile name
        loadProfileInfo.setFile(loadProfilePath);
        loadProfileName = loadProfileInfo.fileName();
        loadProfileName.chop(5); // remove '.epro' from file name

        //convert file path to char*
        loadPathBa = loadProfilePath.toLocal8Bit();
        loadPath = loadPathBa.data();

        //convert file name to char*
        loadProfNameBa = loadProfileName.toLocal8Bit();
        loadProfName = loadProfNameBa.data();

        //opens the selected file
        if (!profLoadFile.is_open()){
            profLoadFile.open(loadPath, fstream::in);
        }

        if (profLoadFile.is_open()){
			tmpStr = loadProfName;
            consoleWriteStatus("Profile " + tmpStr + " opened");
          //  while (!profLoadFile.eof()) {
                //gets the first line of file. all settings are saved on one line.
                profLoadFile.getline(profileArray, 100);
                arg = args;

                // tokenize input
                *arg = strtok(profileArray,PROFSEPARATORS);

                //place each token of the profile into the *args[] array
                count = 0;
                while (*arg != NULL) {
                    arg++;
                    *arg = strtok(NULL,PROFSEPARATORS);
                    count++;
                }
               // break;
         //   }

			//write the profile name under profile icon in main window
			curProfileLbl->setText(loadProfName);

			tmpNum.setNum(count);
			consoleWriteStatus("Profile Token Count = " + tmpNum);

            //places each token into an array to be used
            for (int x = 0; x < 20; x++){
                profLoadSettings[x] = args[x];

            }

            //closes file and enables saving
            profLoadFile.close();

            //update application settings with profile settings
            updateSettings();
        }
    } else {
		consoleWriteWarning("No profile selected");
    }
}

/***************************************************************\
* Name: updateSettings()										*
* Parameters: N/A											    *
* Description: This function is called to update the application*
* settings with the ones contained in a profile file. This		*
* function is called from within the load profile function.		*
* After a profile has been loaded and the settings placed into	*
* an array, this function passes the appropriate setting from	*
* the array to the correct function to update the corresponding	*
* setting. It also updates the Current Settings label to reflect*
* the loaded profile name.										*
\***************************************************************/
void updateSettings(){
    profileMe = getWindowPointer();

    //profile name
    QString curProfileLabel2 = "Current Settings for ";
    profileName = profLoadSettings[0];
    curProfileLabel2.append(profileName);
    profileMe->profileCurSet->setText(curProfileLabel2);

    //soundfont
    profileMe->profileCurSf->setText(profLoadSettings[1]);
#ifndef mini6410
    profileMe->curSfLbl->setText(profLoadSettings[1]);
#endif
    loadProfileSoundfont(profLoadSettings[1]);
	delay();
    //synth instrument
    profileMe->profileCurAppSynth->setText(profLoadSettings[2]);
    //only if soudnfont is timGM, load synth profile, because if already another soundfont is loaded, calling this load profile, will change the soundfont
	if( strcmp( profLoadSettings[1] , "TimGM6mb.sf2") == 0) 
		loadProfileAppSynth(profLoadSettings[2]); //this function calls changeSoudnPorgam in soundfond.cpp which changes the sf to timGM.sf2
	delay();
    //sustain
    profileMe->profileCurSus->setText(profLoadSettings[3]);
    loadProfileSustain(profLoadSettings[3]);
	delay();
    //tuning
    profileMe->profileCurTune->setText(profLoadSettings[4]);
   // loadProfileTuning(profLoadSettings[4]);
	delay();
    //QuarterTones
    profileMe->profileCurQuart->setText(profLoadSettings[5]);
    loadProfileQTones(profLoadSettings[5]);
	delay();
    //Vibrato
    profileMe->profileCurVib->setText(profLoadSettings[6]);
    loadProfileVibrato(profLoadSettings[6]);
	delay();
    //Tapping
    profileMe->profileCurTap->setText(profLoadSettings[7]);
    loadProfileTapping(profLoadSettings[7]);
	delay();
    //Left Handed
    profileMe->profileCurLeft->setText(profLoadSettings[8]);
    loadProfileLefthand(profLoadSettings[8]);
	delay();
    //Chorus, Reverb & Mod effects
    profileMe->profileCurChorus->setText(profLoadSettings[9]);
    profileMe->profileCurReverb->setText(profLoadSettings[10]);
    profileMe->profileCurMod->setText(profLoadSettings[11]);
    loadProfileEffects(profLoadSettings[9], profLoadSettings[10], profLoadSettings[11]);
	delay();
   //Volume
    profileMe->profileCurVol->setText(profLoadSettings[12]);
    loadProfileVolume(profLoadSettings[12]);
	delay(); 
    //Scale & Tonic
    profileMe->profileCurScale->setText(profLoadSettings[13]);
    profileMe->profileCurTonic->setText(profLoadSettings[14]);
    loadProfileScaleTonic(profLoadSettings[13], profLoadSettings[14]);
	delay();
    //Transpose
    profileMe->profileCurTrans->setText(profLoadSettings[15]);
   loadProfileTranspose(profLoadSettings[15]);
	delay();
    //Freq Table
    profileMe->profileCurFreq->setText(profLoadSettings[16]);
    loadProfileFreqTable(profLoadSettings[16]);
	delay();
	//Percussion
    profileMe->profileCurPercussion->setText(profLoadSettings[17]);
    loadProfilePercussion(profLoadSettings[17]);
	delay();
	//Chord mode 
	profileMe->profileCurChord->setText(profLoadSettings[18]);
    loadProfileChord(profLoadSettings[18]);
	delay();
	//eTar synth
	profileMe->profileCurEtarSynth->setText(profLoadSettings[19]);
    loadProfileEtarSynth(profLoadSettings[19]);



	profileMe->profileSave->setEnabled(true);
}

/*****************************************************************************************\
 * Save Profile Functions																  *
\*****************************************************************************************/
/***************************************************************\
* Name: profileSavePressed()									*
* Parameters: N/A											    *
* Description: When the user presses the save profile button,	*
* this function is called. It opens a file browser to the		*
* profile folder and sets the file name to the selected profile	*
* name. If a file path was successfully selected, it first calls*
* a function that updates the placeholder variables with the	*
* currently selected settings from the eTar app. Then it calls	*
* a function that writes the values of these variables to		*
* the selected filepath.										*
\***************************************************************/
void MainWindowImpl::profileSavePressed(){
    QString saveProfilePath, profileNamePath;
#ifdef ubuntu
    profileNamePath = "./profiles/";
    profileNamePath.append(profileName);
    profileNamePath.append(".epro");
    saveProfilePath = QFileDialog::getSaveFileName(this, tr("Save Profile"), profileNamePath, tr("eTar Profile(*.epro)"));
#elif defined macosx
#ifdef freeVersion
    profileNamePath = "vTar Lite.app/Contents/Resources/profiles/";
#else
    profileNamePath = "eTarApp.app/Contents/Resources/profiles/";
#endif
    profileNamePath.append(profileName);
    profileNamePath.append(".epro");
    saveProfilePath = QFileDialog::getSaveFileName(this, tr("Save Profile"), profileNamePath, tr("eTar Profile(*.epro)"));
#else
    profileNamePath = "./profiles/";
    profileNamePath.append(profileName);
    profileNamePath.append(".epro");
    saveProfilePath = QFileDialog::getSaveFileName(this, tr("Save Profile"), profileNamePath, tr("eTar Profile(*.epro)"));
#endif

    //if saveProfilePath is NULL the user pressed 'Cancel'
    if (saveProfilePath != NULL){
        //updates the current setting variables
        getCurrentProfileValues();
        //writes current settings to specified file
        writeCurrentProfileValues(saveProfilePath);
    } else {
		consoleWriteWarning("Save file path not selected");
    }
}

/***************************************************************\
* Name: getCurrentProfileValues()								*
* Parameters: N/A											    *
* Description: This function is called to update all the setting*
* placeholder variables with the most currently selected		*
* settings. It gets all the current settings, converts them to	*
* a char* variable and stores them in the correct variable		*
* related to that setting. These variables are later written to	*
* the profile file.												*
\***************************************************************/
void getCurrentProfileValues(){
    profileMe = getWindowPointer();
    char *spaceChar = " ";

    //temp variables for converting values
    QString tempProfSoundFont, tempProfAppSynth, tempProfSus, tempProfTune, tempProfQTone, \
            tempProfVibrato, tempProfTap, tempProfLeftHand, tempProfChorus, tempProfReverb, \
            tempProfMod, tempProfVolume, tempProfScale, tempProfTonic, tempProfTrans, \
			tempProfFreqTable , tempProfPercussion , tempProfChord , tempProfEtarSynth;

    QByteArray tempNameBa, tempSoundFontBa, tempSynthBa, tempSusBa, tempTuneBa, tempQToneBa, \
            tempVibratoBa, tempTapBa, tempLeftHandBa, tempChorusBa, tempReverbBa, tempModBa, \
            tempVolumeBa, tempScaleBa, tempTonicBa, tempTransBa, tempFreqTableBa , tempPercussionBa,\
			tempChordBa , tempEtarSynthBa;

    //placeholders to copy into global variables
    char *profName2, *profSoundFont2, *profAppSynth2, *profSus2, *profTune2, *profQTone2, \
            *profVibrato2, *profTap2, *profLeftHand2, *profChorus2, *profReverb2, *profMod2, \
            *profVolume2, *profScale2, *profTonic2, *profTrans2, *profFreqTable2 , *profPercussion2,\
			*profChord2 , *profEtarSynth2;

    //Profile Name
    tempNameBa = profileName.toLocal8Bit();
    profName2 = tempNameBa.data();
    strcat(profName2, spaceChar);
    strcpy(profName, profName2);

    //SoundFont
    tempProfSoundFont = profileMe->profileCurSf->text();	//gets current setting
    tempSoundFontBa = tempProfSoundFont.toLocal8Bit();		//converts to local 8-bit
    profSoundFont2 = tempSoundFontBa.data();				//places into char*
    strcat(profSoundFont2, spaceChar);						//appends a " "
    strcpy(profSoundFont, profSoundFont2);					//copies to global

    //Synth Instrument
    tempProfAppSynth = profileMe->profileCurAppSynth->text();
    tempSynthBa = tempProfAppSynth.toLocal8Bit();
    profAppSynth2 = tempSynthBa.data();
    strcat(profAppSynth2, spaceChar);
    strcpy(profAppSynth, profAppSynth2);

    //Sustain
    tempProfSus = profileMe->profileCurSus->text();
    tempSusBa = tempProfSus.toLocal8Bit();
    profSus2 = tempSusBa.data();
    strcat(profSus2, spaceChar);
    strcpy(profSus, profSus2);

    //Tuning
    tempProfTune = profileMe->profileCurTune->text();
    tempTuneBa = tempProfTune.toLocal8Bit();
    profTune2 = tempTuneBa.data();
    strcat(profTune2, spaceChar);
    strcpy(profTune, profTune2);

    //Quarter Tones
    tempProfQTone = profileMe->profileCurQuart->text();
    tempQToneBa = tempProfQTone.toLocal8Bit();
    profQTone2 = tempQToneBa.data();
    strcat(profQTone2, spaceChar);
    strcpy(profQTone, profQTone2);

    //Vibrato
    tempProfVibrato = profileMe->profileCurVib->text();
    tempVibratoBa = tempProfVibrato.toLocal8Bit();
    profVibrato2 = tempVibratoBa.data();
    strcat(profVibrato2, spaceChar);
    strcpy(profVibrato, profVibrato2);

    //Tapping
    tempProfTap = profileMe->profileCurTap->text();
    tempTapBa = tempProfTap.toLocal8Bit();
    profTap2 = tempTapBa.data();
    strcat(profTap2, spaceChar);
    strcpy(profTap, profTap2);

    //Left-Handed
    tempProfLeftHand = profileMe->profileCurLeft->text();
    tempLeftHandBa = tempProfLeftHand.toLocal8Bit();
    profLeftHand2 = tempLeftHandBa.data();
    strcat(profLeftHand2, spaceChar);
    strcpy(profLeftHand, profLeftHand2);

    //Chorus
    tempProfChorus= profileMe->profileCurChorus->text();
    tempChorusBa = tempProfChorus.toLocal8Bit();
    profChorus2 = tempChorusBa.data();
    strcat(profChorus2, spaceChar);
    strcpy(profChorus, profChorus2);

    //Reverb
    tempProfReverb= profileMe->profileCurReverb->text();
    tempReverbBa = tempProfReverb.toLocal8Bit();
    profReverb2 = tempReverbBa.data();
    strcat(profReverb2, spaceChar);
    strcpy(profReverb, profReverb2);

    //Modulation
    tempProfMod= profileMe->profileCurMod->text();
    tempModBa = tempProfMod.toLocal8Bit();
    profMod2 = tempModBa.data();
    strcat(profMod2, spaceChar);
    strcpy(profMod, profMod2);

    //Volume
    tempProfVolume= profileMe->profileCurVol->text();
    tempVolumeBa = tempProfVolume.toLocal8Bit();
    profVolume2 = tempVolumeBa.data();
    strcat(profVolume2, spaceChar);
    strcpy(profVolume, profVolume2);

    //Scale
    tempProfScale= profileMe->profileCurScale->text();
    tempScaleBa = tempProfScale.toLocal8Bit();
    profScale2 = tempScaleBa.data();
    strcat(profScale2, spaceChar);
    strcpy(profScale, profScale2);

    //Tonic
    tempProfTonic= profileMe->profileCurTonic->text();
    tempTonicBa = tempProfTonic.toLocal8Bit();
    profTonic2 = tempTonicBa.data();
    strcat(profTonic2, spaceChar);
    strcpy(profTonic, profTonic2);

    //Transpose
    tempProfTrans= profileMe->profileCurTrans->text();
    tempTransBa = tempProfTrans.toLocal8Bit();
    profTrans2 = tempTransBa.data();
    strcat(profTrans2, spaceChar);
    strcpy(profTrans, profTrans2);

    //Frequency Table
    tempProfFreqTable= profileMe->profileCurFreq->text();
    tempFreqTableBa = tempProfFreqTable.toLocal8Bit();
    profFreqTable2 = tempFreqTableBa.data();
    strcat(profFreqTable2, spaceChar);
    strcpy(profFreqTable, profFreqTable2);

	//Percussion
	tempProfPercussion= profileMe->profileCurPercussion->text();
    tempPercussionBa = tempProfPercussion.toLocal8Bit();
    profPercussion2 = tempPercussionBa.data();
    strcat(profPercussion2, spaceChar);
    strcpy(profPercussion, profPercussion2);

	//chord mode
	tempProfChord= profileMe->profileCurChord->text();
    tempChordBa = tempProfChord.toLocal8Bit();
    profChord2 = tempChordBa.data();
    strcat(profChord2, spaceChar);
    strcpy(profChord, profChord2);

	//etar instrumen
	tempProfEtarSynth= profileMe->profileCurEtarSynth->text();
    tempEtarSynthBa = tempProfEtarSynth.toLocal8Bit();
    profEtarSynth2 = tempEtarSynthBa.data();
    strcat(profEtarSynth2, spaceChar);
    strcpy(profEtarSynth, profEtarSynth2);

}

/***************************************************************\
* Name: writeCurrentProfileValues(QString)						*
* Parameters: QString savingPath - the file path to save to     *
* Description: This function is called to write the actual		*
* profile file. It accepts the file path to save to as a		*
* parameter. It opens the file, then writes each of the			*
* variables with the most current settings to the file.			*
\***************************************************************/
void writeCurrentProfileValues(QString savingPath){
    FILE *saveProfile;

	profileMe = getWindowPointer();

    QByteArray profileBa = savingPath.toLocal8Bit();
    char *saveProfPath = profileBa.data();

    saveProfile = fopen(saveProfPath, "w");

    fwrite(profName, 1, strlen(profName), saveProfile);
    fwrite(profSoundFont, 1, strlen(profSoundFont), saveProfile);
    fwrite(profAppSynth, 1, strlen(profAppSynth), saveProfile);
    fwrite(profSus, 1, strlen(profSus), saveProfile);
    fwrite(profTune, 1, strlen(profTune), saveProfile);
    fwrite(profQTone, 1, strlen(profQTone), saveProfile);
    fwrite(profVibrato, 1, strlen(profVibrato), saveProfile);
    fwrite(profTap, 1, strlen(profTap), saveProfile);
    fwrite(profLeftHand, 1, strlen(profLeftHand), saveProfile);
    fwrite(profChorus, 1, strlen(profChorus), saveProfile);
    fwrite(profReverb, 1, strlen(profReverb), saveProfile);
    fwrite(profMod, 1, strlen(profMod), saveProfile);
    fwrite(profVolume, 1, strlen(profVolume), saveProfile);
    fwrite(profScale, 1, strlen(profScale), saveProfile);
    fwrite(profTonic, 1, strlen(profTonic), saveProfile);
    fwrite(profTrans, 1, strlen(profTrans), saveProfile);
    fwrite(profFreqTable, 1, strlen(profFreqTable), saveProfile);
	fwrite(profPercussion, 1 , strlen(profPercussion), saveProfile);
	fwrite(profChord, 1 , strlen(profChord), saveProfile);
	fwrite(profEtarSynth, 1 , strlen(profEtarSynth), saveProfile);

    fclose(saveProfile);

	profileMe->consoleWriteStatus("Profile " + profileName + " successfully saved");
}

#ifndef mini6410
/***************************************************************\
* Name: void changeConcertDevice								*
* Parameters: int tmpIndex - index of selected device		    *
* Description: When a new device is selected from the Concert	*
* Mode drop down on the profile page, the GUI is changed to		*
* reflect the current profile for that device.					*
\***************************************************************/
void MainWindowImpl::changeConcertDevice(int tmpIndex){

	MainWindowImpl::instDevSelect->setCurrentIndex(tmpIndex);
	MainWindowImpl::tuneDevSelect->setCurrentIndex(tmpIndex);
	MainWindowImpl::setDevSelect->setCurrentIndex(tmpIndex);
	MainWindowImpl::effDevSelect->setCurrentIndex(tmpIndex);
	MainWindowImpl::tranDevSelect->setCurrentIndex(tmpIndex);
	MainWindowImpl::volDevSelect->setCurrentIndex(tmpIndex);
	MainWindowImpl::freqDevSelect->setCurrentIndex(tmpIndex);
	MainWindowImpl::scalDevSelect->setCurrentIndex(tmpIndex);

	updateAppInstProfile();
	updateSustainProfile();
	updatePercussionProfile();
	updateSettingProfile();
	updateEffectsProfile();
	updateVolumeProfile();
	updateScaleProfile();
	updateFreqProfile();
	updateTransProfile();
	updateEtarInstProfile();
	
}
#endif
void delay()

{
	cout << "next profile loaded\n";
	Sleep(100);
}
