#include "StdAfx.h"
#include "metronome.h"
#include "sustain.h"
#include "percussion.h"

#ifdef virtualEtar
    #include "virtual.h"
#endif

/****************************************************************************************\
* Metronome Variables																     *
\****************************************************************************************/
//FluidSynth Variables
fluid_sequencer_t *metroSequencer;
fluid_synth_t* metroSynth;
fluid_audio_driver_t* metroDriver;

//Sequencer Variables
short synth_destination, client_destination;
unsigned int time_marker;

/* default tempo, beats per minute */
#define TEMPO 120
unsigned int note_duration = 60000 / TEMPO;

/* metronome click/bell */
unsigned int weak_note = 75;
unsigned int strong_note = 68;

/* number of notes in one pattern */
unsigned int pattern_size = 4;
bool metroFlag = false;
bool metroSynthFlag = false;
bool isMetroMuted = false;
int currentMetroVolume = 5;

#ifdef virtualEtar
	Virtual *metroVirPtr;
#endif

/****************************************************************************************\
* Metronome Synth Functions															     *
\****************************************************************************************/
/***************************************************************\
* Name: startMetroSynth()										*
* Parameters: N/A												*
* Description: This function will create a FluidSynth			*
* synthesizer instance to be used specifically with the			*
* metronome. It uses a common set of FluidSynth settings,		*
* sets up an audio driver and then a synthesizer. It also		*
* loads a default SoundFont. This function is called in the		*
* constructor so the Metronome Synth is always on while the		*
* app is running.												*
\***************************************************************/
void MainWindowImpl::startMetroSynth(){
    if (metroSynthFlag == false) {
		
        metroSynth = new_fluid_synth(settings);
        metroDriver = new_fluid_audio_driver(settings, metroSynth);

        //load whatever soundfont you need
#ifdef windows
        fluid_synth_sfload(metroSynth, ".//soundfonts//drums.sf2", 1);
#elif defined ubuntu_dev
        fluid_synth_sfload(metroSynth, "./soundfonts/drums.sf2", 1);
#elif defined ubuntu
    #ifdef freeVersion
        fluid_synth_sfload(metroSynth, "/usr/share/vTar Lite/Data/soundfonts/drums.sf2", 1);
    #else
        fluid_synth_sfload(metroSynth, "/usr/share/vTar/Data/soundfonts/drums.sf2", 1);
    #endif
#elif defined macosx
    #ifdef freeVersion
            fluid_synth_sfload(metroSynth, "vTar Lite.app/Contents/Resources/soundfonts/drums.sf2", 1);
    #else
            fluid_synth_sfload(metroSynth, "eTarApp.app/Contents/Resources/soundfonts/drums.sf2", 1);
            //fluid_synth_sfload(metroSynth, "../Resources/soundfonts/drums.sf2", 1);
    #endif
#else
        fluid_synth_sfload(metroSynth, "/home/balute/soundfonts/drums.sf2", 1);
#endif

		//Sustain Message 16 Channels
		for (int x = 0; x < 16; x ++){
			fluid_synth_cc(metroSynth, x, 0x40, 0);
		}

		#ifdef debugMsg
			consoleWriteStatus("Metronome synthesizer successfully set up");
		#endif

		metroSynthFlag = true;
    }
}

/***************************************************************\
* Name: endMetroSynth()											*
* Parameters: N/A												*
* Description: This function is used to end the metronome		*
* FluidSynth synthesizer instance. It checks if the synth is	*	
* active and then the sequencer, and deletes whatever is		*
* necessary. This function is called in the destructor to free	*
* the memory used by FluidSynth for the metronome.				*
\***************************************************************/
void MainWindowImpl::endMetroSynth(){
    if (metroSynthFlag == true) {
		
        if (metroFlag == true){
			#ifdef debugMsg
				consoleWriteStatus("Sequencer active. Ending..");
			#endif
            delete_fluid_sequencer(metroSequencer);
        }
        delete_fluid_audio_driver(metroDriver);
        delete_fluid_synth(metroSynth);

		#ifdef debugMsg
			consoleWriteStatus("Metronome synthesizer successfully ended");
		#endif
    }
}

/****************************************************************************************\
* Metronome Control Functions 														     *
\****************************************************************************************/
/***************************************************************\
* Name: startMetroPressed()										*
* Parameters: ---												*
* Description: When the user presses the start metronome button	*
* on the GUI this function is called. It first checks if there	*
* is already an active metronome, and if so, deletes it. Then	*
* it will procede to set up a new FluidSynth sequencer for it	*
* to use. It loads a SoundFont, initializes the sequencer, then	*
* begins scheduling the metronome pattern.						*
\***************************************************************/
void MainWindowImpl::startMetroPressed()
{
#ifdef virtualEtar
    metroVirPtr = getVirtualPointer();
#endif

#ifdef mini6410
    metroSynthFlag = true;
    metroSynth = getActiveSynth();
#endif
	
    if (metroSynthFlag == true) {
        if (metroFlag == false) {

            metroSequencer = new_fluid_sequencer();
            metroFlag = true;

            QString metroBPM;
            QString metroBeats;
            metroBPM.setNum(MainWindowImpl::tempoBox->value());
            metroBeats.setNum(MainWindowImpl::beatsBox->value());

#ifdef virtualEtar
            setMetroFlag(true);
            metroVirPtr->virMetroToggleBtn->setText("Off");
#endif
            metroCurStatus->setText("ON");
#ifndef mini6410
            MainWindowImpl::curMetroLbl->setText("On, " + metroBeats + ", " + metroBPM);
#endif
            /* register the synth with the sequencer */
            synth_destination = fluid_sequencer_register_fluidsynth (metroSequencer, metroSynth);

            /* register the client name and callback */
            client_destination = fluid_sequencer_register_client (metroSequencer, "fluidsynth_metronome", sequencer_callback, NULL);
            pattern_size = (unsigned int)beatsBox->value();
            //note_duration = 60000 / tempoBox->value();

            /* get the current time in ticks */
            time_marker = fluid_sequencer_get_tick (metroSequencer);

            /* schedule patterns */
            schedule_pattern ();
            schedule_timer_event ();
            schedule_pattern ();
        } else {
			consoleWriteWarning("Metronome already active");
        }
    } else {
		consoleWriteWarning("Metronome Synth not set up");
    }
}

/***************************************************************\
* Name: stopMetroPressed()										*
* Parameters: ---												*
* Description: When the user presses the stop metronome button	*
* on the GUI this function is called. It changes the metronome	*
* flag to false and deletes the FluidSynth sequencer used by	*
* the metronome. This stops it from playing.					*
\***************************************************************/
void MainWindowImpl::stopMetroPressed()
{
#ifdef virtualEtar
    metroVirPtr = getVirtualPointer();
#endif
    if (metroSynthFlag == true && metroFlag == true) {
        delete_fluid_sequencer(metroSequencer);
        metroFlag = false;   
#ifdef virtualEtar
        setMetroFlag(false);
        metroVirPtr->virMetroToggleBtn->setText("On");
#endif
        metroCurStatus->setText("OFF");
#ifndef mini
        MainWindowImpl::curMetroLbl->setText("Off");
#endif
    } else {
        consoleWriteWarning("Metronome Synth not set up");
    }
}

/****************************************************************************************\
* Metronome Settings Functions 														     *
\****************************************************************************************/
/***************************************************************\
* Name: beatChanged(int)										*
* Parameters: int beats - number of beats per measure			*
* Description: When the user changes the beats per measure		*
* value in the GUI this function is called. It will update the	*
* pattern_size variable with this value for later use.			*
\***************************************************************/
void MainWindowImpl::beatChanged(int beats){
    pattern_size = (unsigned int)beats;
#ifdef virtualEtar
    metroVirPtr = getVirtualPointer();
    metroVirPtr->virMetroBeatsBox->setValue(beats);
#endif
    if (metroFlag == true) {
        QString metroBPM;
        QString metroBeats;
        metroBPM.setNum(MainWindowImpl::tempoBox->value());
        metroBeats.setNum(beats);
#ifndef mini
        MainWindowImpl::curMetroLbl->setText("On, " + metroBeats + ", " + metroBPM);
#endif
    }
}

/***************************************************************\
* Name: tempoChanged(int)										*
* Parameters: int tempo - tempo in beats per minute				*
* Description: When the user changes the tempo value in the		*
* GUI this function is called. It will calculate the duration	*
* of a note based on this tempo and store it for later use.		*
\***************************************************************/
void MainWindowImpl::tempoChanged(int tempo){
    note_duration = 60000 / tempo;
    if (metroFlag == true) {
#ifdef virtualEtar
        metroVirPtr = getVirtualPointer();
#endif
        QString metroBPM;
        QString metroBeats;
#ifdef virtualEtar
        metroVirPtr->virMetroTempoBox->setValue(tempo);
#endif
        metroBPM.setNum(tempo);
        metroBeats.setNum(MainWindowImpl::beatsBox->value());
#ifndef mini
        MainWindowImpl::curMetroLbl->setText("On, " + metroBeats + ", " + metroBPM);
#endif
    }
}

/***************************************************************\
* Name: metroSoundfontSelect()									*
* Parameters: N/A												*
* Description: When the user presses the button to load a		*
* SoundFont for the metronome, this function is called. It		*
* opens a file browers for the user to select a SoundFont file	*
* to use. It will then load the SoundFont into the metronome	*
* synth instance if it is active, and update the metronome GUI	*
* to reflect the current SoundFont.								*
\***************************************************************/
void MainWindowImpl::metroSoundfontSelect(){
#ifdef freeVersion
    QMessageBox::information(0, "Requires Paid Version", "This feature is not included in the free version of the vTar");
#else
    QByteArray metroFileNameArray, metroSfByteArray;
    char *metroSfFileName, *metroSoundFontFile;
    QString metroSfFilePath, tmpStr;

    if (metroSynthFlag == true) {

	#ifdef ubuntu_dev
		metroSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "./soundfonts", tr("Soundfont File(*.sf2)"));
	#elif defined ubuntu
		#ifdef freeVersion
			metroSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "/usr/share/vTar Lite/Data/soundfonts", tr("Soundfont File(*.sf2)"));
		#else
			metroSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "/usr/share/vTar/Data/soundfonts", tr("Soundfont File(*.sf2)"));
		#endif
	#elif defined macosx
		#ifdef freeVersion
			metroSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "vTar Lite.app/Contents/Resources/soundfonts", tr("Soundfont File(*.sf2)"));
		#else
			metroSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "eTarApp.app/Contents/Resources/soundfonts", tr("Soundfont File(*.sf2)"));
		#endif
	#elif defined mini6410
            metroSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "/home/balute/soundfonts", tr("Soundfont File(*.sf2)"));
	#else
			metroSfFilePath = QFileDialog::getOpenFileName(this, tr("Select Soundfont"), "./soundfonts", tr("Soundfont File(*.sf2)"));
	#endif

        if (metroSfFilePath != NULL){
            QFileInfo metroSfFileInfo(metroSfFilePath);
            QString metroSfFile = metroSfFileInfo.fileName();

            metroFileNameArray = metroSfFile.toLocal8Bit();
            metroSfFileName = metroFileNameArray.data();

            metroSfByteArray = metroSfFilePath.toLocal8Bit();
            metroSoundFontFile = metroSfByteArray.data();

            fluid_synth_sfload(metroSynth, metroSoundFontFile, 1);
            char* fsError = fluid_synth_error(metroSynth);

			tmpStr = metroSfFileName;
			consoleWriteStatus("Loading " + tmpStr + " into the metronome..");
#ifndef mini6410
            curMetroSfLbl->setText(metroSfFile);
#endif
        } else {
            consoleWriteWarning("No SoundFont Selected");
        }
    } else {
        consoleWriteWarning("Metronome not active");
    }
#endif
}

#ifdef mini6410
void MainWindowImpl::metroSoundProgramSelect(int sProgIndex){
    bool susVal;

    metroSynth = getActiveSynth();
    //metroappInstrumentList->setCurrentIndex(sProgIndex);

    fluid_synth_program_select(metroSynth, 10, MainWindowImpl::sfont_id, 0, sProgIndex);

    susVal = getSustainValueFor(sProgIndex);
    if (susVal == true){
        fluid_synth_cc(metroSynth, 10, 0x40, 100);
    } else {
        fluid_synth_cc(metroSynth, 10, 0x40, 0);
    }
}
#endif

/****************************************************************************************\
* Metronome Note Functions																     *
\****************************************************************************************/
//Sets the Strong note of the metronome
void MainWindowImpl::setStrongNote(int newStrong){
	strong_note = newStrong;
}

//Sets the weak note of the metronome
void MainWindowImpl::setWeakNote(int newWeak){
	weak_note = newWeak;
}
/****************************************************************************************\
* Metronome Volume Functions 														     *
\****************************************************************************************/
/***************************************************************\
* Name: volumeMetroSliderChanged(int)							*
* Parameters: int metroGain - the value of the volume slider	*
* Description: When the user adjusts the volume slider for the	*
* metronome, this function is called and passed the value of	*
* the slider. The current volume variable is updated, and the	*
* value is passed to the function that changes the volume.		*
\***************************************************************/
void MainWindowImpl::volumeMetroSliderChanged(int metroGain){
    currentMetroVolume = metroGain;
    changeMetroVolume(metroGain);
}

/***************************************************************\
* Name: changeMetroVolume(int)									*
* Parameters: int metGain - the value of the volume				*
* Description: This function is called when the metronome volume*
* needs to be changed and is passed the value to change to. It	*
* finds the related MIDI Volume value and then sends the proper	*
* control change message to the metronome synthesizer instance. *
\***************************************************************/
void changeMetroVolume(int metGain){
    #ifdef mini6410
        metroSynth = getActiveSynth();
    #endif

    metGain = metGain * 12.7;
    for (int x = 0; x < 16; x++){
        fluid_synth_cc(metroSynth, x, 0x07, metGain);
    }
}

/***************************************************************\
* Name: metroMutePressed()										*
* Parameters: N/A												*
* Description: This function is called when the user presses the*
* mute button for the metronome. It toggles the flag and then	*
* depending if muting was turned on or off it takes different	*
* actions. If muting was turned on, it sends the control change	*
* message to turn the metronome volume to 0 and reflects the	*
* muted status in the GUI. If muting was turned off, it uses	*
* the current volume variable which holds the last value of the *
* slider, calculates the gain needed and sends the control		*
* change message to acheive this. It then reflects the unmuting *
* in the GUI.													*
\***************************************************************/
void MainWindowImpl::metroMutePressed(){
    int currentMetroGain;

    #ifdef mini6410
        metroSynthFlag = true;
        metroSynth = getActiveSynth();
    #endif

    isMetroMuted = !isMetroMuted;
    if (isMetroMuted == true){
        for (int x = 0; x < 16; x++) {
            fluid_synth_cc(metroSynth, x, 0x07, 0);
        }
#ifndef mini6410
        metroVolCur->setText("MUTED");
        metroVolMute->setText("UNMUTE");
        metroVolSlider->setEnabled(false);
#endif

    } else {
        currentMetroGain = currentMetroVolume * 12.7;
        for (int x = 0; x < 16; x++) {
            fluid_synth_cc(metroSynth, x, 0x07, currentMetroGain);
        }
#ifndef mini6410
        metroVolCur->setNum(currentMetroVolume);
        metroVolMute->setText("MUTE");
        metroVolSlider->setEnabled(true);
#endif

    }
}

/****************************************************************************************\
* Metronome Sequencer Functions 													     *
\****************************************************************************************/
/***************************************************************\
* Name: schedule_noteon(int, short, unsigned int)				*
* Parameters: int chan - MIDI Channel							*
* short key - note number										*
* unsigned int ticks - delta time in ticks						*
* Description: This function will scheduale a note on event     *
* with the metronome sequencer.									*
\***************************************************************/
void schedule_noteon (int chan, short key, unsigned int ticks) {
    fluid_event_t *ev = new_fluid_event ();
    fluid_event_set_source (ev, -1);
    fluid_event_set_dest (ev, synth_destination);
    fluid_event_noteon (ev, chan, key, 127);
    fluid_sequencer_send_at (metroSequencer, ev, ticks, 1);
    delete_fluid_event (ev);
}

/***************************************************************\
* Name: schedule_noteoff(int, short, unsigned int)				*
* Parameters: int chan - MIDI Channel							*
* short key - note number										*
* unsigned int ticks - delta time in ticks						*
* Description: This function will scheduale a note off event     *
* with the metronome sequencer.									*
\***************************************************************/
void schedule_noteoff (int chan, short key, unsigned int ticks) {
    int fluid_res;
    fluid_event_t *evt = new_fluid_event();
    fluid_event_set_source(evt, -1);
    fluid_event_set_dest(evt, synth_destination);
    fluid_event_noteoff(evt, chan, key);
    fluid_res = fluid_sequencer_send_at(metroSequencer, evt, ticks, 1);
    delete_fluid_event(evt);
}

/***************************************************************\
* Name: schedule_timer_event()									*
* Parameters: ---												*
* Description: This function will scheduale a timer event	    *
* with the metronome sequencer.									*
\***************************************************************/
void schedule_timer_event () {
    fluid_event_t *ev = new_fluid_event ();
    fluid_event_set_source (ev, -1);
    fluid_event_set_dest (ev, client_destination);
    fluid_event_timer (ev, NULL);
    fluid_sequencer_send_at (metroSequencer, ev, time_marker, 1);
    delete_fluid_event (ev);
}

/***************************************************************\
* Name: schedule_pattern()										*
* Parameters: ---												*
* Description: This function will scheduale a pattern in the	*
* metronome pattern with the metronome sequencer.				*
\***************************************************************/
void schedule_pattern () {
    int i, note_time;
    note_time = time_marker;
    for (i = 0; i < pattern_size; ++i) {
        schedule_noteon (10, i ? weak_note : strong_note, note_time);
        note_time += note_duration;
        schedule_noteoff(10, i ? weak_note : strong_note, note_time);
    }
    time_marker = note_time;
}

/***************************************************************\
* Name: schedule_pattern()										*
* Parameters: ---												*
* Description: This function acts as the callback function		*
* for the metronome sequencer. Everytime it is called it		*
* scheduales a timer event and the next event in the pattern.	*
\***************************************************************/
void sequencer_callback (unsigned int time, fluid_event_t *event, fluid_sequencer_t *seq, void *data) {
    schedule_timer_event ();
    schedule_pattern ();
}
