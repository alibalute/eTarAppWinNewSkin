#include "StdAfx.h"
#include "mainwindowimpl.h"
#include "volume.h"
#include "bluetooth.h"
//#include "libusb2.h"
#include "freqtable.h"
#include "sustain.h"
#include "tuning.h"
#include "settings.h"


#ifndef mini6410
    #include "metronome.h"
    #include "playback.h"
    #include "pattern.h"
    #include "sequencer.h"
    #include "voicecmd.h"
    #include "helpwindow.h"
    #include "recording.h"
#endif

#ifdef virtualEtar
    #include "virtual.h"
#endif

#ifdef windows
    #include "sharewindow.h"
    #include "winmm.h"
#endif

#ifdef linux_smtp
    #include "vmime/vmime.hpp"
    #include "vmime/platforms/posix/posixHandler.hpp"
    #include <dirent.h>
#endif

#ifdef bt_mac
    #include "mac_bluetooth.h"
#endif

/*****************************************************************************************\
 * Variables																			  *
\*****************************************************************************************/

char commandArg[100];	//JACK command line buffer
fluid_synth_t* synth;	//FluidSynth synthesizer instance
MainWindowImpl *me;		//Window Pointer
int selectedFreqTable;	//selected frequency table

 //array of transpose values
int transposeArray[26] = {0, -12, -11, -10, -9, -8, -7, -6, -5, -4, -3, -2, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};


#ifdef virtualEtar
    Virtual *thisVirGui;
    helpwindow *myHelpWin;
#endif

//console *thisConsole;
//sharewindow *myShareWin;

//for sustain
const int on = 0;
const int off = 1;

//for concert/solo mode
bool concertMode = false;

#ifdef win_smtp
#ifdef synthApp
CCriticalSection* m_pOpenSSLCritSections = NULL;
#endif
#endif

#ifdef windows

#include <tchar.h>

typedef BOOL (WINAPI *LPFN_ISWOW64PROCESS) (HANDLE, PBOOL);

LPFN_ISWOW64PROCESS fnIsWow64Process;

BOOL IsWow64()
{
	BOOL bIsWow64 = FALSE;

	//IsWow64Process is not available on all supported versions of Windows.
	//Use GetModuleHandle to get a handle to the DLL that contains the function
	//and GetProcAddress to get a pointer to the function if available.

	fnIsWow64Process = (LPFN_ISWOW64PROCESS) GetProcAddress(
		GetModuleHandle(TEXT("kernel32")),"IsWow64Process");

	if(NULL != fnIsWow64Process)
	{
		if (!fnIsWow64Process(GetCurrentProcess(),&bIsWow64))
		{
			//handle error
		}
	}
	return bIsWow64;
}
#endif
/*****************************************************************************************\
 * Constructor																			  *
\*****************************************************************************************/
/***************************************************************\
* Name: MainWindowImpl(QWidget*, Qt::WFlags) : QMainWindow		*
* Parameters: QWidget * parent - Parent Widget				    *
*			  Qt::WFlags f - Qt Flags						    *
* Description: The constructor sets up the UI, configures the   *
* application, and begins FluidSynth. On Windows it will start  *
* a Jackd server.											    *
\***************************************************************/

MainWindowImpl::MainWindowImpl( QWidget * parent, Qt::WFlags f) 
    : QMainWindow(parent, f)
{	
    /*************************************************\
    * Setup UI  		                              *
    \*************************************************/
    //set up the UI and provide a pointer
    setupUi(this);
    me = this;

#ifdef virtualEtar
    //new FluidSynth settings structure
    settings = new_fluid_settings();

#ifdef windows
#ifndef windows64
    //Jack Settings
    fluid_settings_setstr(settings, "audio.driver", "jack");
    fluid_settings_setint(settings, "audio.jack.autoconnect", 1);
    fluid_settings_setstr(settings, "midi.driver", "jack");
#else
    //Dsound Settings
    fluid_settings_setstr(settings, "audio.driver", "dsound");
    fluid_settings_setstr(settings, "midi.driver", "winmidi");
#endif

    fluid_settings_setnum(settings, "synth.sample-rate", 44100);
#elif defined linux_app
    //Jack Settings for Linux and Embedded Systems
    fluid_settings_setstr(settings, "audio.driver", "jack");
    fluid_settings_setint(settings, "audio.jack.autoconnect", 1);
    fluid_settings_setstr(settings, "midi.driver", "jack");
    fluid_settings_setnum(settings, "synth.sample-rate", 48000);	// sample rate in Hz
#elif defined macosx
    fluid_settings_setstr(settings, "audio.driver", "coreaudio");
    fluid_settings_setstr(settings, "midi.driver", "coreaudio");
    fluid_settings_setnum(settings, "synth.sample-rate", 48000);
#endif

    //Global Settings
    fluid_settings_setnum(settings, "synth.gain", 2); 			
    fluid_settings_setnum(settings, "audio.periods", 2);			
    fluid_settings_setint(settings, "audio.period-size", 256); 

    //Thread Priority
    fluid_settings_setnum(settings, "audio.realtime-prio", 99); 		
    fluid_settings_setnum(settings, "midi.realtime-prio", 99);

    MainWindowImpl::returnButton2->setVisible(false);
    MainWindowImpl::tuneCloseBtn->setVisible(true);
#else


#ifdef windows
    //Hide CMD Console Initially
    ShowWindow( GetConsoleWindow(), SW_HIDE);
#endif

    //set up default frequency table
    selectedFreqTable = 0;
    getFreqTable(selectedFreqTable, 0);

    //select a scale for quantization
    scaleSelected(0);
    setDefaultSettings(0);
    fillCurOct(0);

#ifndef mini6410
    #ifdef debugTools
        MainWindowImpl::debugToolsBtn->setVisible(true);
    #else
        MainWindowImpl::debugToolsBtn->setVisible(false);
		 MainWindowImpl::consoleBtn->setVisible(true);
    #endif
#endif

#ifdef winmm_lib
    //add MIDI Devices to drop down menu
    updateMidiDevList();
#endif

#ifdef bt_win
    //start_winsock
    start_winsock();
    if (winsockActive() == true) {
       findBtDevices();
    }

	QString primDev = getPrimaryDevice();
	if (primDev.compare("error") != 0 && primDev.compare("") != 0 && primDev.compare(" ") != 0){
		consoleWriteStatus("Primary Device: " + primDev);
		btDevList->setCurrentIndex(btDevList->findText(primDev));
		primaryEtar->setChecked(true);
		connectToBtDevice(primDev);
	} else {
		consoleWriteWarning("No Primary Device Detected");
	}
#elif defined bt_mini
    //findBtDevices();
#elif defined bt_linux
    findBtDevices();
#elif defined bt_mac
    mac_findBtDevices();
#endif

    //set the screen to main menu
    MainWindowImpl::stackedWidget->setCurrentIndex(0);

    //set profile screen to current settings
    MainWindowImpl::profileStacked->setCurrentIndex(0);
    MainWindowImpl::profileSave->setEnabled(false);

#ifndef mini6410
    //disable recording buttons
    MainWindowImpl::recPlayButton->setEnabled(false);
    MainWindowImpl::recPlayStopButton->setEnabled(false);
    MainWindowImpl::recOffButton->setEnabled(false);

    //hide concert mode widgets until activated
    MainWindowImpl::instDevLbl->setVisible(false);
    MainWindowImpl::instDevSelect->setVisible(false);
    MainWindowImpl::tuneDevLbl->setVisible(false);
    MainWindowImpl::tuneDevSelect->setVisible(false);
    MainWindowImpl::setDevLbl->setVisible(false);
    MainWindowImpl::setDevSelect->setVisible(false);
    MainWindowImpl::effDevLbl->setVisible(false);
    MainWindowImpl::effDevSelect->setVisible(false);
    MainWindowImpl::tranDevLbl->setVisible(false);
    MainWindowImpl::tranDevSelect->setVisible(false);
    MainWindowImpl::volDevLbl->setVisible(false);
    MainWindowImpl::volDevSelect->setVisible(false);
    MainWindowImpl::freqDevLbl->setVisible(false);
    MainWindowImpl::freqDevSelect->setVisible(false);
    MainWindowImpl::profDevLbl->setVisible(false);
    MainWindowImpl::profDevSelect->setVisible(false);
    MainWindowImpl::scalDevLbl->setVisible(false);
    MainWindowImpl::scalDevSelect->setVisible(false);
#endif

    //disable effects dials/resets til button is toggled
    MainWindowImpl::chorusDial->setEnabled(false);
    MainWindowImpl::chorusReset->setEnabled(false);
    MainWindowImpl::reverbDial->setEnabled(false);
    MainWindowImpl::reverbReset->setEnabled(false);
    MainWindowImpl::modDial->setEnabled(false);
    MainWindowImpl::modReset->setEnabled(false);

    //disable custom freq table edit until it is selected
    MainWindowImpl::noteEditLbl->setVisible(false);
    MainWindowImpl::octEditLbl->setVisible(false);
    MainWindowImpl::pitchEditLbl->setVisible(false);
    MainWindowImpl::noteEditSelect->setVisible(false);
    MainWindowImpl::octEditSelect->setVisible(false);
    MainWindowImpl::pitchEditSelect->setVisible(false);
    MainWindowImpl::customFreqSaveBtn->setVisible(false);
    MainWindowImpl::customFreqResBtn->setVisible(false);


	//hide vibrato button and vibrato label
	MainWindowImpl::vibratoToggle->setVisible(false);
	MainWindowImpl::vibratoToggleLabel->setVisible(false);

    /*************************************************\
    * Setup Fluidsynth                              *
    \*************************************************/
#ifdef debugMsg
    consoleWriteStatus("Constructor..");
    consoleWriteStatus("Setting up FluidSynth..");
#endif

    //new FluidSynth settings structure
    settings = new_fluid_settings();

#ifdef windows	
    #ifdef useJack
		//set up Jackd server for use
	
		//check if the system that is running on, is 64 bit, use (x86) folder instead. 
		if(IsWow64()){
			//sprintf(commandArg, "cd \"C:\\Program Files (x86)\\Jack\" & start /B jackd.exe -s -R -S -d portaudio -d \"ASIO::ASIO4ALL v2\"");
			WinExec("\"C:\\Program Files (x86)\\Jack\\jackd.exe\" -s -R -S -d portaudio -d \"ASIO::ASIO4ALL v2\"", SW_HIDE); //to hide the command window, instead of system( ) function
		}
		else{
			//sprintf(commandArg, "cd \"C:\\Program Files\\Jack\" & start /B jackd.exe -s -R -S -d portaudio -d \"ASIO::ASIO4ALL v2\"");
			
			WinExec("\"C:\\Program Files\\Jack\\jackd.exe\" -s -R -S -d portaudio -d \"ASIO::ASIO4ALL v2\"", SW_HIDE); 
		}
        
		//system(commandArg); //replaced with WinExec
        
        
		






#ifdef debugMsg
        consoleWriteStatus("Jackd..");
#endif
        //allow the Jackd server time to set up internally
        Sleep(1000);

        //Jack Settings
        fluid_settings_setstr(settings, "audio.driver", "jack");
        fluid_settings_setint(settings, "audio.jack.autoconnect", 1);
        fluid_settings_setstr(settings, "midi.driver", "jack");

        #ifdef debugMsg
            consoleWriteStatus("JACK Setup Success");
        #endif

    #else
        fluid_settings_setstr(settings, "audio.driver", "dsound");
        fluid_settings_setstr(settings, "midi.driver", "winmidi");

        #ifdef debugMsg
            consoleWriteStatus("DSound Setup Success");
        #endif
    #endif

	fluid_settings_setint(settings, "synth.polyphony", 8);
    fluid_settings_setnum(settings, "synth.sample-rate", 44100);	// sample rate in Hz
#elif defined macosx
    fluid_settings_setstr(settings, "audio.driver", "coreaudio");
    fluid_settings_setnum(settings, "synth.sample-rate", 44100);	// sample rate in Hz
#elif defined mini6410

	#ifdef useJack
		//Jack Settings for Linux and Embedded Systems
		fluid_settings_setstr(settings, "audio.driver", "jack");
		fluid_settings_setint(settings, "audio.jack.autoconnect", 1);
	#else
		fluid_settings_setstr(settings, "audio.driver", "alsa");
		fluid_settings_setstr(settings, "audio.alsa.device ", "hw:0");
	#endif

	fluid_settings_setint(settings, "synth.parallel-render", 0);
    fluid_settings_setint(settings, "synth.polyphony", 2);
    fluid_settings_setnum(settings, "synth.sample-rate", 44100);
#else
    //Jack Settings for Linux and Embedded Systems
    fluid_settings_setstr(settings, "audio.driver", "jack");
    fluid_settings_setint(settings, "audio.jack.autoconnect", 1);
    fluid_settings_setstr(settings, "midi.driver", "jack");
    fluid_settings_setnum(settings, "synth.sample-rate", 44100);	// sample rate in Hz
#endif

    //Global Settings
    
    fluid_settings_setnum(settings, "synth.gain", 2);
    fluid_settings_setnum(settings, "audio.periods", 2);
    fluid_settings_setint(settings, "audio.period-size", 512);

    //Thread Priority
    //fluid_settings_setnum(settings, "audio.realtime-prio", 99);
    //fluid_settings_setnum(settings, "midi.realtime-prio", 99);

    #ifdef debugMsg
        consoleWriteStatus("FluidSynth Settings Configured");
    #endif

    synth = new_fluid_synth(settings);      			// Make the synthesizer
    #ifdef debugMsg
        consoleWriteStatus("FluidSynth Synth Instance Success");
    #endif

    adriver = new_fluid_audio_driver(settings, synth);  // Setup the audio driver
    #ifdef debugMsg
        consoleWriteStatus("FluidSynth Audio Driver Success");
    #endif

    //load a SoundFont & store SoundFont instance
    #ifdef windows
        sfont_id = fluid_synth_sfload(synth, ".//soundfonts/setar.sf2", 1);
        //sfont_id = fluid_synth_sfload(synth, ".//soundfonts/TimGM6mb.sf2", 1);
    #elif defined ubuntu
        sfont_id = fluid_synth_sfload(synth, "/usr/share/libfluidqt/Data/soundfonts/TimGM6mb.sf2", 1);
    #elif defined macosx
        //sfont_id = fluid_synth_sfload(synth, "../Resources/soundfonts/TimGM6mb.sf2", 1);
        sfont_id = fluid_synth_sfload(synth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
    #else
        sfont_id = fluid_synth_sfload(synth, "/home/balute/soundfonts/TimGM6mb.sf2", 1);
    #endif

    currSoundFont = fluid_synth_get_sfont_by_id(synth, sfont_id);

    #ifdef debugMsg
        consoleWriteStatus("FluidSynth SoundFont Loaded");
    #endif

    //Turn Sustain On
    for (int x = 0; x < 4; x++){
        fluid_synth_cc(synth, x, 0x40, 0x7F);
    }
    susLbl->setText("Sustain Pedal: On");

#ifndef mini6410
    //Start Synthesizers
    startMetroSynth();
    startPlayerSynth();
    startPatternSynth();
    startRecordSynth();

    //Set Volumes
    changeMetroVolume(5);
    changePlayerVolume(5);
    changePatternVolume(5);
    changePlaybackVolume(5);
#endif

    //set MIDI Volume
    changeVolume(5,0);

#ifdef sequencer
    startSequencerSynth();
    changeSeqVolume(5);
#endif

#ifdef debugMsg
    consoleWriteStatus("Fluidsynth Setup Success");
#endif

#ifdef win_smtp
    //Standard OpenSSL initialization
    SSL_load_error_strings();
    SSL_library_init();

    //Setup SSL to work correctly in a multithreaded environment
    ASSERT(m_pOpenSSLCritSections == NULL);
    m_pOpenSSLCritSections = new CCriticalSection[CRYPTO_num_locks()];

    #ifdef debugMsg
        if (m_pOpenSSLCritSections == NULL)
        {
            consoleWriteStatus("Failed to create SSL critical sections required for OpenSSL");
        } else {
            consoleWriteStatus("Created SSL critical sections");
        }
    #endif
#endif

#ifdef virtualEtar
    #ifdef windows
        thisVirGui = new Virtual(0, Qt::MSWindowsFixedSizeDialogHint);
    #else
        thisVirGui = new Virtual(0, 0);
    #endif

        thisVirGui->setGeometry(4,25,978,380);

    #ifdef windows
        myHelpWin = new helpwindow(0, Qt::MSWindowsFixedSizeDialogHint);
    #else
        myHelpWin = new helpwindow(0, 0);
        myHelpWin->setMaximumSize(437, 651);
        myHelpWin->setMinimumSize(437, 651);
    #endif
#endif

    /*************************************************\
    * Setup USB		      			 *
    \*************************************************/

    //If not Windows, connect to eTar automatically
    #ifndef windows
        consoleWriteStatus("Ready for USB Connection..");
        //setupUsb();
    #else
        consoleWriteStatus("Please connect a device");
    #endif
#endif

    noteEditSelect->setCurrentIndex(0);
}

/****************************************************************************************\
* Functions							     											     *
\****************************************************************************************/
/***************************************************************\
* Name: getActiveSynth()										*
* Parameters: N/A											    *
* Description: This function will return the FluidSynth			*
* synthesizer to allow access to it elsewhere.					*
\***************************************************************/
fluid_synth_t* getActiveSynth(){
    return synth;
}

/***************************************************************\
* Name: getWindowPointer()										*
* Parameters: N/A											    *
* Description: This function will return the pointer to the		*
* MainWindowImpl class to allow access to it elsewhere.			*
\***************************************************************/
MainWindowImpl* getWindowPointer() {
    return me;
}

/***************************************************************\
* Name: reconnectPressed()										*
* Parameters: N/A											    *
* Description: This function will attempt to reconnect to the	*
* last connected device.										*
\***************************************************************/
void MainWindowImpl::reconnectPressed(){
#ifdef ubuntu
    system("sudo unclaim /dev/etar");
    //setupUsb();
#elif defined windows
    //do windows stuff
#else
    /*
	device++;
	sprintf(unclaimPath, "sudo unclaim /dev/bus/usb/001/00%c", device);
	cout << unclaimPath;
	system(unclaimPath);
	setupUsb();
        */
#endif
}


/****************************************************************************************\
* Process command from eTAr			     									     *
\****************************************************************************************/
//quit button
void MainWindowImpl::processCommandFromEtar(unsigned char commandNum, unsigned char commandVal , int eNum)
{
    switch (commandNum) {
            //change instrument on midi synth chip
        case INSTRUMENT_CMD:

			switch(commandVal)
			{
				case 7: //viola 
					changeAppSynthProgram(41 , eNum);
					changeEtarSynthProgram(41 , eNum);
					break;
				case 22: //sitar 
					changeAppSynthProgram(104 , eNum);
					changeEtarSynthProgram(104 , eNum);
					break;
				case 24: //koto 
					changeAppSynthProgram(107 , eNum);
					changeEtarSynthProgram(107 , eNum);
					break;
			}

            //change tuning on pic
        case TUNING_CMD:
			doTuning(commandVal , eNum);
            break;

            //enable/disable quarter tones
        case QUARTERTONE_CMD:
			doQuarterToneToggle(eNum);
            break;

            //add a transpose value
        case TRANSPOSE_CMD:
			doTranspose( transposeArray[commandVal] , eNum ); //commandVal is a fret number coming from eTar. it is mapped to a transpose value using the array
            break;

            //change volume on midi synth chip
        case VOLUME_CMD:
			changeVolume(commandVal , eNum);
            break;

            //enable/disable tapping
        case TAPPING_CMD:
			doTappingToggle(eNum);
            break;

        case PERCUSSION_CMD:
			doPercussionToggle(eNum);
            break;

            //toggle between left/right hand orientation
        case LEFTHAND_CMD:
			doLeftHandToggle(eNum);
            break;

            //enable/disable vibrato
        case VIBRATO_CMD:
            
            //vibratoEnabled = !vibratoEnabled ;
            //make sure vibrato factor wont exceed 10
            if(commandVal > 10)
                commandVal = 10;
			changeVibrato(commandVal , eNum);          
            break;

		//toggle sustain pedal
		case SUSTAIN_CMD:
			doSustainToggle(eNum);
			break;
           
            //enable/disable chord mode
        case CHORD_CMD:
			doChordModeToggle(eNum);
            break;

         //enable/disable resonate mode
        case RESONATE_CMD:                   //just on eTar
            break;

        case BATTERY_ALARM_SENSITIVITY_CMD: //just on eTar
        break;

        case TAP_WITHOUT_STRUM_CMD:
			doTapWithoutStrumToggle(eNum);
        break;

        case PITCH_SYSTEM_CMD:
            if(commandVal >= CUSTOM_PITCH)
                commandVal = 0;
			doSelectFreqTable( commandVal , eNum);
			
        break;
        case BATTERY_MONITOR_CMD: //just on eTar
            break;

    }


	
}


/***************************************************************\
* Name: sendMessageToEtar(unsigned char, unsigned char)			*
* Parameters: unsigned char commandByte - the command byte		*
* unsigned char dataByte - the data byte						*
* Description: This function will attempt to send the provided	*
* data over an active USB connection.							*
\***************************************************************/
void sendMessageToEtar(unsigned char usbCommand, unsigned char btCommand, unsigned char dataByte, int btDevNum){
#ifdef libusb
    if (isLibusbConnected() == true) {
        sendLibusbData(dataByte, usbCommand);
    }
#endif

#ifdef winmm_lib
    if (midiOutConnected() == true) {
        sendWinmmData(usbCommand, dataByte);
    }
#endif

#ifdef bt_win
    if (btConnected(btDevNum) == true) {
        sendBtData(btCommand, dataByte, btDevNum);
    }
#endif

#ifdef bt_linux
    if (btLinuxConnected() == true) {
        sendBtLinuxData(btCommand, dataByte);
    }
#endif

#ifdef bt_mac
    if (btMacConnected(btDevNum) == true){
        mac_sendBtData(btCommand, dataByte, btDevNum);
    }
#endif
}

#ifdef mini6410
/****************************************************************************************\
* Mini6410 Connect				     									     *
\****************************************************************************************/
/***************************************************************\
* Name: etarConnect()											*
* Parameters: N/A											    *
* Description: When the Connect button is pressed on the		*
* Mini6410, this function will be called and the device will	*
* attempt to connect to the eTar with a defined PID & VID		*
\***************************************************************/
void MainWindowImpl::etarConnect(){
    if (isLibusbConnected() == false) {
        setupUsb();
        sustain(off, 0);
        sustain(on, 0);
    } else if (isLibusbConnected() == true) {
        cout << "eTar already connected\n";
    }
}

/***************************************************************\
* Name: etarDisconnect()										*
* Parameters: N/A											    *
* Description: When the Disconnect button is pressed on the		*
* Mini6410, this function will be called and the device will	*
* attempt to Disconnect to currently connected eTar				*
\***************************************************************/
void MainWindowImpl::etarDisconnect(){
    int closeLibusbRet;
    if (isLibusbConnected() == true){
        closeLibusbRet = closeLibusb();
        if (closeLibusbRet == 0){
            cout << "LibUSB Closed Successfuly.\n";
        } else {
            cout << "LibUSB did not close properly.\n";
        }
    } else if (isLibusbConnected() == false) {
        cout << "Nothing to disconnect.\n";
    }
}
#endif

/*****************************************************************************************\
 * Vector Functions																	   	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void newVectorElement								    *
* Parameters: N/A												*
* Description: This function will call a series of functions	*
* that increase the number of elements in every vector used by	*
* the application by 1. If a default value is needed, append()	*
* is used.														*
\***************************************************************/
void newVectorElement(){
    newEffectVectorElement();
    newFreqVectorElement();
    newScaleVectorElement();
    newSettingVectorElement();
    newSfVectorElement();
    newSustainVectorElement();
    newTransposeVectorElement();
    newTuningVectorElement();
    newVolumeVectorElement();
#ifdef bt_mac
    macBtNewVectorElement();
    macBtClassNewVectorElement();
    
#endif

#ifndef mini6410
    newRecVectorElement();
    newBtVectorElement();
#endif
}

/***************************************************************\
* Name: void delVectorElement								    *
* Parameters: int vPos - vector position						*
* Description: This function will delete the element at position*
* vPos in every vector used by the application.					*
\***************************************************************/
void delVectorElement(int vPos){
    delEffectVectorElement(vPos);
    delFreqVectorElement(vPos);
    delScaleVectorElement(vPos);
    delSettingVectorElement(vPos);
    delSfVectorElement(vPos);
    delSustainVectorElement(vPos);
    delTransposeVectorElement(vPos);
    delTuningVectorElement(vPos);
    delVolumeVectorElement(vPos);
#ifdef bt_mac
    macBtDelVectorElement(vPos);
    macBtClassDelVectorElement(vPos);
#endif

#ifndef mini6410
    delBtVectorElement(vPos);
    delRecVectorElement(vPos);
#endif
}

/***************************************************************\
* Name:	void delVector									    *
* Parameters: N/A												*
* Description: This function will clear all vectors used in		*
* the application and release all memory used by them.			*
\***************************************************************/
void delVector(){
    delEffectVector();
    delFreqVector();
    delScaleVector();
    delSettingVector();
    delSfVector();
    delSustainVector();
    delTransposeVector();
    delTuningVector();
    delVolumeVector();
#ifdef bt_mac
    macBtDelVector();
    macBtClassDelVector();
#endif

#ifndef mini6410
    delBtVector();
    delRecVector();
#endif
}

/****************************************************************************************\
* Quit & Destructor Functions				     									     *
\****************************************************************************************/
//quit button
void MainWindowImpl::quitButtonPressed()
{
	//thisConsole = getConsolePointer();
	//thisConsole->close();
    this->close();
}






MainWindowImpl::~MainWindowImpl()
{
    //thisConsole = getConsolePointer();
    #ifdef virtualEtar
        //endMetroSynth();
        //delete_fluid_settings(settings);
        //virMetroClose();
    #else

        #ifdef debugMsg
            consoleWriteStatus("MainWindowImpl Destructor");
        #endif

        #ifdef useJack
            system("cd \"C:\\Windows\\system32\" & taskkill.exe /F /IM jackd.exe");
        #endif

        #ifdef libusb
            closeLibusb();
        #elif defined winmm_lib
            closeWinmm();
        #endif

        #ifdef bt_win
            closeBt();
        #endif

        #ifndef mini6410
            endMetroSynth();		//delete metronome synthesizer and audio driver
            endPlayerSynth();		//delete player synthesizer and audio driver
            endRecordSynth();		//delete record playback synth and audio driver

        #ifdef sequencer
            endSequencerSynth();	//delete sequencer synthesizer and audio driver
        #endif
    #endif

    delVector();

    delete_fluid_audio_driver(adriver);  			//  \ Deletes all the objects we created
    delete_fluid_synth(synth);           			//  / and frees their memory
    delete_fluid_settings(settings);

#endif
}
