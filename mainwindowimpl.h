#ifndef MAINWINDOWIMPL_H
#define MAINWINDOWIMPL_H

/*************************************************\
 * My Includes                                   *
\*************************************************/
#include "config.h"

#include <QMainWindow>
#include "build/ui_mainwindow.h"

/*************************************************\
 * Structures	                                 *
\*************************************************/

typedef struct STARTSTOP
{
    int socketNum;			//Socket Number - Device ID - Array Position
    unsigned long objectId;
    bool end;				//End BG Thread Flag
#ifdef bt_win
    SOCKET mySocket;		//SOCKET to use for device specified by ID
#endif
    QString deviceName;		//Physical Name of BT Device
}START_STOP;

/*************************************************\
 * Class Definition                              *
\*************************************************/

class MainWindowImpl : public QMainWindow, public Ui::MainWindow 
{
    Q_OBJECT

public:

    MainWindowImpl( QWidget * parent = 0, Qt::WFlags f = 0 );
    ~MainWindowImpl();

    fluid_settings_t* settings;
    fluid_sfont_t* currSoundFont;
    fluid_audio_driver_t* adriver;
    
    int sfont_id, play_sfont_id;

    //sharing
    void shaUpdateFriendList();

    void shaUpdateUserInfo();
    void shaCheckUserInfo();

    void shaUpdateGroupList();
    int shaGetGroupLength();
    QString shaGetGroupNameAt(int);
    QString shaGetEmailFor(QString);

    QString shaGetFriendEmail();
    QString shaGetFriendName();
    QString shaGetFromName();
    QString shaGetFromEmail();
    QString shaGetMessageBody();

#ifdef smtp_en
    void shaSetAttachment(QString);
    void shaUpdateFileList();
#endif

    bool shaIsListGroups();

    bool shaIsFriendListEmpty();
    bool shaIsGroupListEmpty();

    void shaDeleteFriendFromGroups(QString);
    void shaEditFriendInGroups(QString, QString);

public slots:
    //window function
#ifndef mini6410
    void openVirtualDevice();
#endif
    void closeTuneWindow();

	//fluidsynth
	//void setupFluidsynth();
	//void cleanUP();
    //icons
    void returnToMain();
    void returnToTools();
    void quitButtonPressed();
    void instrumentIconPressed();
    void tuneIconPressed();
    void settingsIconPressed();
    void freqIconPressed();
    void toolsIconPressed();
    void effectsIconPressed();
    void scaleIconPressed();
    void recordIconPressed();
    void transposeIconPressed();
    void volumeIconPressed();
    void connectIconPressed();
    void metronomeIconPressed();
    void playerIconPressed();
    void profileIconPressed();
    void nextPageIconPressed();
    void sharingIconPressed();
    void calibIconPressed();
    void patternIconPressed();

    void returnToSettings();
    void nextSettingsPage();

#ifdef mini6410
    void btConnectPage();
    void usbConnectPage();
#endif

    //console window
    void consoleIconPressed();
    void consoleNoteOnEvent(unsigned int eNoteNum, unsigned int eVelocity, unsigned int eChannel);
    void consoleNoteOffEvent(unsigned int eNoteNum, unsigned int eChannel);
    void consolePitchBendEvent(unsigned int eNoteNum, unsigned int eChannel, unsigned int ePitchBend);
    void consoleWriteStatus(QString statusStr);
    void consoleWriteError(QString errorStr);
    void consoleWriteWarning(QString warnStr);

    //instrument
    void loadSoundFontPressed();
    void sustainButtonPressed();
	bool sustainEnabled(int);
	void sustain(int onOff, int btNum);
	void setSustainFor(int instVal);
	void doSustainToggle(int eNum);
	void percussionButtonPressed();
	void doPercussionToggle(int eNum);
    void changeAppSynthProgram(int progIndex , int eNum);
	void changeEtarSynthProgram(int progIndex, int eNum);
    int getSfIndex(int);
	void appInstrumentListSelected(int);
    

    //tuning
    void tuningSelected(int);
	void doTuning(int index , int eNum);
    void tuneStrings();
    void stringOneTuneChange();
    void stringTwoTuneChange();
    void stringThreeTuneChange();
    void stringFourTuneChange();
    void updateTuningString();
    void sOneTuneProfile(int, int);
    void sTwoTuneProfile(int, int);
    void sThreeTuneProfile(int, int);
    void sFourTuneProfile(int, int);

    //settings
    void calibrateButtonPressed();
    void syncButtonPressed();
    void setStrumStartThresholdInPIC();
    void setStrumReturnThresholdInPIC();
    void setStrumTimeInPIC();
    void tappingToggle();
	void doTappingToggle(int eNum);
	void tapWithoutStrumToggle();
	void doTapWithoutStrumToggle(int eNum);
    void setTappingVolumeInPIC();
    void setCalibrationTimeoutInPIC();
    void setTappingDebounceNumInPIC(int);
    void setFretNoiseMarginInPIC(int);
    void toggleVibrato();
    void setVibratoSampleTime(int);
    //void setVibratoValue(int);
	void vibratoDialChanged(int value);
    void leftHandToggle();
	void doLeftHandToggle(int eNum);
    void quarterToneToggle();
	void doQuarterToneToggle(int eNum);
	void chordModeToggle();
	void doChordModeToggle(int eNum); 
    void etarInstrumentListSelected(int);
    void toggleResonate();

    void setTappingFlag(bool);
	void setTapWithoutStrumFlag(bool);
    void setResonateFlag(bool);
    void setQuarterToneFlag(bool);
	void setChordModeFlag(bool);
    void setVibratoFlag(bool);

	//void toggleUseJack(bool);

    //freq table
    void freqTableSelected(int);
	void doSelectFreqTable ( int index , int eNum);
    void freqNoteSelected(QString);
    void freqOctSelected(int);
    void freqSavePressed();
    void freqResetPressed();
    void playMainFreqNote(int freqPlayPitch);

#ifndef mini6410
    //metronome
    void metroSoundfontSelect();
    void startMetroSynth();
    void endMetroSynth();
    void startMetroPressed();
    void stopMetroPressed();
    void beatChanged(int beats);
    void tempoChanged(int tempo);
    void volumeMetroSliderChanged(int metroGain);
    void metroMutePressed();
    void setStrongNote(int);
    void setWeakNote(int);

    //player
    void midiPlayPressed();
    void midiStopPressed();
    void midiSelectPressed();
    void startPlayerSynth();
    void endPlayerSynth();
    void playerSoundfontSelect();
    void volumePlayerSliderChanged(int playerGain);
    void playerMutePressed();
    void playerSetBPM(int);
    void changePlayerProgram(int);
#endif

    //pattern player
#ifndef mini6410
    void patternPlayPressed();
    void patternStopPressed();
    void patternSelectPressed();
    void startPatternSynth();
    void endPatternSynth();
    void patternSoundfontSelect();
    void volumePatternSliderChanged(int playerGain);
    void patternMutePressed();
    void patternSetBPM(int);

    void patternSetFavourite();
    void patternFavOnePressed();
    void patternFavTwoPressed();
    void patternFavThreePressed();
#endif

    //parser
#ifdef sequencer
    void getParseFile();
    void playParsedFile();
    void stopParsedFile();
    void parseSfButton();
    void startSequencerSynth();
    void endSequencerSynth();
    void volumeSeqSliderChanged(int sequencerGain);
    void seqMutePressed();
#endif

    //effects
    void effectsToggle();
    void chorusDialMoved(int);
    void reverbDialMoved(int);
    void modDialMoved(int);
    void chorusResetPressed();
    void reverbResetPressed();
    void modResetPressed();
    void setEffectsFlag(bool);

    //scales
    void scaleSelected(int);
    void tonicSelected(int);
    void scaleToggle();
    void setScale(bool);

    //recording
#ifndef mini6410
    void recordOnPressed();
    void recordOffPressed();
    void playRecordedMidi();
    void stopRecordedMidi();
    void startRecordSynth();
    void endRecordSynth();
#endif

    //profiles
    void profileNewPressed();
    void profileCreatePressed();
    void profileLoadPressed();
    void profileSavePressed();
    void updateAppInstProfile();
    void updateSustainProfile();
	void updatePercussionProfile();
    void updateSettingProfile();
    void updateEffectsProfile();
    void updateVolumeProfile();
    void updateScaleProfile();
    void updateFreqProfile();
    void updateTransProfile();
	void updateVibratoProfile();
	void updateEtarInstProfile();
	
#ifndef mini6410
    void changeConcertDevice(int);
#endif

    //transpose
    void transposeSelected(int);
    void transposeUp();
    void transposeDown();
	void doTranspose(int, int);

    //volume
    void volumeSliderChange(int gain);
    void volumeMutePressed();
    void setVolumeMute(bool);

    //voice
#ifndef mini6410
    void voiceToggle();
#endif

	//process command from eTar
	void processCommandFromEtar(unsigned char commandNum, unsigned char commandVal , int eNum);


    //connect
    void reconnectPressed();


    //diagnostic tool
#ifdef windows
    void openDiagnosticTool();
    void startDiagnosis();
#endif

    //sharing
#ifdef smtp_en
    void shaSendMessage();
    void shaOtherFile();
    void shaSelectFile();
    void shaFileSelected();
#endif

    #ifndef mini6410
    void shaReturn();
    void shaFriendMenuPage();
    void shaAddFriend();
    void shaFriendEditPage();
    void shaCreateGroupPage();
    void shaEditGroupPage();
    void shaGroupFriendSwitch();
    void shaFriendAdd();
    void shaFriendToEdit(QString);
    void shaSaveEditedFriend();
    void shaDeleteFriend();
    void shaAddFriendToGroup();
    void shaRemoveFriendFromGroup();
    void shaCreateGroup();
    void shaEditGroupSelected(QString);
    void shaAddFriendToEditGrp();
    void shaRmvFriendFromEditGrp();
    void shaGrpEditDelete();
    void shaGrpEditSave();
#endif

    //Status Switch
    void getInstStatus();
    void getSustainStatus();
	void getPercussionStatus();
    void getTuningStatus();
    void getScaleStatus();
    void getTransStatus();
    void getFreqStatus();
    void getEffectsStatus();
    void getVolStatus();
    void getSetStatus();
	void getVibStatus();

    //Flash Settings
    void writePicSettings();
    void readPicSettings(int);

    //Debugging
    void writeToFlash();
    void readFlash();
    void startBtTest();
    void enterCalibMode();
    void enterPlayMode();
    void ratioFromMemory();
    void ratioFromArray();

#ifndef mini6410
    //Concert Mode
    void startConcertSynth(int aNum);
    void endConcertSynth(int aNum);
    void concertSoloSwitch();
#endif
    bool isConcertMode();

    //Primary Device
    #ifndef mini6410
    void setPrimaryBox(QString);
    void setPrimaryDevice(bool);
    QString getPrimaryDevice();
#endif


#ifdef bt_en
    #ifdef bt_mini
        void connectToLinBt();
    #elif defined bt_mac
        void macConnectConcertDev();
        void macDisconnectConcertDev();
        void connectToBtDevice(QString);
    #else
        void connectToBtDevice(QString);
        void changeDevName();
        void connectBtMulti();
        void disconnectBtMulti();
    #endif

    void findBtDevices();
    void disconnectBt();


#endif

    //USB
    void setupUsbPressed();
    void closeUsbPressed();

#ifdef libusb
    void reconnectLibusb();

#ifdef windows64
    char* getDeviceInstanceId();
    char* getDeviceDriverName();
#endif
#endif

#ifdef winmm_lib
    void midiRefreshList();
    void midiInDevSelect(int);
    void midiOutDevSelect(int);
    void midiDisconnect();
#endif

#ifdef mini6410
    void etarConnect();
    void etarDisconnect();
#endif
};

/*************************************************\
 * Function Prototypes                           *
\*************************************************/

fluid_synth_t* getActiveSynth();
MainWindowImpl* getWindowPointer();
void sendMessageToEtar(unsigned char cmd, unsigned char bt, unsigned char data, int btDevNum);

void *sha_check_thread(void *);
void *sha_group_thread(void *);

int getEtarNum(QString etarName);
fluid_synth_t* getConcertSynth(int etarNum);

//Vector Reallocation
void newVectorElement();
void newEffectVectorElement();
void newFreqVectorElement();
void newScaleVectorElement();
void newSettingVectorElement();
void newSfVectorElement();
void newSustainVectorElement();
void newPercussionVectorElement();
void newTransposeVectorElement();
void newTuningVectorElement();
void newVolumeVectorElement();
#ifndef mini6410
void newBtVectorElement();
void newRecVectorElement();
#endif

//Vector Delete Element
void delVectorElement(int);
void delEffectVectorElement(int);
void delFreqVectorElement(int);
void delScaleVectorElement(int);
void delSettingVectorElement(int);
void delSfVectorElement(int);
void delSustainVectorElement(int);
void delPercussionVectorElement(int);
void delTransposeVectorElement(int);
void delTuningVectorElement(int);
void delVolumeVectorElement(int);
#ifndef mini6410
void delRecVectorElement(int);
void delBtVectorElement(int);
#endif

//Vector Delete
void delVector();
void delEffectVector();
void delFreqVector();
void delScaleVector();
void delSettingVector();
void delSfVector();
void delSustainVector();
void delPercussionVector();
void delTransposeVector();
void delTuningVector();
void delVolumeVector();
#ifndef mini6410
void delBtVector();
void delRecVector();
#endif
/*************************************************\
 * Note Defines			                           *
\*************************************************/
//C0 = 24
//C1 = 48
/*
#define NOTE_C_2			72		// C
#define NOTE_C_2_PB			73		// C-PB
#define NOTE_C_S_2			74		// C#
#define NOTE_C_S_2_PB		75		// C#-PB
#define NOTE_D_2			76		// D
#define NOTE_D_2_PB			77		// D-PB
#define NOTE_D_S_2			78		// D#
#define NOTE_D_S_2_PB		79		// D#-PB
#define NOTE_E_2			80		// E
#define NOTE_E_2_PB			81		// E-PB
#define NOTE_F_2			82		// F
#define NOTE_F_2_PB			83		// F-PB
#define NOTE_F_S_2			84		// F#
#define NOTE_F_S_2_PB		85		// F#-PB
#define NOTE_G_2			86		// G 
#define NOTE_G_2_PB			87		// G -PB
#define NOTE_G_S_2			88		// G#
#define NOTE_G_S_2_PB		89		// G#-PB
#define NOTE_A_2			90		// A
#define NOTE_A_2_PB			91		// A-PB
#define NOTE_A_S_2			92		// A#
#define NOTE_A_S_2_PB		93		// A#-PB
#define NOTE_B_2			94		// B
#define NOTE_B_2_PB			95		// B-PB
#define NOTE_C_3			96		// C
#define NOTE_C_3_PB			97		// C-PB
#define NOTE_C_S_3			98		// C#
#define NOTE_C_S_3_PB		99		// C#-PB
#define NOTE_D_3			100		// D
#define NOTE_D_3_PB			101		// D-PB
#define NOTE_D_S_3			102		// D#
#define NOTE_D_S_3_PB		103		// D#-PB
#define NOTE_E_3			104		// E
#define NOTE_E_3_PB			105		// E-PB
#define NOTE_F_3			106		// F
#define NOTE_F_3_PB			107		// F-PB
#define NOTE_F_S_3			108		// F#
#define NOTE_F_S_3_PB		109		// F#-PB
#define NOTE_G_3			110		// G
#define NOTE_G_3_PB			111		// G-PB
#define NOTE_G_S_3			112		// G#
#define NOTE_G_S_3_PB		113		// G#-PB
#define NOTE_A_3			114		// A
#define NOTE_A_3_PB			115		// A-PB
#define NOTE_A_S_3			116		// A#
#define NOTE_A_S_3_PB		117		// A#-PB
#define NOTE_B_3			118		// B
#define NOTE_B_3_PB			119		// B-PB
#define NOTE_C_4			120		// Middle C
#define NOTE_C_4_PB			121		// Middle C-PB
#define NOTE_C_S_4			122		// C#
#define NOTE_C_S_4_PB		123		// C#-PB
#define NOTE_D_4			124		// D
#define NOTE_D_4_PB			125		// D-PB
#define NOTE_D_S_4			126		// D#
#define NOTE_D_S_4_PB		127		// D#-PB
#define NOTE_E_4			128		// E
#define NOTE_E_4_PB			129		// E-PB
#define NOTE_F_4			130		// F
#define NOTE_F_4_PB			131		// F-PB
#define NOTE_F_S_4			132		// F#
#define NOTE_F_S_4_PB		133		// F#-PB
#define NOTE_G_4			134		// G 
#define NOTE_G_4_PB			135		// G -PB
#define NOTE_G_S_4			136		// G#
#define NOTE_G_S_4_PB		137		// G#-PB
#define NOTE_A_4			138		// A
#define NOTE_A_4_PB			139		// A-PB
#define NOTE_A_S_4			140		// A#
#define NOTE_A_S_4_PB		141		// A#-PB
#define NOTE_B_4			142		// B
#define NOTE_B_4_PB			143		// B-PB
#define NOTE_C_5			144		// C
#define NOTE_C_5_PB			145		// C-PB
#define NOTE_C_S_5			146		// C#
#define NOTE_C_S_5_PB		147		// C#-PB
#define NOTE_D_5			148		// D
#define NOTE_D_5_PB			149		// D-PB
#define NOTE_D_S_5			150		// D#
#define NOTE_D_S_5_PB		151		// D#-PB
#define NOTE_E_5			152		// E
#define NOTE_E_5_PB			153		// E-PB
#define NOTE_F_5			154		// F
#define NOTE_F_5_PB			155		// F-PB
#define NOTE_F_S_5			156		// F#
#define NOTE_F_S_5_PB		157		// F#-PB
#define NOTE_G_5			158		// G 
#define NOTE_G_5_PB			159		// G-PB
#define NOTE_G_S_5			160		// G#
#define NOTE_G_S_5_PB		161		// G#-PB
*/

//S : sharp   , s:   sori ,   Ss :  sharp+sori  (  e.g. : A_S_s = B Koron)
#define  C2				72		// C
#define  Cs				73		// C-PB
#define  CS2			74		// C#
#define  CSs2           75		// C#-PB
#define  D2				76		// D
#define  Ds2			77		// D-PB
#define  DS2			78		// D#
#define  DSs2           79	// D#-PB
#define  E2				80		// E
#define  Es2			81		// E-PB
#define  F2				82		// F
#define  Fs2			83		// F-PB
#define  FS2			84		// F#
#define  FSs2           85		// F#-PB
#define  G2				86		// G 
#define  Gs2			87		// G -PB
#define  GS2			88		// G#
#define  GSs2           89		// G#-PB
#define  A2				90		// A
#define  As2			91		// A-PB
#define  AS2			92		//  As
#define  ASs2           93		//  As-PB
#define  B2				94		// B
#define  Bs2			95		// B-PB
#define  C3				96		// C
#define  Cs3			97		// C-PB
#define  CS3			98		// C#
#define  CSs3           99		// C#-PB
#define  D3				100		// D
#define  Ds3			101		// D-PB
#define  DS3			102		// D#
#define  DSs3           103		// D#-PB
#define  E3				104		// E
#define  Es3			105		// E-PB
#define  F3				106		// F
#define  Fs3			107		// F-PB
#define  FS3			108		// F#
#define  FSs3           109		// F#-PB
#define  G3				110		// G
#define  Gs3			111		// G-PB
#define  GS3			112		// G#
#define  GSs3           113		// G#-PB
#define  A3				114		// A
#define  As3			115		// A-PB
#define  AS3			116		//  As
#define  ASs3           117		//  As-PB
#define  B3				118		// B
#define  Bs3			119		// B-PB
#define  C4				120		// Middle C
#define  Cs4			121		// Middle C-PB
#define  CS4			122		// C#
#define  CSs4           123		// C#-PB
#define  D4				124		// D
#define  Ds4			125		// D-PB
#define  DS4			126		// D#
#define  DSs4           127		// D#-PB
#define  E4				128		// E
#define  Es4			129		// E-PB
#define  F4				130		// F
#define  Fs4			131		// F-PB
#define  FS4			132		// F#
#define  FSs4           133		// F#-PB
#define  G4				134		// G
#define  Gs4			135		// G -PB
#define  GS4			136		// G#
#define  GSs4           137		// G#-PB
#define  A4				138		// A
#define  As4			139		// A-PB
#define  AS4			140		//  As
#define  ASs4           141		//  As-PB
#define  B4				142		// B
#define  Bs4			143		// B-PB
#define  C5				144		// C
#define  Cs5			145		// C-PB
#define  CS5			146		// C#
#define  CSs5           147		// C#-PB
#define  D5				148		// D
#define  Ds5			149		// D-PB
#define  DS5			150		// D#
#define  DSs5           151		// D#-PB
#define  E5				152		// E
#define  Es5			153		// E-PB
#define  F5				154		// F
#define  Fs5			155		// F-PB
#define  FS5			156		// F#
#define  FSs5           157		// F#-PB
#define  G5				158		// G 
#define  Gs5			159		// G-PB
#define  GS5			160		// G#
#define  GSs5           161		// G#-PB



//pitch systems
#define EDO_24_PITCH             0
#define JAZAYERI_PITCH           1
#define EDO_51_TURKISH_PITCH     2
#define EDO_51_SHARIF_PITCH      3
#define CUSTOM_PITCH             4  //array for this item, will never exist on the PIC side. if this is selected, the pitch system will be set on 0, and pitch bends will be calculated on the app side.


//eTar commands when using processCommand function on eTar
#define INSTRUMENT_CMD                  0
#define TUNING_CMD                      1
#define	QUARTERTONE_CMD                 2
#define TRANSPOSE_CMD                   3
#define VOLUME_CMD                      4
#define REVERB_CMD              		5
#define TAPPING_CMD                     6
#define LEFTHAND_CMD                    7
#define VIBRATO_CMD                     8
#define SUSTAIN_CMD                     9
#define CHORD_CMD                       10
#define RESONATE_CMD                    11
#define PERCUSSION_CMD                  12
#define BATTERY_ALARM_SENSITIVITY_CMD   13
#define TAP_WITHOUT_STRUM_CMD           14
#define PITCH_SYSTEM_CMD                15
#define BATTERY_MONITOR_CMD             16



#endif




