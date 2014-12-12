#ifndef VIRTUAL_H
#define VIRTUAL_H

#include "config.h"

#include <QWidget>
#include <QKeyEvent>
#include <QWheelEvent>
#include <QTimer>
#include "build/ui_virtual.h"

#include "mainwindowimpl.h"
#include "freqbox.h"

class Virtual : public QWidget, public Ui::Virtual
{
    Q_OBJECT

public:
    Virtual(QWidget *parent = 0,  Qt::WFlags f = 0);
    ~Virtual();
    void loadCustomSound();
    void setFretHighlight(int, int);
    void endFretHighlight(int, int);
    void highlightScale();
    void highlightScaleNote(int, int);
    void resetHighlight();
    void setNoteLabels();
    void passKeyEvent(QKeyEvent* keyEvent);
    void passKeyRelease(QKeyEvent* keyRelease);

    int virSfontId;
    int virPlaySfontId;

protected:
    void keyPressEvent(QKeyEvent* keyEvent);
    void keyReleaseEvent(QKeyEvent* keyRelease);
    void wheelEvent(QWheelEvent* wheelEvent);
    void paintEvent(QPaintEvent*);
	void closeEvent(QCloseEvent*);

public slots:
    //scale buttons
    void virMajorPressed();
    void virMinorPressed();
    void virShoorPressed();
    void virHumayunPressed();
    void virSegahPressed();
    void virChargahPressed();
    void virTonicSelect(int);
    void virOtherScaleSelected(int);

    //accidental buttons
    void virSharpPressed();
    void virSharpRelease();
    void virFlatPressed();
    void virFlatRelease();
    void virSoreePressed();
    void virSoreeRelease();
    void virKoronPressed();
    void virKoronRelease();

    //metronome
    void virMetroToggle();
    void virMetroTempo(int);
    void virMetroBeats(int);
    void virMetronomeOpen();

    //freq. tables
    void virFreqTableSelect(int);
    //void virSaveCustomFreq();
    //void virResetCustomFreq();

    //instrument
    void virSetarPressed();
    void virPianoInstPressed();
    void virViolinPressed();
    void virGuitarPressed();
    void virSfPressed();
    void virchangeAppSynthProgram(int);

    //dynamics
    void virPianissimoPressed();
    void virPianoPressed();
    void virFortePressed();
    void virFortissimoPressed();

    //transpose
    void virTransUpPressed();
    void virTransDownPressed();

    //sustain
    void virSusPressed();

    //expressions
    void virTremoloPressed();
    void virTremoloReleased();
    void virStacPressed();
    void virStacReleased();

    //recording
    void virStartRecPressed();
    void virStopRecPressed();
    void virRecPlayback();
    void virRecVolChange(int);

    //tuning
    void virTuningOpen();

    //timer
    void handleTimerEvent();

    //playback
    void virMidiPlayerOpen();
    void virMidiPlayerPlayStop();
    void virMidiPlayerMore();
    void virMidiPlayerVol(int);

    //chords
    void virChordOpen();

    //help
    void virShowHelp();

    //share window
#ifdef windows
    void virOpenShare();
    void virQuickSend();
    void virUpdateShareMenu(int);
#endif

    //tuning
    void virPresetSelected(int);

    void virWhatsThis();
};

freqbox* getFreqBoxPtr();
Virtual *getVirtualPointer();
MainWindowImpl *getMetronomePointer();
fluid_synth_t* getVirtualSynth();
QTimer* getTimerPointer();


#ifdef virtualEtar
	#ifdef windows
		void start_winsock();
	#endif
#endif

void changeVirtualSoundfont(int);
void setVirtualSustain(bool);
bool getVirtualSustain();

void virMetroClose();
void virTuningClose();
void virPlayerClose();

void setCurDynamic(int);
int getCurVelocity();
int getCurTranspose();
bool getVirSustain();
void setVirSustain(bool);
void setMetroFlag(bool);
void setPlayerFlag(bool);

int getLastPitch();
void setLastPitch(int);
int getLastNote();

void *vir_check_thread(void *);

bool isVirRec();

int noteNumToOctave(int);
QString indexToNoteName(int);

bool getDrumStatus();
bool getGMStatus();
int getCurrentProgram();

#endif // VIRTUAL_H
