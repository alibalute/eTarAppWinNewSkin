#include "StdAfx.h"
#include "playback.h"
#include "sustain.h"
#include "percussion.h"

#ifdef virtualEtar
#include "virtual.h"
#endif

#ifdef windows
#include "MidiFileIn.h"
using namespace stk;
#endif

/*************************************************\
 * Playback Variables                            *
\*************************************************/
fluid_player_t* myPlayer;
fluid_synth_t* playerSynth;
fluid_audio_driver_t* playerDriver;
bool midiPlayback = false;
bool playerSynthFlag = false;
bool isPlayerPaused = false;
int midiPlayBPM;

#ifdef virtualEtar
Virtual* playerVirtual;
#endif
//console* playerConsole;

MainWindowImpl* playerMe;

QString midiFilePath = NULL;
QByteArray ba;

#ifdef mini
char * pMidiFile = NULL;
#else
const char * pMidiFile = NULL;
#endif

const int on = 0;
const int off = 1;

bool isPlayerMuted = false;
int currentPlayerVolume = 5;

/****************************************************************************************\
* MIDI Playback Synth Functions														     *
\****************************************************************************************/
/***************************************************************\
* Name: startPlayerSynth()										*
* Parameters: N/A												*
* Description: This function will create a FluidSynth			*
* synthesizer instance to be used specifically with the			*
* MIDI Player. It uses a common set of FluidSynth settings,		*
* sets up an audio driver and then a synthesizer. It also		*
* loads a default SoundFont. This function is called in the		*
* constructor so the MIDI Player Synth is always on while the	*
* app is running.												*
\***************************************************************/
void MainWindowImpl::startPlayerSynth(){
    //set up dedicated synth, driver and midi player for playback
    playerSynth = new_fluid_synth(settings);
    playerDriver = new_fluid_audio_driver(settings, playerSynth);
#ifdef virtualEtar
    playerVirtual = getVirtualPointer();
#endif

    //load whatever soundfont you need
#ifdef windows
    fluid_synth_sfload(playerSynth, ".//soundfonts//TimGM6mb.sf2", 1);
#elif defined ubuntu_dev
    fluid_synth_sfload(playerSynth, "./soundfonts/TimGM6mb.sf2", 1);
#elif defined ubuntu
#ifdef freeVersion
    fluid_synth_sfload(playerSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
#else
    fluid_synth_sfload(playerSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
#endif
#elif defined macosx
#ifdef freeVersion
    fluid_synth_sfload(playerSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
#else
    fluid_synth_sfload(playerSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
    //fluid_synth_sfload(playerSynth, "../Resources/soundfonts/TimGM6mb.sf2", 1);
#endif
#else
    fluid_synth_sfload(playerSynth, "/home/balute/soundfonts/TimGM6mb.sf2", 1);
#endif

#ifdef debugMsg
    consoleWriteStatus("Playback synthesizer successfully set up");
#endif

    playerSynthFlag = true;
}

/***************************************************************\
* Name: endPlayerSynth()										*
* Parameters: N/A												*
* Description: This function is used to end the MIDI Player		*
* FluidSynth synthesizer instance. It checks if the synth is	*	
* active and then the player, and deletes whatever is			*
* necessary. This function is called in the destructor to free	*
* the memory used by FluidSynth for the MIDI Player.			*
\***************************************************************/
void MainWindowImpl::endPlayerSynth(){
    if (playerSynthFlag == true) {

        if (midiPlayback == true){
            delete_fluid_player(myPlayer);
        }
        delete_fluid_audio_driver(playerDriver);
        delete_fluid_synth(playerSynth);
#ifdef debugMsg
        consoleWriteStatus("Playback synthesizer successfully ended");
#endif
    }
}

/****************************************************************************************\
* MIDI Playback Control Functions													     *
\****************************************************************************************/
/***************************************************************\
* Name: midiPlayPressed()									    *
* Parameters: ---												*
* Description: When the user presses the button to play the		*
* selected MIDI file, this function is called. It will do		*
* nothing if there is no MIDI file selected. If there is a		*
* MIDI file selected, it will set up a FluidSynth player,		*
* load a SoundFont and the MIDI file, and begin playback.		*
\***************************************************************/
void MainWindowImpl::midiPlayPressed() {
    int tempo, isMidi;

    QString tmpNum;

#ifdef mini6410
    playerSynth = getActiveSynth();
    playerSynthFlag = true;
#endif

    if (playerSynthFlag == true) {
        if (midiPlayback == false){
            if (midiFilePath != NULL) { //only if a file has been selected
#ifdef virtualEtar
                playerVirtual = getVirtualPointer();
#endif
                myPlayer = new_fluid_player(playerSynth);

                //get BPM & Tempo
                midiPlayBPM = MainWindowImpl::midiBPM->value();
                tempo = 60000000 / midiPlayBPM;

#ifdef debugMsg
                tmpNum.setNum(midiPlayBPM);
                consoleWriteStatus("BPM = " + tmpNum);
                tmpNum.setNum(tempo);
                consoleWriteStatus("Tempo(MPQN) = " + tmpNum);
#endif

                //check if valid midi file
                isMidi = fluid_is_midifile(pMidiFile);
                if (isMidi){
                    //add .mid file, set BPM then play
                    fluid_player_add(myPlayer, pMidiFile);
                    fluid_player_play(myPlayer);

                    midiPlayback = true;

#ifdef virtualEtar
                    setPlayerFlag(true);
                    playerVirtual->virMidiPlayStop->setIcon(QIcon(":/icons/stop.png"));
#endif
                    playerCurStatus->setText("ON");

#ifdef debugMsg
                    consoleWriteStatus("MIDI Player now playing");
#endif

#ifdef windows
                    Sleep(100);

#else
                    usleep(1000);
#endif
                    fluid_player_set_bpm(myPlayer, midiPlayBPM);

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
        consoleWriteWarning("Player synth not active");
    }
}

/***************************************************************\
* Name: midiStopPressed()									    *
* Parameters: ---												*
* Description: When the user presses the button to stop the		*
* selected MIDI file, this function is called. It will do		*
* nothing if there is no MIDI file being played. If there is a	*
* MIDI file currently being played, it will delete the			*
* FluidSynth player.											*
\***************************************************************/
void MainWindowImpl::midiStopPressed() {

    if (midiPlayback == true) {
#ifdef virtualEtar
        playerVirtual = getVirtualPointer();
#endif
        delete_fluid_player(myPlayer);
        midiPlayback = false;

#ifdef virtualEtar
        setPlayerFlag(false);
        playerVirtual->virMidiPlayStop->setIcon(QIcon(":/icons/play.png"));
#endif
        playerCurStatus->setText("OFF");

#ifdef debugMsg
        consoleWriteStatus("MIDI Player stopped");
#endif
    } else {
        consoleWriteWarning("Nothing to stop");
    }
}

/****************************************************************************************\
* MIDI Playback Settings Functions													     *
\****************************************************************************************/
/***************************************************************\
* Name: playerSoundfontSelect()								    *
* Parameters: ---												*
* Description: When the user presses the button to select a		*
* SoundFont file to use with the MIDI Player, this function is	*
* called. If the player synth is active, it will open a file	*
* browser that looks for a *.sf2 file. If the user selects an	*
* appropriate file, it will load the SoundFont into the			*
* player synthesizer instance, and reflect the current soundfont*
* in the MIDI Player GUI.										*
\***************************************************************/
void MainWindowImpl::playerSoundfontSelect(){
#ifdef freeVersion
    QMessageBox::information(0, "Requires Paid Version", "This feature is not included in the free version of the vTar");
#else
    QByteArray playerFileNameArray, playerSfByteArray;
    char *playerSfFileName, *playerSoundFontFile;
    QString playerSfFilePath, tmpStr;


    if (playerSynthFlag == true) {
#ifdef ubuntu_dev
        playerSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "./soundfonts", tr("Soundfont File(*.sf2)"));
#elif defined ubuntu
        playerSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "/usr/share/vTar/Data/soundfonts", tr("Soundfont File(*.sf2)"));
#elif defined macosx
#ifdef freeVersion
        playerSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "vTar Lite.app/Contents/Resources/soundfonts", tr("Soundfont File(*.sf2)"));
#else
        playerSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "eTarApp.app/Contents/Resources/soundfonts", tr("Soundfont File(*.sf2)"));
#endif
#else
        playerSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "./soundfonts", tr("Soundfont File(*.sf2)"));
#endif

        if (playerSfFilePath != NULL){
            QFileInfo playerSfFileInfo(playerSfFilePath);
            QString playerSfFile = playerSfFileInfo.fileName();

            playerFileNameArray = playerSfFile.toLocal8Bit();
            playerSfFileName = playerFileNameArray.data();

            playerSfByteArray = playerSfFilePath.toLocal8Bit();
            playerSoundFontFile = playerSfByteArray.data();

            fluid_synth_sfload(playerSynth, playerSoundFontFile, 1);
            char* fsError = fluid_synth_error(playerSynth);

#ifndef mini6410
            playerCurSf->setText(playerSfFile);
#endif
        } else {
            consoleWriteWarning("No SoundFont Selected");
        }
    } else {
        consoleWriteWarning("MIDI Player not active");
    }
#endif
}

/***************************************************************\
* Name: midiSelectPressed()									    *
* Parameters: ---												*
* Description: When the user presses the button to select a		*
* *.mid file for playing, this function is called. It opens		*
* a file browser that looks for a *.mid file. It stores the		*
* file path of the selected file. It also updates the GUI to	*
* show the currently selected MIDI file.						*
\***************************************************************/
void MainWindowImpl::midiSelectPressed() {
    QString tmpStr;
    int curBPM;
    if (midiPlayback == false) {
#ifdef virtualEtar
        playerVirtual = getVirtualPointer();
#endif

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

        midiFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), macSavePath, tr("Midi files (*.mid)"));
#else
        midiFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), ".//midi", tr("Midi files (*.mid)"));
#endif

        if (midiFilePath == NULL){
            consoleWriteWarning("No File Selected");

            playerCurFile->setText("No MIDI File Selected");
#ifdef virtualEtar
            playerVirtual->virMidiPlayStop->setEnabled(false);
#endif
        } else {
            //display file name
            QFileInfo pbSfFileInfo(midiFilePath);
            QString pbSfFile = pbSfFileInfo.fileName();
            MainWindowImpl::playerCurFile->setText(pbSfFile);

            //convert file path to char*
            ba = midiFilePath.toLocal8Bit();
            pMidiFile = ba.data();
#ifdef virtualEtar
            playerVirtual->virMidiPlayStop->setEnabled(true);
#endif
            curBPM = getPlayFileTempo(pMidiFile);
            midiBPM->setValue(curBPM);
        }
    } else {
        pMidiFile = ba.data();
        tmpStr = pMidiFile;
        consoleWriteWarning("File " + tmpStr + " already playing");
    }
}

/****************************************************************************************\
* MIDI Playback Tempo Functions													     *
\****************************************************************************************/
int getPlayFileTempo(std::string parseFilePath){
#ifndef mini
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
#endif
}

void MainWindowImpl::playerSetBPM(int pBPM){
    if (midiPlayback == true){
        if (fluid_player_set_bpm(myPlayer, pBPM) == 0){
#ifdef debugMsg
            consoleWriteStatus("BPM Set Success");
#endif
        } else {
#ifdef debugMsg
            consoleWriteStatus("BPM Set Fail");
#endif
        }
    }
}

/****************************************************************************************\
* MIDI Playback Volume Functions													     *
\****************************************************************************************/
/***************************************************************\
* Name: volumePlayerSliderChanged(int)							*
* Parameters: int playerGain - the value of the volume slider	*
* Description: When the user adjusts the volume slider for the	*
* MIDI Player, this function is called and passed the value of	*
* the slider. The current volume variable is updated, and the	*
* value is passed to the function that changes the volume.		*
\***************************************************************/
void MainWindowImpl::volumePlayerSliderChanged(int playerGain){
    changePlayerVolume(playerGain);
}

/***************************************************************\
* Name: changePlayerVolume(int)									*
* Parameters: int playGain - the value of the volume			*
* Description: This function is called when the MIDI Player		*
* volume needs to be changed and is passed the value to change  *
* to. It finds the related MIDI Volume value and then sends the	*
* proper control change message to the MIDI Player synthesizer	*
* instance.														*
\***************************************************************/
void changePlayerVolume(int playGain){
    currentPlayerVolume = playGain;
    playGain = playGain * 12.7;
    for (int x = 0; x < 16; x++){
        fluid_synth_cc(playerSynth, x, 0x07, playGain);
    }
}

/***************************************************************\
* Name: playerMutePressed()										*
* Parameters: N/A												*
* Description: This function is called when the user presses the*
* mute button for the MIDI Player. It toggles the flag and then	*
* depending if muting was turned on or off it takes different	*
* actions. If muting was turned on, it sends the control change	*
* message to turn the MIDI Player volume to 0 and reflects the	*
* muted status in the GUI. If muting was turned off, it uses	*
* the current volume variable which holds the last value of the *
* slider, calculates the gain needed and sends the control		*
* change message to acheive this. It then reflects the unmuting *
* in the GUI.													*
\***************************************************************/
void MainWindowImpl::playerMutePressed(){
    int currentPlayerGain;
    isPlayerMuted = !isPlayerMuted;
    if (isPlayerMuted == true){
        for (int x = 0; x < 16; x++) {
            fluid_synth_cc(playerSynth, x, 0x07, 0);
        }
#ifndef mini6410
        playerVolCur->setText("MUTED");
        playerVolMute->setText("UNMUTE");
        playerVolSlider->setEnabled(false);
#endif
    } else {
        currentPlayerGain = currentPlayerVolume * 12.7;
        for (int x = 0; x < 16; x++) {
            fluid_synth_cc(playerSynth, x, 0x07, currentPlayerGain);
        }
#ifndef mini6410
        playerVolCur->setNum(currentPlayerVolume);
        playerVolMute->setText("MUTE");
        playerVolSlider->setEnabled(true);
#endif
    }
}

void MainWindowImpl::changePlayerProgram(int progIndex){
#ifdef mini6410
    playerSynth = getActiveSynth();
#endif
    
    int playSfId;
#ifdef windows
    playSfId = fluid_synth_sfload(playerSynth, ".//soundfonts//TimGM6mb.sf2", 1);
#elif defined macosx
    #ifdef freeVersion
        sfMe->sfont_id = fluid_synth_sfload(playerSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
    #else
        MainWindowImpl::sfont_id = fluid_synth_sfload(playerSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
        //MainWindowImpl::sfont_id = fluid_synth_sfload(playerSynth, "../Resources/soundfonts/TimGM6mb.sf2", 1);

    #endif
#elif defined ubuntu_dev
    sfMe->sfont_id = fluid_synth_sfload(playerSynth, "./soundfonts/TimGM6mb.sf2", 1);
#elif defined ubuntu
    #ifdef freeVersion
        sfMe->sfont_id = fluid_synth_sfload(playerSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
    #else
        sfMe->sfont_id = fluid_synth_sfload(playerSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
    #endif
#else
    #ifndef mini6410
        playSfId = fluid_synth_sfload(playerSynth, "/home/balute/soundfonts/TimGM6mb.sf2", 1);
    #endif
#endif

#ifndef mini6410
    for (int x = 0; x < 16; x++){
        fluid_synth_program_select(playerSynth, x, playSfId, 0, progIndex);
    }
#else
    fluid_synth_program_select(playerSynth, 11, playSfId, 0, progIndex);
#endif
}
