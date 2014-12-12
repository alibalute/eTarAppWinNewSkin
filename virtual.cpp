#include "StdAfx.h"
#include "virtual.h"
#include "chordbox.h"

#include "virtualscales.h"
#include "mainwindowimpl.h"
#include "metronome.h"
#include "freqtable.h"
#include "playback.h"
#include "recording.h"
#include "helpwindow.h"
#include "chordlegend.h"

#ifdef windows
    #include "sharewindow.h"
#endif

#ifdef win_smtp
    #include "OpenSSLMfc.h"
#endif

/****************************************************************************************\
* Virtual Variables					  													 *
\****************************************************************************************/
Virtual *myVirGui;
bool isWindowOpen = false;



bool virSustain;
char virCommandArg[100];	//JACK command line buffer

#ifdef virtualEtar
#ifdef windows
	bool winsockActivated;
	WSADATA		WSAData = {0};
#endif
#endif

fluid_synth_t* virtualSynth;
fluid_settings_t* virtualSettings;
fluid_audio_driver_t* virtualDriver;

MainWindowImpl *virtualMe;
MainWindowImpl *myMetroWin;

freqbox *myFreqBox;
chordbox *myChordBox;
chordlegend *myChordLegend;

#ifdef virtualEtar
    sharewindow *myShareWindow;
#endif

QTimer *virTimer;

#ifdef windows
#ifdef virtualEtar
CCriticalSection* m_pOpenSSLCritSections = NULL;
#endif
#endif

/****************************************************************************************\
* Virtual Constructor & Destructor & Paint Event										 *
\****************************************************************************************/
//Constructor
Virtual::Virtual(QWidget *parent, Qt::WFlags f)
    : QWidget(parent, f)
{
    setupUi(this);
    myVirGui = this;
   // isWindowOpen = true;

#ifdef virtualEtar

#ifdef macosx
    char macSavePath[1000];
    char* envHome = getenv("HOME");
    strcpy(macSavePath, envHome);
    strcat(macSavePath, "/Documents/vTar MIDI");
    mkdir(macSavePath, S_IRWXU | S_IRWXG | S_IROTH | S_IXOTH);
#endif

    //set up fluidsynth for virtual etar
    virtualSettings = new_fluid_settings();
#ifdef windows
#ifndef windows64
    sprintf(virCommandArg, "cd \"C:\\Program Files\\Jack\" & start /B jackd.exe -R -S -d portaudio -d \"ASIO::ASIO4ALL v2\"");
    system(virCommandArg);
    //cout << "Jackd..\n";
    //allow the Jackd server time to set up internally
    Sleep(1000);

    //Jack Settings
    fluid_settings_setstr(virtualSettings, "audio.driver", "jack");
    fluid_settings_setint(virtualSettings, "audio.jack.autoconnect", 1);
    fluid_settings_setstr(virtualSettings, "midi.driver", "jack");
    //cout << "jack success\n";
#else
    //Dsound Settings
    fluid_settings_setstr(virtualSettings, "audio.driver", "dsound");
    fluid_settings_setstr(virtualSettings, "midi.driver", "winmidi");
    //cout << "dsound success\n";
#endif

    // sample rate in Hz
    fluid_settings_setnum(virtualSettings, "synth.sample-rate", 48000);
    //cout << "sample rate success\n";
#elif defined linux_app
    //Jack Settings for Linux and Embedded Systems
    fluid_settings_setstr(virtualSettings, "audio.driver", "jack");
    fluid_settings_setint(virtualSettings, "audio.jack.autoconnect", 1);
    fluid_settings_setstr(virtualSettings, "midi.driver", "jack");
    fluid_settings_setnum(virtualSettings, "synth.sample-rate", 48000);	// sample rate in Hz
#elif defined macosx
    fluid_settings_setstr(virtualSettings, "audio.driver", "coreaudio");
    fluid_settings_setstr(virtualSettings, "midi.driver", "coreaudio");
    fluid_settings_setnum(virtualSettings, "synth.sample-rate", 48000);
#endif

    //Global Settings
    fluid_settings_setnum(virtualSettings, "synth.gain", 2);
    fluid_settings_setnum(virtualSettings, "audio.periods", 2);
    fluid_settings_setint(virtualSettings, "audio.period-size", 256);

    //Thread Priority
    fluid_settings_setnum(virtualSettings, "audio.realtime-prio", 99);
    fluid_settings_setnum(virtualSettings, "midi.realtime-prio", 99);

    virtualSynth = new_fluid_synth(virtualSettings);
    virtualDriver = new_fluid_audio_driver(virtualSettings, virtualSynth);

#ifdef windows
    virSfontId = fluid_synth_sfload(virtualSynth, ".//soundfonts//TimGM6mb.sf2", 1);
#elif defined ubuntu_dev
    virSfontId = fluid_synth_sfload(virtualSynth, "./soundfonts/TimGM6mb.sf2", 1);
#elif defined ubuntu
    #ifdef freeVersion
        virSfontId = fluid_synth_sfload(virtualSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
    #else
        virSfontId = fluid_synth_sfload(virtualSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
    #endif
#elif defined macosx
    #ifdef freeVersion
        virSfontId = fluid_synth_sfload(virtualSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
    #else
        virSfontId = fluid_synth_sfload(virtualSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
    #endif
#else
    virSfontId = fluid_synth_sfload(virtualSynth, "./soundfonts/TimGM6mb.sf2", 1);
#endif

    //turn sustain on
    setVirtualSustain(false);

    //set frequency table, scale, scale highlighting and note labels
    getFreqTable(0);
    virScaleSelected(0);
    highlightScale();
    setNoteLabels();

    //if on unbuntu, set max/min size so its unresizable
#ifndef windows
    myVirGui->setMaximumSize(978, 461);
    myVirGui->setMinimumSize(978, 461);
#endif

    //open MainWindowImpl but don't show window
#ifdef windows
    virtualMe = new MainWindowImpl(0, Qt::MSWindowsFixedSizeDialogHint | Qt::CustomizeWindowHint);
#else
    virtualMe = new MainWindowImpl(0, Qt::CustomizeWindowHint);
    virtualMe->setMaximumSize(474, 323);
    virtualMe->setMinimumSize(474, 323);
#endif

    for (int volChan = 0; volChan < 16; volChan++){
        fluid_synth_cc(virtualSynth, volChan, 0x07, 120);
    }

    //Start Metronome synth and set volume
    virtualMe->startMetroSynth();
    changeMetroVolume(10);

    //Start MIDI Player synth and set volume
    virtualMe->startPlayerSynth();
    changePlayerVolume(5);

    //Start Record Playback and set volume
    virtualMe->startRecordSynth();
    changePlaybackVolume(5);

    //Open Chordbox window and set position, but don't show it
#ifdef windows
    myChordBox = new chordbox(0, Qt::MSWindowsFixedSizeDialogHint | Qt::CustomizeWindowHint | Qt::WindowMinMaxButtonsHint);
    myChordBox->setGeometry(4,307,550,429);
#else
    myChordBox = new chordbox(0, Qt::CustomizeWindowHint | Qt::WindowMinMaxButtonsHint);
    myChordBox->setGeometry(4,407,550,429);
    myChordBox->setMaximumSize(550, 429);
    myChordBox->setMinimumSize(550, 429);
#endif

    //Open FreqBox window, but don't show it
    myFreqBox = new freqbox(0, Qt::CustomizeWindowHint | Qt::FramelessWindowHint);
    myFreqBox->setMaximumSize(80, 120);
    myFreqBox->setMinimumSize(80, 120);

    //Open chord legend but dont show it
#ifdef windows
    myChordLegend = new chordlegend(0, Qt::MSWindowsFixedSizeDialogHint | Qt::CustomizeWindowHint | Qt::WindowMinMaxButtonsHint);
#else
    myChordLegend = new chordlegend(0, Qt::CustomizeWindowHint | Qt::WindowMinMaxButtonsHint);
    myChordLegend->setMaximumSize(206, 295);
    myChordLegend->setMinimumSize(206, 295);
#endif

    //Open share window, but dont show it
#ifdef windows
    myShareWindow = new sharewindow(0, Qt::MSWindowsFixedSizeDialogHint | Qt::CustomizeWindowHint | Qt::WindowMinMaxButtonsHint);
#else
    myShareWindow = new sharewindow(0, Qt::CustomizeWindowHint | Qt::WindowMinMaxButtonsHint);
    myShareWindow->setMaximumSize(380, 290);
    myShareWindow->setMinimumSize(380, 290);
#endif

    //Begin Wheel Pitch Bend Timer with 100ms timer delay
    virTimer = new QTimer(this);
    connect(virTimer, SIGNAL(timeout()), this, SLOT(handleTimerEvent()));
    virTimer->start(100);

#ifdef windows
    //Standard OpenSSL initialization
    SSL_load_error_strings();
    SSL_library_init();

    //Setup SSL to work correctly in a multithreaded environment
    ASSERT(m_pOpenSSLCritSections == NULL);
    m_pOpenSSLCritSections = new CCriticalSection[CRYPTO_num_locks()];
    if (m_pOpenSSLCritSections == NULL)
    {
        cout << "Failed to create SSL critical sections required for OpenSSL\n";
    } else {
        cout << "Created SSL critical sections.\n";
    }
#endif

#else
	virtualMe = getWindowPointer();
    virtualSynth = new_fluid_synth(virtualMe->settings);
    virtualDriver = new_fluid_audio_driver(virtualMe->settings, virtualSynth);

	#ifdef windows
		virSfontId = fluid_synth_sfload(virtualSynth, ".//soundfonts//TimGM6mb.sf2", 1);
	#elif defined ubuntu_dev
		virSfontId = fluid_synth_sfload(virtualSynth, "./soundfonts/TimGM6mb.sf2", 1);
	#elif defined ubuntu
		#ifdef freeVersion
			virSfontId = fluid_synth_sfload(virtualSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
		#else
			virSfontId = fluid_synth_sfload(virtualSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#elif defined macosx
		#ifdef freeVersion
			virSfontId = fluid_synth_sfload(virtualSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#else
			virSfontId = fluid_synth_sfload(virtualSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#else
		virSfontId = fluid_synth_sfload(virtualSynth, "./soundfonts/TimGM6mb.sf2", 1);
	#endif

    //turn sustain on
	setVirtualSustain(false);
	virScaleSelected(0);
	myVirGui->highlightScale();
	myVirGui->setNoteLabels();

	#ifdef windows
		myChordBox = new chordbox(0, Qt::MSWindowsFixedSizeDialogHint | Qt::CustomizeWindowHint | Qt::WindowMinMaxButtonsHint);
		myChordBox->setGeometry(4,307,550,429);
	#else
		myChordBox = new chordbox(0, Qt::CustomizeWindowHint | Qt::WindowMinMaxButtonsHint);
		myChordBox->setGeometry(4,407,550,429);
		myChordBox->setMaximumSize(550, 429);
		myChordBox->setMinimumSize(550, 429);
	#endif
		//Open FreqBox window, but don't show it
		myFreqBox = new freqbox(0, Qt::CustomizeWindowHint | Qt::FramelessWindowHint);
		myFreqBox->setMaximumSize(80, 120);
		myFreqBox->setMinimumSize(80, 120);
		//Open chord legend but dont show it
	#ifdef windows
		myChordLegend = new chordlegend(0, Qt::MSWindowsFixedSizeDialogHint | Qt::CustomizeWindowHint | Qt::WindowMinMaxButtonsHint);
	#else
		myChordLegend = new chordlegend(0, Qt::CustomizeWindowHint | Qt::WindowMinMaxButtonsHint);
		myChordLegend->setMaximumSize(206, 295);
		myChordLegend->setMinimumSize(206, 295);
	#endif

    /*
		//Open share window, but dont show it
	#ifdef windows
		myShareWindow = new sharewindow(0, Qt::MSWindowsFixedSizeDialogHint | Qt::CustomizeWindowHint | Qt::WindowMinMaxButtonsHint);
	#else
		myShareWindow = new sharewindow(0, Qt::CustomizeWindowHint | Qt::WindowMinMaxButtonsHint);
		myShareWindow->setMaximumSize(380, 290);
		myShareWindow->setMinimumSize(380, 290);
	#endif
    */
		//Begin Wheel Pitch Bend Timer with 100ms timer delay
		virTimer = new QTimer(this);
		connect(virTimer, SIGNAL(timeout()), this, SLOT(handleTimerEvent()));
		virTimer->start(100);

#endif
}

//Destructor
Virtual::~Virtual()
{
#ifdef virtualEtar
    //cout << "Virutal destructor.\n";
    isWindowOpen = false;

    myChordBox->close();
    myFreqBox->close();
    myChordLegend->close();
    virtualMe->close();

    virtualMe->endMetroSynth();
    virtualMe->endPlayerSynth();
    virtualMe->endRecordSynth();

    //free memory used by fluidsynth
    delete_fluid_audio_driver(virtualDriver);
    delete_fluid_synth(virtualSynth);
    delete_fluid_settings(virtualSettings);

	#ifdef windows
	#ifndef windows64
		system("cd \"C:\\Windows\\system32\" & taskkill.exe /F /IM jackd.exe");
	#endif
	#endif
#else
	cout << "Destructor\n";
	isWindowOpen = false;
#endif
}

//Reimplemented paintEvent
void Virtual::paintEvent(QPaintEvent *){
    QStyleOption opt;
    opt.init(this);
    QPainter p(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);
}

void Virtual::closeEvent(QCloseEvent *event){
	cout << "Close Event\n";
	isWindowOpen = false;
	event->accept();
}

/****************************************************************************************\
* Virtual Functions					  													 *
\****************************************************************************************/
/***************************************************************\
* Name: void virFreqTableSelect(int)							*
* Parameters: int virFreqIndex - index from freq drop down		*
* Description: When the user selects a frequency table from the	*
* drop down menu on the virtual GUI, this function is called and*
* passed the index value, which passes it to the getFreqTable() *
* function that actually sets the current frequency table.		*
\***************************************************************/
void Virtual::virFreqTableSelect(int virFreqIndex){
    if (virFreqIndex != 2){
//        virFreqSaveBtn->setEnabled(false);
//        virFreqResetBtn->setEnabled(false);
        getFreqTable(virFreqIndex, 0);
    } else {
#ifdef freeVersion
        virFreqSaveBtn->setEnabled(false);
        virFreqResetBtn->setEnabled(false);
        QMessageBox::information(0, "Requires Paid Version", "This feature is not included in the free version of the vTar");
        virFreqBox->setCurrentIndex(0);
#else
//        virFreqSaveBtn->setEnabled(true);
//        virFreqResetBtn->setEnabled(true);
        getFreqTable(virFreqIndex, 0);
#endif
    }


}

/***************************************************************\
* Name: void openVirtualDevice()								*
* Parameters: N/A												*
* Description: When this function is called it will open the	*
* virtual eTar from the MainWindowImpl window. Not used with	*
* standalone virtual eTar. Used to allow the virtual eTar to be	*
* opened with a button.											*
\***************************************************************/
void MainWindowImpl::openVirtualDevice(){
    if (isWindowOpen == false){
		isWindowOpen = true;
        myVirGui->show();
    } else {
#ifdef withConsole
        cout << "Window already open.\n";
#endif
    }
}

/***************************************************************\
* Name: void virShowHelp()										*
* Parameters: N/A												*
* Description: When this function is called it will open the	*
* help menu for the Virtual eTar, and hide the					*
* "Do not show anymore" checkbox.								*
\***************************************************************/
void Virtual::virShowHelp(){
    helpwindow *virHelpWin = getHelpPointer();
    virHelpWin->doNotView->setChecked(false);
    virHelpWin->doNotView->setVisible(false);
    virHelpWin->show();
}

void Virtual::virWhatsThis(){
    if (QWhatsThis::inWhatsThisMode() == false){
        QWhatsThis::enterWhatsThisMode();
    } else {
        QWhatsThis::leaveWhatsThisMode();
    }
}
/****************************************************************************************\
* Pointer Return Functions					  											 *
\****************************************************************************************/
/***************************************************************\
* Name: Virtual *getVirtualPointer()							*
* Parameters: N/A												*
* Description: When this function is called it will check if the*
* virtual eTar GUI is open, and if it is, it will return a		*
* pointer to the window.										*
\***************************************************************/
Virtual *getVirtualPointer(){
	return myVirGui;
}

/***************************************************************\
* Name: freqbox *getFreqBoxPtr()								*
* Parameters: N/A												*
* Description: This function returns a pointer to the freqbox	*
* window														*
\***************************************************************/
freqbox *getFreqBoxPtr(){
    return myFreqBox;
}

/***************************************************************\
* Name: MainWindowImpl *getMetronomePointer()					*
* Parameters: N/A												*
* Description: This function returns a pointer to the			*
* metronome, tuning and MIDI player window.						*
\***************************************************************/
MainWindowImpl *getMetronomePointer(){
    return virtualMe;
}

/***************************************************************\
* Name: fluid_synth_t* getVirtualSynth()						*
* Parameters: N/A												*
* Description: This function returns a pointer to the FluidSynth*
* synthesizer instance used by the Virtual eTar.				*
\***************************************************************/
fluid_synth_t* getVirtualSynth(){
    return virtualSynth;
}

/***************************************************************\
* Name: QTimer *getTimerPointer()								*
* Parameters: N/A												*
* Description: This function returns a pointer to the QTimer	*
* instance used by the mouse wheel pitch bend functions.		*
\***************************************************************/
QTimer *getTimerPointer(){
    return virTimer;
}

#ifdef windows
	#ifdef virtualEtar
	void start_winsock(){
		ULONG 		ulRetCode = 0;
		//start Winsock 2
		ulRetCode = WSAStartup(MAKEWORD(2, 2), &WSAData);
		if ( ulRetCode != 0) {
			cout << "Unable to initialize Winsock version 2.2\n";
			winsockActivated = false;
		} else if (ulRetCode == 0) {  // "zero" per SDK
			cout << "Winsock v2.2 Initialized.\n";
			winsockActivated = true;
		}
	}
	#endif
#endif


