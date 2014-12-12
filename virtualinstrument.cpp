#include "StdAfx.h"
#include "virtual.h"
#include "recording.h"

/****************************************************************************************\
* Virtual Instrument Variables			  												 *
\****************************************************************************************/
bool virInstSus = false;
fluid_synth_t *instVirSynth;
#ifdef virtualEtar
fluid_synth_t *instPlaybackSynth;
#endif
Virtual* virInstMe;

int curProgram = 0;

bool isDrums = false;
bool isGMMidi = true;

/****************************************************************************************\
* Virtual Instrument Functions			  												 *
\****************************************************************************************/
/***************************************************************\
* Name: void virSetarPressed()									*
* Parameters: N/A												*
* Description: When the user presses the Setar button on the 	*
* Virtual eTar GUI, this function is called. It sets the sustain*
* appropriately and passes the correct parameter to the			*
* changeVirtualInstrument(int) function to change to setar. It	*
* then highlights the setar button and unhighlights the other	*
* instrument buttons.											*
\***************************************************************/
void Virtual::virSetarPressed(){
    //this is actually drums now
    changeVirtualSoundfont(0);

    virInstSus = false;
    setVirtualSustain(virInstSus);

    virBankProgram->setStyleSheet("background: white;");
    virSetarBtn->setStyleSheet("background: rgb(210, 255, 255);");
    virPianoInstBtn->setStyleSheet("");
    virViolinBtn->setStyleSheet("");
    virGuitarBtn->setStyleSheet("");
    virSfBtn->setStyleSheet("");
}

/***************************************************************\
* Name: void virTaarPressed()									*
* Parameters: N/A												*
* Description: When the user presses the Taar button on the 	*
* Virtual eTar GUI, this function is called. It sets the sustain*
* appropriately and passes the correct parameter to the			*
* changeVirtualInstrument(int) function to change to taar. It	*
* then highlights the taar button and unhighlights the other	*
* instrument buttons.											*
\***************************************************************/
void Virtual::virPianoInstPressed(){
    virInstSus = false;
    virBankProgram->setCurrentIndex(0);
    setVirtualSustain(virInstSus);
    changeVirtualSoundfont(1);

    virBankProgram->setStyleSheet("background: white;");
    Virtual::virSetarBtn->setStyleSheet("");
    Virtual::virPianoInstBtn->setStyleSheet("background: rgb(210, 255, 255);");
    Virtual::virViolinBtn->setStyleSheet("");
    Virtual::virGuitarBtn->setStyleSheet("");
    Virtual::virSfBtn->setStyleSheet("");
}

/***************************************************************\
* Name: void virKamanPressed()									*
* Parameters: N/A												*
* Description: When the user presses the Kamaancheh button on	*
* the Virtual eTar GUI, this function is called. It sets the	*
* sustain appropriately and passes the correct parameter to the	*
* changeVirtualInstrument(int) function to change to kamaancheh.*
* It then highlights the kamaancheh button and unhighlights the *
* other instrument buttons.										*
\***************************************************************/
void Virtual::virViolinPressed(){
    virInstSus = false;
    virBankProgram->setCurrentIndex(40);
    setVirtualSustain(virInstSus);
    changeVirtualSoundfont(2);

    virBankProgram->setStyleSheet("background: white;");
    Virtual::virSetarBtn->setStyleSheet("");
    Virtual::virPianoInstBtn->setStyleSheet("");
    Virtual::virViolinBtn->setStyleSheet("background: rgb(210, 255, 255);");
    Virtual::virGuitarBtn->setStyleSheet("");
    Virtual::virSfBtn->setStyleSheet("");
}

/***************************************************************\
* Name: void virGuitarPressed()									*
* Parameters: N/A												*
* Description: When the user presses the Guitar button on		*
* the Virtual eTar GUI, this function is called. It sets the	*
* sustain appropriately and passes the correct parameter to the	*
* changeVirtualInstrument(int) function to change to guitar.	*
* It then highlights the guitar button and unhighlights the		*
* other instrument buttons.										*
\***************************************************************/
void Virtual::virGuitarPressed(){
    virInstSus = false;
    virBankProgram->setCurrentIndex(24);
    setVirtualSustain(virInstSus);
    changeVirtualSoundfont(3);

    virBankProgram->setStyleSheet("background: white;");
    Virtual::virSetarBtn->setStyleSheet("");
    Virtual::virPianoInstBtn->setStyleSheet("");
    Virtual::virViolinBtn->setStyleSheet("");
    Virtual::virGuitarBtn->setStyleSheet("background: rgb(210, 255, 255);");
    Virtual::virSfBtn->setStyleSheet("");
}

/***************************************************************\
* Name: void virSfPressed()										*
* Parameters: N/A												*
* Description: When the user presses the Other.. button on		*
* the Virtual eTar GUI, this function is called. It passes the	*
* correct parameter to changeVirtualSoundfont(int) to load a	*
* custom SoundFont. Staccato and Tremolo both become enabled.	*
* It then highlights the Other.. button and unhighlights the	*
* other instrument buttons.										*
\***************************************************************/
void Virtual::virSfPressed(){
#ifdef freeVersion
    QMessageBox::information(0, "Requires Paid Version", "This feature is not included in the free version of the vTar");
#else
    changeVirtualSoundfont(4);
    virInstSus = false;
    setVirtualSustain(virInstSus);
#endif
}

/***************************************************************\
* Name: void changeVirtualSoundfont(int)						*
* Parameters: int virSoundIndex - what instrument to change to	*
* Description: This function accepts an index parameter that	*
* indicates what should be done.								*
\***************************************************************/
void changeVirtualSoundfont(int virSoundIndex){
#ifdef virtualEtar
    instPlaybackSynth = getPlaybackSynth();
#endif
    instVirSynth = getVirtualSynth();
    virInstMe = getVirtualPointer();

    if (virSoundIndex == 0) {
        isDrums = true;
        isGMMidi = true;
//if windows
#ifdef windows
	
    virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, ".//soundfonts//TimGM6mb.sf2", 1);
	//if vTar set playback inst here
	#ifdef virtualEtar
		virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, ".//soundfonts//TimGM6mb.sf2", 1);
	#endif
//if Mac OS X
#elif defined macosx
	//if vTar Lite
    #ifdef freeVersion
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
        //if vTar set playback inst here
		#ifdef virtualEtar
			virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#else
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
        #ifdef virtualEtar
			virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#endif
//if developing on ubuntu
#elif defined ubuntu_dev
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "./soundfonts/TimGM6mb.sf2", 1);
        #ifdef virtualEtar
			virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "./soundfonts/TimGM6mb.sf2", 1);
		#endif
//for ubuntu release
#elif defined ubuntu
    #ifdef freeVersion
            virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
            #ifdef virtualEtar
				virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
			#endif
	#else
            virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
            #ifdef virtualEtar
				virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
			#endif
	#endif
#endif
    } else if (virSoundIndex == 1) {
        isDrums = false;
        isGMMidi = true;
        curProgram = 1;
//if windows
#ifdef windows
    virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, ".//soundfonts//TimGM6mb.sf2", 1);
	//if vTar set playback inst here
	#ifdef virtualEtar
		virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, ".//soundfonts//TimGM6mb.sf2", 1);
	#endif
//if Mac OS X
#elif defined macosx
	//if vTar Lite
    #ifdef freeVersion
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
        //if vTar set playback inst here
		#ifdef virtualEtar
			virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#else
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
        #ifdef virtualEtar
			virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#endif
//if developing on ubuntu
#elif defined ubuntu_dev
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "./soundfonts/TimGM6mb.sf2", 1);
        #ifdef virtualEtar
			virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "./soundfonts/TimGM6mb.sf2", 1);
		#endif
//for ubuntu release
#elif defined ubuntu
    #ifdef freeVersion
            virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
            #ifdef virtualEtar
				virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
			#endif
	#else
            virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
            #ifdef virtualEtar
				virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
			#endif
	#endif
#endif
        fluid_synth_program_select(instVirSynth, 0, virInstMe->virSfontId, 0, 0);
        fluid_synth_program_select(instVirSynth, 1, virInstMe->virSfontId, 0, 0);
        fluid_synth_program_select(instVirSynth, 2, virInstMe->virSfontId, 0, 0);
        fluid_synth_program_select(instVirSynth, 3, virInstMe->virSfontId, 0, 0);

#ifdef freeVersion
        fluid_synth_program_select(instPlaybackSynth, 0, virInstMe->virPlaySfontId, 0, 0);
        fluid_synth_program_select(instPlaybackSynth, 1, virInstMe->virPlaySfontId, 0, 0);
#endif

        if (recordingOn() == true){
            writeProgramChange(1, 0);
        }
    } else if (virSoundIndex == 2) {
        isDrums = false;
        isGMMidi = true;
        curProgram = 40;
#ifdef windows
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, ".//soundfonts//TimGM6mb.sf2", 1);
		#ifdef virtualEtar
        virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, ".//soundfonts//TimGM6mb.sf2", 1);
		#endif
#elif defined macosx
    #ifdef freeVersion
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
        #ifdef virtualEtar
		virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#else
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
        #ifdef virtualEtar
		virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#endif
#elif defined ubuntu_dev
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "./soundfonts/TimGM6mb.sf2", 1);
        #ifdef virtualEtar
		virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "./soundfonts/TimGM6mb.sf2", 1);
		#endif
#elif defined ubuntu
    #ifdef freeVersion
            virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
            #ifdef virtualEtar
			virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
			#endif
	#else
            virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
            #ifdef virtualEtar
			virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
			#endif
	#endif
#endif
        fluid_synth_program_select(instVirSynth, 0, virInstMe->virSfontId, 0, 40);
        fluid_synth_program_select(instVirSynth, 1, virInstMe->virSfontId, 0, 40);
        fluid_synth_program_select(instVirSynth, 2, virInstMe->virSfontId, 0, 40);
        fluid_synth_program_select(instVirSynth, 3, virInstMe->virSfontId, 0, 40);

#ifdef freeVersion
        fluid_synth_program_select(instPlaybackSynth, 0, virInstMe->virPlaySfontId, 0, 40);
        fluid_synth_program_select(instPlaybackSynth, 1, virInstMe->virPlaySfontId, 0, 40);
#endif

        if (recordingOn() == true){
            writeProgramChange(40, 0);
        }
    } else if (virSoundIndex == 3) {
        isDrums = false;
        isGMMidi = true;
        curProgram = 24;
#ifdef windows
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, ".//soundfonts//TimGM6mb.sf2", 1);
		#ifdef virtualEtar
        virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, ".//soundfonts//TimGM6mb.sf2", 1);
		#endif
#elif defined macosx
    #ifdef freeVersion
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
        #ifdef virtualEtar
		virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#else
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
        #ifdef virtualEtar
		virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#endif
#elif defined ubuntu_dev
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "./soundfonts/TimGM6mb.sf2", 1);
        #ifdef virtualEtar
		virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "./soundfonts/TimGM6mb.sf2", 1);
		#endif
#elif defined ubuntu
    #ifdef freeVersion
            virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
            #ifdef virtualEtar
			virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
			#endif
	#else
            virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
            #ifdef virtualEtar
			virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
			#endif
	#endif
#endif
        fluid_synth_program_select(instVirSynth, 0, virInstMe->virSfontId, 0, 24);
        fluid_synth_program_select(instVirSynth, 1, virInstMe->virSfontId, 0, 24);
        fluid_synth_program_select(instVirSynth, 2, virInstMe->virSfontId, 0, 24);
        fluid_synth_program_select(instVirSynth, 3, virInstMe->virSfontId, 0, 24);

#ifdef freeVersion
        fluid_synth_program_select(instPlaybackSynth, 0, virInstMe->virPlaySfontId, 0, 24);
        fluid_synth_program_select(instPlaybackSynth, 1, virInstMe->virPlaySfontId, 0, 24);
#endif

        if (recordingOn() == true){
            writeProgramChange(24, 0);
        }
    } else if (virSoundIndex == 4) {
        isDrums = false;
        isGMMidi = false;
        virInstMe->loadCustomSound();
    }
}

/***************************************************************\
* Name: void loadCustomSound()									*
* Parameters: N/A												*
* Description: This opens a file dialog and allows the user		*
* to select any *.sf2 file to load. It uses the filepath to load*
* the selected file into the FluidSynth synthesizer instance.	*
\***************************************************************/
void Virtual::loadCustomSound(){
    QString virFilePath;
    QByteArray virSfByteArray;
    char * virSfFile;

    instVirSynth = getVirtualSynth();
#ifdef virtualEtar
    instPlaybackSynth = getPlaybackSynth();
#endif

#ifdef ubuntu_dev
    virFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "./soundfonts", tr("Soundfont File(*.sf2)"));
#elif defined ubuntu
    #ifdef freeVersion
        virFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "/usr/share/vTar Lite/Data/soundfonts", tr("Soundfont File(*.sf2)"));
    #else
        virFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "/usr/share/vTar/Data/soundfonts", tr("Soundfont File(*.sf2)"));
    #endif
#elif defined macosx
    #ifdef freeVersion
        virFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "vTar Lite.app/Contents/Resources/soundfonts", tr("Soundfont File(*.sf2)"));
    #else
        virFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "eTarApp.app/Contents/Resources/soundfonts", tr("Soundfont File(*.sf2)"));
    #endif
#else
    virFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), ".//soundfonts", tr("Soundfont File(*.sf2)"));
#endif

    if (virFilePath != NULL){
        virBankProgram->setStyleSheet("background: white;");
        virSetarBtn->setStyleSheet("");
        virPianoInstBtn->setStyleSheet("");
        virViolinBtn->setStyleSheet("");
        virGuitarBtn->setStyleSheet("");
        virSfBtn->setStyleSheet("background: rgb(210, 255, 255);");

        fluid_synth_program_select(instVirSynth, 0, virSfontId, 0, 0);
        fluid_synth_program_select(instVirSynth, 1, virSfontId, 0, 0);
        fluid_synth_program_select(instVirSynth, 2, virSfontId, 0, 0);
        fluid_synth_program_select(instVirSynth, 3, virSfontId, 0, 0);

#ifdef virtualEtar
        fluid_synth_program_select(instPlaybackSynth, 0, virPlaySfontId, 0, 0);
        fluid_synth_program_select(instPlaybackSynth, 1, virPlaySfontId, 0, 0);
#endif

        virSfByteArray = virFilePath.toLocal8Bit();
        virSfFile = virSfByteArray.data();
        virSfontId = fluid_synth_sfload(instVirSynth, virSfFile, 1);
#ifdef virtualEtar
        virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, virSfFile, 1);
#endif
    } else {
#ifdef withConsole
        cout << "No SoundFont Selected.\n";
#endif
    }
}

/****************************************************************************************\
* Virtual Sustain Functions			  												 *
\****************************************************************************************/
/***************************************************************\
* Name: bool getVirSustain()									*
* Parameters: N/A												*
* Description: Returns the current value of sustain.			*
\***************************************************************/
bool getVirSustain(){
    return virInstSus;
}

/***************************************************************\
* Name: void virSusPressed()									*
* Parameters: N/A												*
* Description: This function is called when the user presses the*
* sustain button on the GUI. It toggles the flag, then sets the	*
* staccato button enable value based on the flag. After it		*
* passes the flag value to the function that actually sends the *
* sustain control change message.								*
\***************************************************************/
void Virtual::virSusPressed(){
    virInstSus = !virInstSus;
    setVirtualSustain(virInstSus);
}

/***************************************************************\
* Name: void setVirtualSustain(bool)							*
* Parameters: bool virSustain - value to set sustain to			*
* Description: This function is used to change the sustain		*
* setting for the FluidSynth synthesizer instance. It accepts a *
* bool variable and turns sustain on or off based on its value. *
* It sends the appropriate control change message to the virtual*
* synth instance and sets the sustain flag appropriately.		*	
\***************************************************************/
void setVirtualSustain(bool virSustain){
    instVirSynth = getVirtualSynth();
    virInstMe = getVirtualPointer();
    if (virSustain == true){
        virInstSus = true;
#ifdef withConsole
        cout << "Virtual eTar sustain ON\n";
#endif
        for (int x = 0; x < 16; x++){
            fluid_synth_cc(instVirSynth, x, 0x40, 127);
        }
        if (recordingOn() == true){
            writeSustainEvent(true, 0);
        }
        virInstMe->virSusLbl->setText("ON");
        virInstMe->virSusBtn->setText("Turn\nOff");
    } else {
        virInstSus = false;
#ifdef withConsole
        cout << "Virtual eTar sustain OFF\n";
#endif
        for (int x = 0; x < 16; x++){
            fluid_synth_cc(instVirSynth, x, 0x40, 0);
        }
        if (recordingOn() == true){
            writeSustainEvent(false, 0);
        }
        virInstMe->virSusLbl->setText("OFF");
        virInstMe->virSusBtn->setText("Turn\nOn");
    }
}

bool getVirtualSustain(){
    if (virInstSus == true){
        return true;
    } else {
        return false;
    }
}

void Virtual::virchangeAppSynthProgram(int progIndex){
    instVirSynth = getVirtualSynth();
#ifdef virtualEtar
    instPlaybackSynth = getPlaybackSynth();
#endif
    curProgram = progIndex;

    if (recordingOn() == true){
        writeProgramChange(progIndex, 0);
    }

#ifdef windows
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, ".//soundfonts//TimGM6mb.sf2", 1);
		#ifdef virtualEtar
        virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, ".//soundfonts//TimGM6mb.sf2", 1);
		#endif
#elif defined macosx
    #ifdef freeVersion
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
        #ifdef virtualEtar
		virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#else
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
        #ifdef virtualEtar
		virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#endif
#elif defined ubuntu_dev
        virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "./soundfonts/TimGM6mb.sf2", 1);
        #ifdef virtualEtar
		virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "./soundfonts/TimGM6mb.sf2", 1);
		#endif
#elif defined ubuntu
    #ifdef freeVersion
            virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
            #ifdef virtualEtar
			virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
			#endif
	#else
            virInstMe->virSfontId = fluid_synth_sfload(instVirSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
            #ifdef virtualEtar
			virInstMe->virPlaySfontId = fluid_synth_sfload(instPlaybackSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
			#endif
	#endif
#endif

    fluid_synth_program_select(instVirSynth, 0, virInstMe->virSfontId, 0, progIndex);
    fluid_synth_program_select(instVirSynth, 1, virInstMe->virSfontId, 0, progIndex);
    fluid_synth_program_select(instVirSynth, 2, virInstMe->virSfontId, 0, progIndex);
    fluid_synth_program_select(instVirSynth, 3, virInstMe->virSfontId, 0, progIndex);

#ifdef virtualEtar
    fluid_synth_program_select(instPlaybackSynth, 0, virInstMe->virPlaySfontId, 0, progIndex);
    fluid_synth_program_select(instPlaybackSynth, 1, virInstMe->virPlaySfontId, 0, progIndex);
#endif

    isDrums = false;
    isGMMidi = true;
    virInstSus = false;
    setVirtualSustain(virInstSus);

    virBankProgram->setStyleSheet("background: rgb(210, 255, 255);");
    virSetarBtn->setStyleSheet("");
    virPianoInstBtn->setStyleSheet("");
    virViolinBtn->setStyleSheet("");
    virGuitarBtn->setStyleSheet("");
    virSfBtn->setStyleSheet("");
}

bool getDrumStatus(){
    if (isDrums == true){
        return true;
    } else {
        return false;
    }
}

bool getGMStatus(){
    if (isGMMidi == true){
        return true;
    } else {
        return false;
    }
}

int getCurrentProgram(){
    return curProgram;
}

