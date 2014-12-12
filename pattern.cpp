#include "StdAfx.h"
#include "pattern.h"
#include "playback.h"
#include "sustain.h"
#include "percussion.h"
#include <fstream>
#include "pattern.h"

#ifdef windows
#include "MidiFileIn.h"
using namespace stk;
#endif

MainWindowImpl *patMe;
vector<unsigned char> midiEvent;

char patternArray[500];

/*************************************************\
 * Pattern Variables                            *
\*************************************************/
fluid_player_t* myPattern;
fluid_synth_t* patternSynth;
fluid_audio_driver_t* patternDriver;
bool patternOn = false;
bool patternSynthFlag = false;
bool isPatternPaused = false;
bool setFavourite = false;
int midiPatternBPM;

QString patternFilePath = NULL;
QByteArray pBa;

#ifdef mini
        char * patMidiFile = NULL;
#else
	char * patMidiFile = NULL;
#endif

const int on = 0;
const int off = 1;

bool isPatternMuted = false;
int currentPatternVolume = 5;




#ifdef patterns
/****************************************************************************************\
* MIDI Pattern Synth Functions														     *
\****************************************************************************************/
void MainWindowImpl::startPatternSynth(){
    //set up dedicated synth, driver and midi player for playback
    patternSynth = new_fluid_synth(settings);
    patternDriver = new_fluid_audio_driver(settings, patternSynth);

    //load whatever soundfont you need
#ifdef windows
    fluid_synth_sfload(patternSynth, ".//soundfonts//TimGM6mb.sf2", 1);
#elif defined ubuntu_dev
    fluid_synth_sfload(patternSynth, "./soundfonts/TimGM6mb.sf2", 1);
#elif defined ubuntu
    #ifdef freeVersion
        fluid_synth_sfload(patternSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
    #else
        fluid_synth_sfload(patternSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
    #endif
#elif defined macosx
    #ifdef freeVersion
        fluid_synth_sfload(patternSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
    #else
        fluid_synth_sfload(patternSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
        //fluid_synth_sfload(playerSynth, "../Resources/soundfonts/TimGM6mb.sf2", 1);
    #endif
#else
    fluid_synth_sfload(patternSynth, "/home/balute/soundfonts/TimGM6mb.sf2", 1);
#endif
	#ifdef debugMsg
		consoleWriteStatus("Pattern synthesizer successfully set up");
	#endif
    patternSynthFlag = true;
}

void MainWindowImpl::endPatternSynth(){
    if (patternSynthFlag == true) {
		
        if (patternOn == true){
            delete_fluid_player(myPattern);
        }
        delete_fluid_audio_driver(patternDriver);
        delete_fluid_synth(patternSynth);
		#ifdef debugMsg
			consoleWriteStatus("Pattern synthesizer successfully ended");
		#endif
    }
}

/****************************************************************************************\
* MIDI Pattern Control Functions													     *
\****************************************************************************************/
void MainWindowImpl::patternPlayPressed() {
    int tempo, isMidi;
	
	QString tmpNum;

    if (patternSynthFlag == true) {
        if (patternOn == false){
            if (patternFilePath != NULL) { //only if a file has been selected
                myPattern = new_fluid_player(patternSynth);
				fluid_player_set_loop(myPattern, -1);

                //get BPM & Tempo
                midiPatternBPM = MainWindowImpl::rPlayerBPMSel->value();
                tempo = 60000000 / midiPatternBPM;

				tmpNum.setNum(midiPatternBPM);
				consoleWriteStatus("BPM = " + tmpNum);
				tmpNum.setNum(tempo);
				consoleWriteStatus("Tempo(MPQN) = " + tmpNum);

                //check if valid midi file
                isMidi = fluid_is_midifile(patMidiFile);
                if (isMidi){
                    //add .mid file, play then set BPM
                    fluid_player_add(myPattern, patMidiFile);
                    fluid_player_play(myPattern);
					
					
                    patternOn = true;
                    rPlayerCurStatus->setText("ON");
                    consoleWriteStatus("Pattern is now playing");

#ifdef windows
                    Sleep(100);
#else
                    usleep(1000);
#endif

					if (fluid_player_set_bpm(myPattern, midiPatternBPM) == 0){
						cout << "BPM Set Success" << endl;
					} else {
						cout << "BPM Set Fail" << endl;
					}

                } else {
                    //delete_fluid_player(myPlayer);
					consoleWriteWarning("Not a suitable MIDI file.");
                }
            } else {
                consoleWriteWarning("No MIDI file selected");
            }
        } else {
            consoleWriteWarning("Already Playing");
        }
    } else {
        consoleWriteWarning("Pattern synth not active");
    }
}

void MainWindowImpl::patternStopPressed() {
	
    if (patternOn == true) {
        delete_fluid_player(myPattern);
        patternOn = false;
        rPlayerCurStatus->setText("OFF");

        consoleWriteStatus("Pattern Player stopped");
    } else {
        consoleWriteWarning("Nothing to stop");
    }
}

/****************************************************************************************\
* MIDI Playback Settings Functions													     *
\****************************************************************************************/
void MainWindowImpl::patternSoundfontSelect(){
#ifdef freeVersion
    QMessageBox::information(0, "Requires Paid Version", "This feature is not included in the free version of the vTar");
#else
    QByteArray patternFileNameArray, patternSfByteArray;
    char *patternSfFileName, *patternSoundFontFile;
    QString patternSfFilePath, tmpStr1;
	

    if (patternSynthFlag == true) {
	#ifdef ubuntu_dev
        playerSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "./soundfonts", tr("Soundfont File(*.sf2)"));
	#elif defined ubuntu
        playerSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "/usr/share/vTar/Data/soundfonts", tr("Soundfont File(*.sf2)"));
	#elif defined macosx
		#ifdef freeVersion
            patternSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "vTar Lite.app/Contents/Resources/soundfonts", tr("Soundfont File(*.sf2)"));
		#else
            patternSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "eTarApp.app/Contents/Resources/soundfonts", tr("Soundfont File(*.sf2)"));
		#endif
	#elif defined mini6410
        patternSfFilePath = QFileDialog::getOpenFileName(this, tr("Select SoundFont"), "/home/balute/soundfonts", tr("Soundfont File(*.sf2)"));
	#else
		patternSfFilePath = QFileDialog::getOpenFileName(this, tr("Select SoundFont"), "./soundfonts", tr("Soundfont File(*.sf2)"));
	#endif

        if (patternSfFilePath != NULL){
            QFileInfo patternSfFileInfo(patternSfFilePath);
            QString patternSfFile = patternSfFileInfo.fileName();

            patternFileNameArray = patternSfFile.toLocal8Bit();
            patternSfFileName = patternFileNameArray.data();

            patternSfByteArray = patternSfFilePath.toLocal8Bit();
            patternSoundFontFile = patternSfByteArray.data();

            fluid_synth_sfload(patternSynth, patternSoundFontFile, 1);
            char* fsError = fluid_synth_error(patternSynth);

			tmpStr1 = patternSfFileName;
			consoleWriteStatus("Loading " + tmpStr1 + "..");

            playerCurSf->setText(patternSfFile);
        } else {
            consoleWriteWarning("No SoundFont Selected");
        }
    } else {
        consoleWriteWarning("MIDI Pattern Player not active");
    }
#endif
}

void MainWindowImpl::patternSelectPressed() {
	QString tmpStr1;
	int curBPM;
    if (patternOn == false) {
        //file browser to select midi file
		#ifdef ubuntu_dev
			midiFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "./midi", tr("Midi files (*.mid)"));
		#elif defined ubuntu
			#ifdef freeVersion
				midiFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "/usr/share/vTar Lite/Data/midi", tr("Midi files (*.mid)"));
			#else
				midiFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "/usr/share/vTar/Data/midi", tr("Midi files (*.mid)"));
			#endif
		#elif defined macosx
			char macSavePath[1000];
			char* envHome = getenv("HOME");
			strcpy(macSavePath, envHome);
			strcat(macSavePath, "/Documents/vTar MIDI");

            patternFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), macSavePath, tr("Midi files (*.mid)"));
		#elif defined mini6410
            patternFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "/home/balute/midi", tr("Midi files (*.mid)"));
		#else
			patternFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "./midi", tr("Midi files (*.mid)"));
		#endif

        if (patternFilePath == NULL){
			consoleWriteWarning("No File Selected");
            rPlayerFileLbl->setText("No MIDI File Selected");
        } else {
            //display file name
            QFileInfo patSfFileInfo(patternFilePath);
            QString patSfFile = patSfFileInfo.fileName();
            rPlayerFileLbl->setText(patSfFile);

            //convert file path to char*
            pBa = patternFilePath.toLocal8Bit();
            patMidiFile = pBa.data();
			curBPM = getFileTempo(patMidiFile);
			rPlayerBPMSel->setValue(curBPM);
        }
    } else {
        patMidiFile = pBa.data();
        tmpStr1 = patMidiFile;
		consoleWriteWarning("File " + tmpStr1 + " already playing");
    }
}

/****************************************************************************************\
* MIDI Pattern Tempo Functions													     *
\****************************************************************************************/
int getFileTempo(std::string parseFilePath){
    int timeDiv, BPM;
    double seconds, SPQN;

#ifdef windows
    MidiFileIn midiParser(parseFilePath);

    //gets default BPM
    seconds = midiParser.getTickSeconds(0);     // get seconds per tick
    timeDiv = midiParser.getDivision();		// get ticks per quarter tone
    SPQN = seconds * timeDiv;                   // seconds per quarter tone = seconds per tick * ticks per quarter tone
    BPM = 60 / SPQN;                            // beats per minute = seconds per minute / seconds per quarter tone
#else
	BPM = 120;
#endif

	return BPM;
}

void MainWindowImpl::patternSetBPM(int pBPM){
	if (patternOn == true){
		if (fluid_player_set_bpm(myPattern, pBPM) == 0){
			consoleWriteStatus("BPM Set Success");
		} else {
			consoleWriteStatus("BPM Set Fail");
		}
	}
}

/****************************************************************************************\
* MIDI Pattern Favourite Functions													     *
\****************************************************************************************/
void MainWindowImpl::patternSetFavourite(){
	setFavourite = !setFavourite;
	if (setFavourite == true){
		consoleWriteStatus("Set Favourite Mode");
	} else {
		consoleWriteStatus("Select Favourite Mode");
	}
}

void MainWindowImpl::patternFavOnePressed(){
	QString favOnePath;
	fstream favFilePath;
	int curBPM;

	if (setFavourite == true){ //means set favourite button already pressed
		//file browser to select midi file
		#ifdef ubuntu_dev
			favOnePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "./midi", tr("Midi files (*.mid)"));
		#elif defined ubuntu
			#ifdef freeVersion
				favOnePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "/usr/share/vTar Lite/Data/midi", tr("Midi files (*.mid)"));
			#else
				favOnePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "/usr/share/vTar/Data/midi", tr("Midi files (*.mid)"));
			#endif
		#elif defined macosx
			char macSavePath[1000];
			char* envHome = getenv("HOME");
			strcpy(macSavePath, envHome);
			strcat(macSavePath, "/Documents/vTar MIDI");

			favOnePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), macSavePath, tr("Midi files (*.mid)"));
		#elif defined mini6410
            favOnePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "/home/balute/midi", tr("Midi files (*.mid)"));
		#else 		
			favOnePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "./midi", tr("Midi files (*.mid)"));
		#endif

        if (favOnePath == NULL){
			consoleWriteWarning("No File Selected");
            rPlayerFileLbl->setText("No MIDI File Selected");
        } else {
            //convert file path to char*
            pBa = favOnePath.toLocal8Bit();
            const char *favOneMidiFile = pBa.data();

			if (!favFilePath.is_open()){
				#ifdef windows
					favFilePath.open("./favourite1.vtar", fstream::out);
                #elif defined macosx
                    favFilePath.open("eTarApp.app/Contents/Resources/favourite1.vtar", fstream::out);
				#else
					favFilePath.open("/home/balute/favourite1.vtar", fstream::out);
				#endif
			}

			if (favFilePath.is_open()){
				favFilePath.write(favOneMidiFile, strlen(favOneMidiFile));

				favFilePath.close();
				consoleWriteStatus("Favourite 1 Written");
			}
        }

		setFavourite = false;
		consoleWriteStatus("Select Favourite Mode");
	} else { //set favourite button is not already pressed, so should open the favourite file and play it.
		cout << "Load Favourite Pattern # 1" << endl;

			if (!favFilePath.is_open()){
					#ifdef windows
						favFilePath.open("./favourite1.vtar", fstream::in);
					#elif defined macosx
						favFilePath.open("eTarApp.app/Contents/Resources/favourite1.vtar", fstream::in);
					#else
						favFilePath.open("/home/balute/favourite1.vtar", fstream::in);
					#endif
			}
			
			if (favFilePath.is_open()){ 

				consoleWriteStatus("Reading Favourite 1");
				favFilePath.getline(patternArray, 500);
				favFilePath.close();

				patternFilePath = patternArray;
				patMidiFile = patternArray;
				curBPM = getFileTempo(patMidiFile);
				rPlayerBPMSel->setValue(curBPM);

				cout << patMidiFile << endl;
				patternPlayPressed();
			}
		
	}
}

void MainWindowImpl::patternFavTwoPressed(){
	QString favTwoPath;
	fstream favFilePath;
	int curBPM;

	if (setFavourite == true){
		//file browser to select midi file
		#ifdef ubuntu_dev
			favOnePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "./midi", tr("Midi files (*.mid)"));
		#elif defined ubuntu
			#ifdef freeVersion
				favOnePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "/usr/share/vTar Lite/Data/midi", tr("Midi files (*.mid)"));
			#else
				favOnePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "/usr/share/vTar/Data/midi", tr("Midi files (*.mid)"));
			#endif
		#elif defined macosx
			char macSavePath[1000];
			char* envHome = getenv("HOME");
			strcpy(macSavePath, envHome);
			strcat(macSavePath, "/Documents/vTar MIDI");

            favTwoPath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), macSavePath, tr("Midi files (*.mid)"));
		#elif defined mini6410
            favTwoPath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "/home/balute/midi", tr("Midi files (*.mid)"));
		#else 		
			favTwoPath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "./midi", tr("Midi files (*.mid)"));
		#endif

        if (favTwoPath == NULL){
			consoleWriteWarning("No File Selected");
            rPlayerFileLbl->setText("No MIDI File Selected");
        } else {
            //convert file path to char*
            pBa = favTwoPath.toLocal8Bit();
            const char *favTwoMidiFile = pBa.data();

			if (!favFilePath.is_open()){
				#ifdef windows
					favFilePath.open("./favourite2.vtar", fstream::out);
				#elif defined macosx
                    favFilePath.open("eTarApp.app/Contents/Resources/favourite2.vtar", fstream::out);
				#else
					favFilePath.open("/home/balute/favourite2.vtar", fstream::out);
				#endif
			}

			if (favFilePath.is_open()){
				favFilePath.write(favTwoMidiFile, strlen(favTwoMidiFile));
				favFilePath.close();
			}
        }

		setFavourite = false;
		consoleWriteStatus("Select Favourite Mode");
	} else {
		cout << "Load Favourite Pattern # 2" << endl;
		if (!favFilePath.is_open()){
				#ifdef windows
					favFilePath.open("./favourite2.vtar", fstream::in);
				#elif defined macosx
                    favFilePath.open("eTarApp.app/Contents/Resources/favourite2.vtar", fstream::in);
				#else
					favFilePath.open("/home/balute/favourite2.vtar", fstream::in);
				#endif
		}

		if (favFilePath.is_open()){
			favFilePath.getline(patternArray, 500);
			favFilePath.close();

			patternFilePath = patternArray;
			patMidiFile = patternArray;
			curBPM = getFileTempo(patMidiFile);
			rPlayerBPMSel->setValue(curBPM);

			patternPlayPressed();
		}
	}
}

void MainWindowImpl::patternFavThreePressed(){
	QString favThreePath;
	fstream favFilePath;
	int curBPM;

	if (setFavourite == true){
		//file browser to select midi file
		#ifdef ubuntu_dev
			favOnePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "./midi", tr("Midi files (*.mid)"));
		#elif defined ubuntu
			#ifdef freeVersion
				favOnePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "/usr/share/vTar Lite/Data/midi", tr("Midi files (*.mid)"));
			#else
				favOnePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "/usr/share/vTar/Data/midi", tr("Midi files (*.mid)"));
			#endif
		#elif defined macosx
			char macSavePath[1000];
			char* envHome = getenv("HOME");
			strcpy(macSavePath, envHome);
			strcat(macSavePath, "/Documents/vTar MIDI");

            favThreePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), macSavePath, tr("Midi files (*.mid)"));
		#elif defined mini6410
            favThreePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "/home/balute/midi", tr("Midi files (*.mid)"));
		#else 		
			favThreePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "./midi", tr("Midi files (*.mid)"));
		#endif

        if (favThreePath == NULL){
			consoleWriteWarning("No File Selected");
            rPlayerFileLbl->setText("No MIDI File Selected");
        } else {
            //convert file path to char*
            pBa = favThreePath.toLocal8Bit();
            const char *favThreeMidiFile = pBa.data();

			if (!favFilePath.is_open()){
				#ifdef windows
					favFilePath.open("./favourite3.vtar", fstream::out);
				#elif defined macosx
                    favFilePath.open("eTarApp.app/Contents/Resources/favourite3.vtar", fstream::out);
				#else
					favFilePath.open("/home/balute/favourite3.vtar", fstream::out);
				#endif
			}

			if (favFilePath.is_open()){
				favFilePath.write(favThreeMidiFile, strlen(favThreeMidiFile));
				favFilePath.close();
			}
        }

		setFavourite = false;
		consoleWriteStatus("Select Favourite Mode");
	} else {
		cout << "Load Favourite Pattern #3" << endl;
		if (!favFilePath.is_open()){
				#ifdef windows
					favFilePath.open("./favourite3.vtar", fstream::in);
				#elif defined macosx
                    favFilePath.open("eTarApp.app/Contents/Resources/favourite1.vtar", fstream::in);
				#else
					favFilePath.open("/home/balute/favourite3.vtar", fstream::in);
				#endif
		}

		if (favFilePath.is_open()){
			favFilePath.getline(patternArray, 500);
			favFilePath.close();

			patternFilePath = patternArray;
			patMidiFile = patternArray;
			curBPM = getFileTempo(patMidiFile);
			rPlayerBPMSel->setValue(curBPM);

			patternPlayPressed();
		}
	}
}
/****************************************************************************************\
* MIDI Pattern Volume Functions													     *
\****************************************************************************************/
void MainWindowImpl::volumePatternSliderChanged(int patternGain){
    changePatternVolume(patternGain);
}

void changePatternVolume(int patGain){
    currentPatternVolume = patGain;
    patGain = patGain * 12.7;
	
    for (int x = 0; x < 16; x++){
        fluid_synth_cc(patternSynth, x, 0x07, patGain);
    }
}

void MainWindowImpl::patternMutePressed(){
    int currentPatternGain;
    isPatternMuted = !isPatternMuted;
    if (isPatternMuted == true){
        for (int x = 0; x < 16; x++) {
            fluid_synth_cc(patternSynth, x, 0x07, 0);
        }
        rPlayerVolCur->setText("MUTED");
        rPlayerVolMute->setText("UNMUTE");
        rPlayerVolSlider->setEnabled(false);
    } else {
        currentPatternGain = currentPatternVolume * 12.7;
        for (int x = 0; x < 16; x++) {
            fluid_synth_cc(patternSynth, x, 0x07, currentPatternGain);
        }
        rPlayerVolCur->setNum(currentPatternVolume);
        rPlayerVolMute->setText("MUTE");
        rPlayerVolSlider->setEnabled(true);
    }
}
#else
    void MainWindowImpl::startPatternSynth(){}
    void MainWindowImpl::endPatternSynth(){}
    void MainWindowImpl::patternPlayPressed() {}
    void MainWindowImpl::patternStopPressed() {}
    void MainWindowImpl::patternSoundfontSelect(){}
    void MainWindowImpl::patternSelectPressed() {}
    int getFileTempo(std::string parseFilePath){}
    void MainWindowImpl::patternSetBPM(int pBPM){}
    void MainWindowImpl::patternSetFavourite(){}
    void MainWindowImpl::patternFavOnePressed(){}
    void MainWindowImpl::patternFavTwoPressed(){}
    void MainWindowImpl::patternFavThreePressed(){}
    void MainWindowImpl::volumePatternSliderChanged(int patternGain){}
    void changePatternVolume(int patGain){}
    void MainWindowImpl::patternMutePressed(){}
#endif
