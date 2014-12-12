#include "StdAfx.h"
#include "sequencer.h"

#ifdef sequencer
#include "MidiFileIn.h"


using namespace stk;


/*************************************************\
 * Sequencer Variables                           *
\*************************************************/
MainWindowImpl *seq_me;
fluid_synth_t* seqSynth;
fluid_audio_driver_t* seqDriver;
fluid_sequencer_t* mySequencer;
short synthSeqID, mySeqID;
unsigned int now;
unsigned int seqduration;	
bool tempoEventFlag = false;
bool sequencerOn = false;
bool seqSynthFlag = false;
bool isSeqMuted = false;
int currentSeqVolume = 5;

//console *seqConsole;

/*************************************************\
 * MIDI Parsing Variables                        *
\*************************************************/
vector<unsigned char> midiEvent;
const char * parserFile = NULL;
QString parseFilePath = NULL;
QByteArray Pba;
QString parseSfFilePath = NULL;
QByteArray parseSfByteArray;

/****************************************************************************************\
* Sequencer Synth Functions			     											     *
\****************************************************************************************/
/***************************************************************\
* Name: startSequencerSynth()									*
* Parameters: N/A												*
* Description: This function will create a FluidSynth			*
* synthesizer instance to be used specifically with the			*
* sequencer. It uses a common set of FluidSynth settings,		*
* sets up an audio driver and then a synthesizer. It also		*
* loads a default SoundFont. This function is called in the		*
* constructor so the Ssequencer Synth is always on while the	*
* app is running.												*
\***************************************************************/
void MainWindowImpl::startSequencerSynth(){
    if (seqSynthFlag == false){
        seqSynth = new_fluid_synth(settings);
        seqDriver = new_fluid_audio_driver(settings, seqSynth);

        //load whatever soundfont you need
#ifdef windows
        fluid_synth_sfload(seqSynth, ".//soundfonts//setar.sf2", 1);
#elif defined ubuntu_dev
        fluid_synth_sfload(seqSynth, "./soundfonts/setar.sf2", 1);
#elif defined ubuntu
    #ifdef freeVersion
            fluid_synth_sfload(seqSynth, "/usr/share/vTar Lite/Data/soundfonts/setar.sf2", 1);
    #else
            fluid_synth_sfload(seqSynth, "/usr/share/vTar/Data/soundfonts/setar.sf2", 1);
    #endif
#elif defined macosx
    #ifdef freeVersion
            fluid_synth_sfload(seqSynth, "vTar Lite.app/Contents/Resources/soundfonts/setar.sf2", 1);
    #else
            fluid_synth_sfload(seqSynth, "vTar.app/Contents/Resources/soundfonts/setar.sf2", 1);
    #endif
#else
        fluid_synth_sfload(seqSynth, "./soundfonts/setar.sf2", 1);
#endif

        consoleWriteStatus("Sequencer synthesizer successfully set up");
        seqSynthFlag = true;
    }
}

/***************************************************************\
* Name: endSequencerSynth()										*
* Parameters: N/A												*
* Description: This function is used to end the sequencer		*
* FluidSynth synthesizer instance. It checks if the synth is	*	
* active and then the sequencer, and deletes whatever is		*
* necessary. This function is called in the destructor to free	*
* the memory used by FluidSynth for the sequencer.				*
\***************************************************************/
void MainWindowImpl::endSequencerSynth(){
	
    if (seqSynthFlag == true) {
        if (sequencerOn == true){
            delete_fluid_sequencer(mySequencer);
        }
        delete_fluid_audio_driver(seqDriver);
        delete_fluid_synth(seqSynth);

        consoleWriteStatus("Sequencer synthesizer successfully ended");
    }
}

/****************************************************************************************\
* Sequencer Control Functions 														     *
\****************************************************************************************/
/***************************************************************\
* Name: createSeq()												*	
* Parameters: N/A											    *
* Description: This function will create a new FluidSynth		*
* sequencer to use to play the parsed MIDI file. Toggles a flag	*
* accordingly.													*
\***************************************************************/
void createSeq() {
	seq_me = getWindowPointer();
    if (seqSynthFlag == true) {
        if (sequencerOn == false) {

			#ifdef mini6410
				mySequencer = new_fluid_sequencer();
			#elif defined overo
				mySequencer = new_fluid_sequencer();
			#else
				mySequencer = new_fluid_sequencer2(0);
			#endif

            // register synth as first destination
            synthSeqID = fluid_sequencer_register_fluidsynth(mySequencer, seqSynth);

            sequencerOn = true;

            seq_me->consoleWriteStatus("Sequencer On");
        } else {
            seq_me->consoleWriteWarning("Sequencer already active");
        }
    } else {
        seq_me->consoleWriteWarning("Sequencer synthesizer not active");
    }
}

/****************************************************************************************\
* Sequencer Volume Functions 														     *
\****************************************************************************************/
/***************************************************************\
* Name: volumeSeqSliderChanged(int)								*
* Parameters: int sequencerGain - the value of the volume slider*
* Description: When the user adjusts the volume slider for the	*
* sequencer, this function is called and passed the value of	*
* the slider. The current volume variable is updated, and the	*
* value is passed to the function that changes the volume.		*
\***************************************************************/
void MainWindowImpl::volumeSeqSliderChanged(int sequencerGain){
    currentSeqVolume = sequencerGain;
    changeSeqVolume(sequencerGain);
}

/***************************************************************\
* Name: changeSeqVolume(int)									*
* Parameters: int seqGain - the value of the volume				*
* Description: This function is called when the sequencer volume*
* needs to be changed and is passed the value to change to. It	*
* finds the related MIDI Volume value and then sends the proper	*
* control change message to the sequencer synthesizer instance. *
\***************************************************************/
void changeSeqVolume(int seqGain){
    seqGain = seqGain * 12.7;
    for (int x = 0; x < 16; x++){
        fluid_synth_cc(seqSynth, x, 0x07, seqGain);
    }
}

/***************************************************************\
* Name: seqMutePressed()										*
* Parameters: N/A												*
* Description: This function is called when the user presses the*
* mute button for the sequencer. It toggles the flag and then	*
* depending if muting was turned on or off it takes different	*
* actions. If muting was turned on, it sends the control change	*
* message to turn the sequencer volume to 0 and reflects the	*
* muted status in the GUI. If muting was turned off, it uses	*
* the current volume variable which holds the last value of the *
* slider, calculates the gain needed and sends the control		*
* change message to acheive this. It then reflects the unmuting *
* in the GUI.													*
\***************************************************************/
void MainWindowImpl::seqMutePressed(){
    int currentSeqGain;
    isSeqMuted = !isSeqMuted;
    if (isSeqMuted == true){
        for (int x = 0; x < 16; x++) {
            fluid_synth_cc(seqSynth, x, 0x07, 0);
        }
        seqVolCur->setText("MUTED");
        seqVolMute->setText("UNMUTE");
        seqVolSlider->setEnabled(false);
    } else {
        currentSeqGain = currentSeqVolume * 12.7;
        for (int x = 0; x < 16; x++) {
            fluid_synth_cc(seqSynth, x, 0x07, currentSeqGain);
        }
        seqVolCur->setNum(currentSeqVolume);
        seqVolMute->setText("MUTE");
        seqVolSlider->setEnabled(true);
    }
}

/****************************************************************************************\
* Sequencer Event Functions 														     *
\****************************************************************************************/
/***************************************************************\
* Name: sendNoteOn(int, short, short, unsigned int)				*	
* Parameters: int chan - the MIDI channel					    *
* short key - the note number									*
* short vel - the MIDI velocity									*
* unsigned int dTime - delta time								*
* Description: This function will scheduale a note on event		*
* with the sequencer with the parameters passed to it. It		*
* scheduales it dTime after the last schedualed event.			*
\***************************************************************/
void sendNoteOn(int chan, short key, short vel, unsigned int dTime) {
    int fluid_res;
    fluid_event_t *evt = new_fluid_event();
    fluid_event_set_source(evt, -1);
    fluid_event_set_dest(evt, synthSeqID);
    fluid_event_noteon(evt, chan, key, vel);
    fluid_res = fluid_sequencer_send_at(mySequencer, evt, dTime, 1);
    delete_fluid_event(evt);
}

/***************************************************************\
* Name: sendNoteOff(int, short, short, unsigned int)			*	
* Parameters: int chan - the MIDI channel					    *
* short key - the note number									*
* unsigned int dTime - delta time								*
* Description: This function will scheduale a note off event	*
* with the sequencer with the parameters passed to it. It		*
* scheduales it dTime after the last schedualed event.			*
\***************************************************************/
void sendNoteOff(int chan, short key, unsigned int dTime) {
    int fluid_res;
    fluid_event_t *evt = new_fluid_event();
    fluid_event_set_source(evt, -1);
    fluid_event_set_dest(evt, synthSeqID);
    fluid_event_noteoff(evt, chan, key);
    fluid_res = fluid_sequencer_send_at(mySequencer, evt, dTime, 1);
    delete_fluid_event(evt);
}

/***************************************************************\
* Name: sendPitchBend(int, short, short, unsigned int)			*	
* Parameters: int chan - the MIDI channel					    *
* int pitch - pitch bend value									*
* unsigned int dTime - delta time								*
* Description: This function will scheduale a pitch bend event	*
* with the sequencer with the parameters passed to it. It		*
* scheduales it dTime after the last schedualed event.			*
\***************************************************************/
void sendPitchBend(int chan, int pitch, unsigned int dTime) {
    int fluid_res;
    fluid_event_t *evt = new_fluid_event();
    fluid_event_set_source(evt, -1);
    fluid_event_set_dest(evt, synthSeqID);
    fluid_event_pitch_bend(evt, chan, pitch);
    fluid_res = fluid_sequencer_send_at(mySequencer, evt, dTime, 1);
    delete_fluid_event(evt);
}

/****************************************************************************************\
* File Parsing Functions			     											     *
\****************************************************************************************/
/***************************************************************\
* Name: getParseFile()											*	
* Parameters: N/A												*
* Description: This function will open a file browser and allow	*
* the user to select a MIDI file to parse and play. The file	*
* path is saved to a variable for later use.					*
\***************************************************************/
void MainWindowImpl::getParseFile() {
	
    if (sequencerOn == false) {
		#ifdef ubuntu_dev
			parseFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "./midi", tr("Midi files (*.mid)"));
		#elif defined ubuntu
			#ifdef freeVersion
				parseFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "/usr/share/vTar Lite/Data/midi", tr("Midi files (*.mid)"));
			#else
				parseFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "/usr/share/vTar/Data/midi", tr("Midi files (*.mid)"));
			#endif
		#elif defined macosx
			#ifdef freeVersion
				parseFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "vTar Lite.app/Contents/Resources/midi", tr("Midi files (*.mid)"));
			#else
				parseFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "vTar.app/Contents/Resources/midi", tr("Midi files (*.mid)"));
		   #endif
		#else
			parseFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), ".//midi", tr("Midi files (*.mid)"));
		#endif
	
        if (parseFilePath != NULL) {
            QFileInfo parseFileInfo(parseFilePath);
            QString parseFile = parseFileInfo.fileName();
            MainWindowImpl::curParseFile->setText(parseFile);

            Pba = parseFilePath.toLocal8Bit();
            parserFile = Pba.data();
        } else {
            curParseFile->setText("No MIDI File Selected");
            consoleWriteWarning("No file selected");
        }
    } else {
        consoleWriteWarning("Sequencer already active");
    }
}

/***************************************************************\
* Name: parseSfButton()											*	
* Parameters: N/A												*
* Description: This function will prompt the user to select a	*
* SoundFont to use with the sequencer with a file browser. It	*
* saved the file path of the SoundFont for later use.			*
\***************************************************************/
void MainWindowImpl::parseSfButton() {
	QString tmpStr;
	
#ifdef freeVersion
    QMessageBox::information(0, "Requires Paid Version", "This feature is not included in the free version of the vTar");
#else
    QByteArray parseFileNameArray, parseSfByteArray;
    char *parseSfFileName, *parseSoundFontFile;
    QString parseSfFilePath;

    if (seqSynthFlag == true) {

		#ifdef ubuntu_dev
			parseSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "./soundfonts", tr("Soundfont File(*.sf2)"));
		#elif defined ubuntu
			parseSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "/usr/share/vTar/Data/soundfonts", tr("Soundfont File(*.sf2)"));
		#elif defined macosx
			#ifdef freeVersion
				parseSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "vTar Lite.app/Contents/Resources/soundfonts", tr("Soundfont File(*.sf2)"));
			#else
				parseSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "vTar.app/Contents/Resources/soundfonts", tr("Soundfont File(*.sf2)"));
			#endif
		#else
			parseSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), ".//soundfonts", tr("Soundfont File(*.sf2)"));
		#endif

        if (parseSfFilePath != NULL){
            QFileInfo parseSfFileInfo(parseSfFilePath);
            QString parseSfFile = parseSfFileInfo.fileName();

            parseFileNameArray = parseSfFile.toLocal8Bit();
            parseSfFileName = parseFileNameArray.data();

            parseSfByteArray = parseSfFilePath.toLocal8Bit();
            parseSoundFontFile = parseSfByteArray.data();

			tmpStr = parseSoundFontFile;
			consoleWriteStatus("Loading " + tmpStr + " into the sequencer..");

            fluid_synth_sfload(seqSynth, parseSoundFontFile, 1);
            char* fsError = fluid_synth_error(seqSynth);
            MainWindowImpl::curParseSf->setText(parseSfFile);

        } else {
            consoleWriteWarning("No SoundFont Selected");
        }
    } else {
        consoleWriteWarning("Sequencer synthesizer not active");
    }
#endif
}

/***************************************************************\
* Name: playParsedFile()										*	
* Parameters: N/A												*
* Description: This function will allow the user to start the	*
* parsing and playing of the MIDI file from the GUI. It checks	*
* if a MIDI file has been selected and that it is not already	*
* playing. If it meets this check, the file path will be passed *
* to the parser/sequencer.										*
\***************************************************************/
void MainWindowImpl::playParsedFile() {
	
    if (seqSynthFlag == true){
        if (parseFilePath != NULL) {
            if (sequencerOn == false){
                string s1(parserFile);
                parseMidiFile(s1);
                seqCurStatus->setText("ON");
            } else {
                consoleWriteWarning("File already playing");
            }
        } else {
            consoleWriteWarning("Nothing to play");
        }
    } else {
        consoleWriteWarning("Sequencer synthesizer not active");
    }
}

/***************************************************************\
* Name: stopParsedFile()										*	
* Parameters: N/A											    *
* Description: This function will delete the FluidSynth			*
* sequencer, audio driver and synthesizer being used to play	*
* the parsed file. This will stop the file from being played.	*
* Toggles a flag accordingly.									*
\***************************************************************/
void MainWindowImpl::stopParsedFile() {
	
    if (seqSynthFlag == true){
        if (sequencerOn == true) {
            delete_fluid_sequencer(mySequencer);
            sequencerOn = false;

            consoleWriteStatus("Sequencer Off");
            seqCurStatus->setText("OFF");
        } else {
            consoleWriteWarning("Nothing to stop");
        }
    } else {
        consoleWriteWarning("Sequencer synthesizer not active");
    }
}

/***************************************************************\
* Name: parseMidiFile(std::string)								*	
* Parameters: std::string parseFilePath - the file path of the	*
* MIDI file to parse.											*
* Description: This function is passed the file path of the		*
* MIDI file to parse. It parses the file event by event and		*
* passes the parameters of each event to the sequencer. The		*
* delta time value of each event determines the timing of the	*
* sequencer. It checks the status byte of each event and passes	*
* the parameters to the correct function out of sendNoteOn(),	*
* sendNoteOff(), and sendPitchBend().							*
\***************************************************************/
void parseMidiFile(std::string parseFilePath) {

    unsigned long ticks, absoluteTicks;
    int timeDiv, BPM;
    double seconds, SPQN, duration, absoluteDuration;
    int ticksPerSecond;

    unsigned int parseStatus, parseChannel;

    int chan, pitch, pitchValue;
    int readBPM;
    short key, vel;
    unsigned int dTime;
    MidiFileIn midiParser(parseFilePath);

    seq_me = getWindowPointer();

    createSeq();

    //time starts at 0
    absoluteDuration = 0;
    absoluteTicks = 0;

    //gets default BPM
    seconds = midiParser.getTickSeconds(0);     // get seconds per tick
    timeDiv = midiParser.getDivision();		// get ticks per quarter tone
    SPQN = seconds * timeDiv;                   // seconds per quarter tone = seconds per tick * ticks per quarter tone
    BPM = 60 / SPQN;                            // beats per minute = seconds per minute / seconds per quarter tone
    seq_me->midiBPM->setValue(BPM);

	ticks = midiParser.getNextEvent(&midiEvent, 0);
    do {
        //obtain event
        
        if (midiEvent.size() == 0) {
            //if end of file size will be 0
            break;
        }
        readBPM = seq_me->midiBPM->value();

        seconds = midiParser.getTickSeconds(0); //get seconds per tick
        //cout << "VALUE: " << seconds << endl;

        duration = ticks * (seconds * 1000);	//duration of each event in ms
        duration = duration * ((double)BPM / (double)readBPM);

        //get status byte and channel byte
        parseStatus = (midiEvent[0]>>4) & 0x0F;
        parseChannel = midiEvent[0] & 0x0F;
        chan = (int) parseChannel;

        dTime = (unsigned int) absoluteDuration;
		
        if (parseStatus == 0x9) {
            key = (short) midiEvent[1];
            vel = (short) midiEvent[2];

            sendNoteOn(chan, key, vel, dTime);

            absoluteDuration += duration;			//total duration of file in ms
            absoluteTicks += ticks;					//total duration of file in ticks

        } else if (parseStatus == 0xE) {
            // value = (MSB * 128) + LSB
            pitchValue = ((int)midiEvent[2] * 128) + (int)midiEvent[1];

            sendPitchBend(chan, pitchValue, dTime);

            absoluteDuration += duration;			//total duration of file in ms
            absoluteTicks += ticks;					//total duration of file in ticks


        } else if (parseStatus == 0x8) {
            key = (short) midiEvent[1];

            absoluteDuration += duration;			//total duration of file in ms
            absoluteTicks += ticks;					//total duration of file in ticks

        } else if (midiEvent[0] == 0xFF) {
            if (midiEvent[1] == 0x51 && midiEvent[2] == 0x03) {

                //tempo event
                timeDiv = midiParser.getDivision();		// get ticks per quarter tone
                SPQN = seconds * timeDiv;	  //seconds per quarter tone = seconds per tick * ticks per quarter tone
                BPM = 60 / SPQN;			  // beats per minute = seconds per minute / seconds per quarter tone
                ticksPerSecond = 1 / seconds; //convert seconds per tick into ticks per second
                seq_me->midiBPM->setValue(BPM);

                //cout << "BPM: " << dec << BPM << "\n";
            }
        } else {
            //cout << "\nParse Status: 0x" << hex << parseStatus << "\n";
        }

		ticks = midiParser.getNextEvent(&midiEvent, 0);
    }while(midiEvent.size() != 0);
}

#endif