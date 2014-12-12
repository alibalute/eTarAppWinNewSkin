#include "StdAfx.h"
#include "virtual.h"
#include "virtualscales.h"
#include "frets.h"
#include "conversion.h"
#include "tuning.h"
#include "freqtable.h"
#include "recording.h"
#include "freqbox.h"
#include "qnotebutton.h"
#include "chordbox.h"
#include "chordprog.h"

/*****************************************************************************************\
 *Event Variables														     	  *
\*****************************************************************************************/
fluid_synth_t* keySynth;
Virtual* clickVirtualPtr;
freqbox* clickFreqBox;

int noteOnArray[44] = { 0 };
int clickOnArray[160] = { 0 };
int noteVelocity = 88;
int lastPitchBend = 8192, lastPlayedNote = 120;

int saveChordCount = 0;

int trem12Note;
int tremoloNoteNum;
unsigned int tremPitchBend;

bool isArpeggio = false;
bool saveChord = false;
bool susWasChanged = false;

START_STOP virSS;
pthread_t vir_thread;

/*****************************************************************************************\
 * Accidental Flags																		  *
\*****************************************************************************************/
bool sharpHeld = false, flatHeld = false, koronHeld = false, soreeHeld = false;

/*****************************************************************************************\
 * Hold Flags																			  *
\*****************************************************************************************/
bool isNoteOn = false, isFreqWindow = false, isClicked = false, isTremolo = false;
bool isStac = false;

/*****************************************************************************************\
 * Chord Variables																		  *
\*****************************************************************************************/
bool isTriad = false, isSeventh = false, isNinth = false;
int playChordId = 0;
int triadInversion = 0, seventhInversion = 0, ninthInversion = 0;

int triadChordArray[4][3] = 
{
    { 0,8,14 }, //Major
    { 0,6,14 }, //Minor
    { 0,6,12 }, //Diminished
    { 0,8,16 }  //Augmented
};

int sevenChordArray[11][4] =
{
    { 0,8,14,20 },	//Dominant
    { 0,10,14,20 },	//Dominant - sus4
    { 0,8,16,20 },	//Dominant - #5
    { 0,8,12,20 },	//Dominant - b5
    { 0,8,14,22 },	//Major
    { 0,8,16,22 },	//Major - #5
    { 0,8,12,22 },	//Major - b5
    { 0,6,14,20 },	//Minor
    { 0,6,14,22 },	//Minor/Major
    { 0,6,12,20 },	//Half Diminished
    { 0,6,12,18 }	//Diminished
};

int nineChordArray[20][5] = 
{
    { 0,8,14,20,28 },	//Major Dominant
    { 0,10,14,20,28 },	//Major Dominant - sus4
    { 0,8,16,20,28 },	//Major Dominant - #5
    { 0,8,12,20,28 },	//Major Dominant - b5
    { 0,8,14,20,26 },	//Minor Dominant
    { 0,10,14,20,26 },	//Minor Dominant - sus4
    { 0,8,16,20,26 },	//Minor Dominant - #5
    { 0,8,12,20,26 },	//Minor Dominant - b5
    { 0,8,14,20,30 },	//Augmented
    { 0,8,16,20,30 },	//Augmented - #5
    { 0,8,12,20,30 },	//Augmented - b5
    { 0,8,14,20,26 },	//Dominant (b9, #5)
    { 0,8,16,20,30 },	//Dominant (#5, b9, b5)
    { 0,8,14,22,28 },	//Major with Ninth
    { 0,8,16,22,28 },	//Major with Ninth - #5
    { 0,8,12,22,28 },	//Major with Ninth - b5
    { 0,6,14,20,28 },	//Minor with Ninth
    { 0,6,14,22,28 },	//Minor / Major (9)
    { 0,6,12,20,26 },	//Half Diminished (b9)
    { 0,6,12,20,28 }	//Half Diminished (9)
};

/*****************************************************************************************\
 * Key Press Event																     	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void passKeyEvent(QKeyEvent*)							*
* Parameters: *keyEvent - key event parameters					*
* Description: This function accepts a keyevent from the chord	*
* box GUI and passes it to the Virtual class key handler.		*
\***************************************************************/
void Virtual::passKeyEvent(QKeyEvent* keyEvent){
    Virtual::keyPressEvent(keyEvent);
}

/***************************************************************\
* Name: void keyPressEvent(QKeyEvent*)							*
* Parameters: *keyEvent - key event parameters					*
* Description: This is the key press event handler for the		*
* virtual GUI. Everytime a key press happens when the Virtual	*
* window has focus, the parameters of they key event are passed	*
* to this function and used to eventually play a note.	The way	*
* it works is that it gets the current tuning of each open		*
* string and a generated array of notes in the selected scale.	*
* It also gets the open string notes position in the note array,*
* to know where to start increasing from. Then, it enters a		*
* switch statement that handles every keypress. Each row of keys*
* is a different string, starting with 1, Q, A and Z for each	*
* string. 1st row = 1 to -; 2nd row = Q to [; 3rd row = A to ';	*
* 4th row = Z to Shift. So for each different key, it fills		*
* a variable with a note number to play, and sets a position to	*
* place it in in the noteOnArray. The note number is based off	*
* the open string tuning and the current selected scale. Since	*
* we have the position in the array for the open string note, we*
* can set each keypress in the row to values incremental to the	*
* position of the open string. So the 1st key after the open	*
* string would be openStringPos + 1, and the 2nd key would be	*
* openStringPos + 2, and so on. There are some other keys that	*
* do other things like set the scale, instrument, accidentals	*
* and sustain. They are straightforward and just call their		*
* respective function to acheive what needs to be done. After	*
* a keypress it checks if a note number and array position was	*
* set, and if so begins to process a note. It adjusts			*
* accordingly for transpose value, accidentals, then			*
* highlights the selected note on the GUI, places the note into	*
* an array in a set position so the key release handler can		*
* use it for a note off instead of hopefully calculating the	*
* same note number on a key release. Finally, it calculates the	*
* pitch bend based on the selected freq. table, converts the 24	*
* note number to a 12 note number and does a note on and pitch  *
* bend fluidsynth event. If any of the chord button flags are	*
* true, it means the note event was passed from the chord GUI	*
* while a button was being held, and instead of a note on, it	*
* passes the generated note number to the function that will	*
* play the correct chord, triad, 7th or 9th.					*
\***************************************************************/
void Virtual::keyPressEvent(QKeyEvent* keyEvent){
    int virNoteNum = 0, vir12NoteNum = 0;
    int *myArrayPtr;
    int *myTuningPtr;
    int sOnePos, sTwoPos, sThreePos, sFourPos;
    int noteArrayPos = 0;
    int virFretNum;
    int virTrans;
    bool virtualSustain;

    unsigned int virPitchBend = 8192;

    myArrayPtr = getVirNoteArray();
    myTuningPtr = getCurrentTuning();
    keySynth = getVirtualSynth();

    sOnePos = getArrayPosition(myTuningPtr[0]);
    sTwoPos = getArrayPosition(myTuningPtr[1]);
    sThreePos = getArrayPosition(myTuningPtr[2]);
    sFourPos = getArrayPosition(myTuningPtr[3]);

    if (keyEvent->isAutoRepeat() == false){
        switch(keyEvent->key()){
            //STRING 1 - TOP ROW OF KEYS
        case Qt::Key_1:
            virNoteNum = myArrayPtr[sOnePos];
            noteArrayPos = 1;
            break;

        case Qt::Key_2:
            virNoteNum = myArrayPtr[sOnePos + 1];
            noteArrayPos = 2;
            break;

        case Qt::Key_3:
            virNoteNum = myArrayPtr[sOnePos + 2];
            noteArrayPos = 3;
            break;

        case Qt::Key_4:
            virNoteNum = myArrayPtr[sOnePos + 3];
            noteArrayPos = 4;
            break;

        case Qt::Key_5:
            virNoteNum = myArrayPtr[sOnePos + 4];
            noteArrayPos = 5;
            break;

        case Qt::Key_6:
            virNoteNum = myArrayPtr[sOnePos + 5];
            noteArrayPos = 6;
            break;

        case Qt::Key_7:
            virNoteNum = myArrayPtr[sOnePos + 6];
            noteArrayPos = 7;
            break;

        case Qt::Key_8:
            virNoteNum = myArrayPtr[sOnePos + 7];
            noteArrayPos = 8;
            break;

        case Qt::Key_9:
            virNoteNum = myArrayPtr[sOnePos + 8];
            noteArrayPos = 9;
            break;

        case Qt::Key_0:
            virNoteNum = myArrayPtr[sOnePos + 9];
            noteArrayPos = 10;
            break;

        case Qt::Key_Minus:
            virNoteNum = myArrayPtr[sOnePos + 10];
            noteArrayPos = 11;
            break;

            //STRING 2 - 2ND ROW OF KEYS
        case Qt::Key_Q:
            virNoteNum = myArrayPtr[sTwoPos];
            noteArrayPos = 12;
            break;

        case Qt::Key_W:
            virNoteNum = myArrayPtr[sTwoPos + 1];
            noteArrayPos = 13;
            break;

        case Qt::Key_E:
            virNoteNum = myArrayPtr[sTwoPos + 2];
            noteArrayPos = 14;
            break;

        case Qt::Key_R:
            virNoteNum = myArrayPtr[sTwoPos + 3];
            noteArrayPos = 15;
            break;

        case Qt::Key_T:
            virNoteNum = myArrayPtr[sTwoPos + 4];
            noteArrayPos = 16;
            break;

        case Qt::Key_Y:
            virNoteNum = myArrayPtr[sTwoPos + 5];
            noteArrayPos = 17;
            break;

        case Qt::Key_U:
            virNoteNum = myArrayPtr[sTwoPos + 6];
            noteArrayPos = 18;
            break;

        case Qt::Key_I:
            virNoteNum = myArrayPtr[sTwoPos + 7];
            noteArrayPos = 19;
            break;

        case Qt::Key_O:
            virNoteNum = myArrayPtr[sTwoPos + 8];
            noteArrayPos = 20;
            break;

        case Qt::Key_P:
            virNoteNum = myArrayPtr[sTwoPos + 9];
            noteArrayPos = 21;
            break;

        case Qt::Key_BracketLeft:
            virNoteNum = myArrayPtr[sTwoPos + 10];
            noteArrayPos = 22;
            break;

            //STRING 3 - 3RD ROW OF KEYS
        case Qt::Key_A:
            virNoteNum = myArrayPtr[sThreePos];
            noteArrayPos = 23;
            break;

        case Qt::Key_S:
            virNoteNum = myArrayPtr[sThreePos + 1];
            noteArrayPos = 24;
            break;

        case Qt::Key_D:
            virNoteNum = myArrayPtr[sThreePos + 2];
            noteArrayPos = 25;
            break;

        case Qt::Key_F:
            virNoteNum = myArrayPtr[sThreePos + 3];
            noteArrayPos = 26;
            break;

        case Qt::Key_G:
            virNoteNum = myArrayPtr[sThreePos + 4];
            noteArrayPos = 27;
            break;

        case Qt::Key_H:
            virNoteNum = myArrayPtr[sThreePos + 5];
            noteArrayPos = 28;
            break;

        case Qt::Key_J:
            virNoteNum = myArrayPtr[sThreePos + 6];
            noteArrayPos = 29;
            break;

        case Qt::Key_K:
            virNoteNum = myArrayPtr[sThreePos + 7];
            noteArrayPos = 30;
            break;

        case Qt::Key_L:
            virNoteNum = myArrayPtr[sThreePos + 8];
            noteArrayPos = 31;
            break;

        case Qt::Key_Semicolon:
            virNoteNum = myArrayPtr[sThreePos + 9];
            noteArrayPos = 32;
            break;

        case Qt::Key_Apostrophe:
            virNoteNum = myArrayPtr[sThreePos + 10];
            noteArrayPos = 33;
            break;

            //STRING 4 - 4TH ROW OF KEYS
        case Qt::Key_Z:
            virNoteNum = myArrayPtr[sFourPos];
            noteArrayPos = 34;
            break;

        case Qt::Key_X:
            virNoteNum = myArrayPtr[sFourPos + 1];
            noteArrayPos = 35;
            break;

        case Qt::Key_C:
            virNoteNum = myArrayPtr[sFourPos + 2];
            noteArrayPos = 36;
            break;

        case Qt::Key_V:
            virNoteNum = myArrayPtr[sFourPos + 3];
            noteArrayPos = 37;
            break;

        case Qt::Key_B:
            virNoteNum = myArrayPtr[sFourPos + 4];
            noteArrayPos = 38;
            break;

        case Qt::Key_N:
            virNoteNum = myArrayPtr[sFourPos + 5];
            noteArrayPos = 39;
            break;

        case Qt::Key_M:
            virNoteNum = myArrayPtr[sFourPos + 6];
            noteArrayPos = 40;
            break;

        case Qt::Key_Comma:
            virNoteNum = myArrayPtr[sFourPos + 7];
            noteArrayPos = 41;
            break;

        case Qt::Key_Period:
            virNoteNum = myArrayPtr[sFourPos + 8];
            noteArrayPos = 42;
            break;

        case Qt::Key_Slash:
            virNoteNum = myArrayPtr[sFourPos + 9];
            noteArrayPos = 43;
            break;

        case Qt::Key_Shift:

            virNoteNum = myArrayPtr[sFourPos + 10];
            noteArrayPos = 44;
            break;

            //SCALE CASES (F1 - F6)
        case Qt::Key_F1:
#ifdef withConsole
            cout << "Major Scale\n";
#endif
            virMajorPressed();
            keyEvent->accept();
            break;

        case Qt::Key_F2:
#ifdef withConsole
            cout << "Minor Scale\n";
#endif
            virMinorPressed();
            keyEvent->accept();
            break;

        case Qt::Key_F3:
#ifdef withConsole
            cout << "Shoor Scale\n";
#endif
            virShoorPressed();
            keyEvent->accept();
            break;

        case Qt::Key_F4:
#ifdef withConsole
            cout << "Hom. Scale\n";
#endif
            virHumayunPressed();
            keyEvent->accept();
            break;

        case Qt::Key_F5:
#ifdef withConsole
            cout << "Segah Scale\n";
#endif
            virSegahPressed();
            keyEvent->accept();
            break;

        case Qt::Key_F6:
#ifdef withConsole
            cout << "Char. Scale\n";
#endif
            virChargahPressed();
            keyEvent->accept();
            break;

            //INSTRUMENT CASES
        case Qt::Key_F9:
            virtualSustain = true;
            setVirtualSustain(virtualSustain);
            changeVirtualSoundfont(0);
#ifdef withConsole
            cout << "Setar\n";
#endif
            keyEvent->accept();
            break;

        case Qt::Key_F10:
            virtualSustain = true;
            setVirtualSustain(virtualSustain);
            changeVirtualSoundfont(1);
#ifdef withConsole
            cout << "Taar\n";
#endif
            keyEvent->accept();
            break;

        case Qt::Key_F11:
            virtualSustain = false;
            setVirtualSustain(virtualSustain);
            changeVirtualSoundfont(2);
#ifdef withConsole
            cout << "Kamaancheh\n";
#endif
            keyEvent->accept();
            break;

        case Qt::Key_F12:
            virtualSustain = false;
            setVirtualSustain(virtualSustain);
            changeVirtualSoundfont(3);
#ifdef withConsole
            cout << "Guitar\n";
#endif
            keyEvent->accept();
            break;

        case Qt::Key_F8:
#ifdef withConsole
            cout << "Load SoundFont\n";
#endif
            changeVirtualSoundfont(4);
            keyEvent->accept();
            break;

            //ACCIDENTAL CASES
        case Qt::Key_Up:
            sharpHeld = true;
            flatHeld = false;
            koronHeld = false;
            soreeHeld = false;
            keyEvent->accept();
            break;

        case Qt::Key_Down:
            sharpHeld = false;
            flatHeld = true;
            koronHeld = false;
            soreeHeld = false;
            keyEvent->accept();
            break;

        case Qt::Key_Left:
            sharpHeld = false;
            flatHeld = false;
            koronHeld = true;
            soreeHeld = false;
            keyEvent->accept();
            break;

        case Qt::Key_Right:
            sharpHeld = false;
            flatHeld = false;
            koronHeld = false;
            soreeHeld = true;
            keyEvent->accept();
            break;

            //VIBRATO AND SUSTAIN CASES
        case Qt::Key_Clear:
#ifdef withConsole
            cout << "Vibrato\n";
#endif
            resetHighlight();
            keyEvent->accept();
            break;

        case Qt::Key_Asterisk:
            virtualSustain = getVirSustain();
            virtualSustain = !virtualSustain;
            setVirtualSustain(virtualSustain);
            keyEvent->accept();
            break;

            //VELOCITY CASES
        case Qt::Key_Home:
#ifdef withConsole
            cout << "Fortissimo\n";
#endif
            setCurDynamic(120);
            keyEvent->accept();
            break;

        case Qt::Key_PageUp:
#ifdef withConsole
            cout << "Forte\n";
#endif
            setCurDynamic(88);
            keyEvent->accept();
            break;

        case Qt::Key_End:
#ifdef withConsole
            cout << "Piano\n";
#endif
            setCurDynamic(56);
            keyEvent->accept();
            break;

        case Qt::Key_PageDown:
#ifdef withConsole
            cout << "Pianissimo\n";
#endif
            setCurDynamic(24);
            keyEvent->accept();
            break;

            //UNMAPPED KEYS
        default:
#ifdef withConsole
            cout << keyEvent->key() << "\n";
#endif
            break;
        }
    }

    if (noteArrayPos != 0){
        virTrans = getCurTranspose();
#ifdef withConsole
        cout << "\n\n\nCurrent Transpose: " << virTrans << "\n";
#endif
        virNoteNum = virNoteNum + virTrans;

        if (sharpHeld == true){
#ifdef withConsole
            cout << "Sharp\n";
#endif
            virNoteNum = virNoteNum + 2;
        } else if (flatHeld == true) {
#ifdef withConsole
            cout << "Flat\n";
#endif
            virNoteNum = virNoteNum - 2;
        } else if (soreeHeld == true) {
#ifdef withConsole
            cout << "Soree\n";
#endif
            virNoteNum = virNoteNum + 1;
        } else if (koronHeld == true) {
#ifdef withConsole
            cout << "Koron\n";
#endif
            virNoteNum = virNoteNum - 1;
        }

        if (noteArrayPos >= 1 && noteArrayPos <= 11){
            virFretNum = getFretFromNote(virNoteNum, 1);
            setFretHighlight(virFretNum, 1);
        } else if (noteArrayPos >= 12 && noteArrayPos <= 22){
            virFretNum = getFretFromNote(virNoteNum, 2);
            setFretHighlight(virFretNum, 2);
        } else if (noteArrayPos >= 23 && noteArrayPos <= 33){
            virFretNum = getFretFromNote(virNoteNum, 3);
            setFretHighlight(virFretNum, 3);
        } else if (noteArrayPos >= 34 && noteArrayPos <= 44){
            virFretNum = getFretFromNote(virNoteNum, 4);
            setFretHighlight(virFretNum, 4);
        }

        noteOnArray[noteArrayPos - 1] = virNoteNum;
        virPitchBend = getPitchBend(virNoteNum, 0);
        vir12NoteNum = (int)get12NoteNumber(virNoteNum);

        lastPitchBend = virPitchBend;
        lastPlayedNote = virNoteNum;



        if (isTriad == true) {
            playTriadChord(virNoteNum);
        } else if (isSeventh == true){
            playSeventhChord(virNoteNum);
        } else if (isNinth == true){
            playNinthChord(virNoteNum);
        } else if (isTremolo == false) {
#ifdef withConsole
            cout << "\nNote Number: " << vir12NoteNum << "\n";
            cout << "Pitch Bend: " << virPitchBend << "\n";
#endif

            trem12Note = vir12NoteNum;
            tremPitchBend = virPitchBend;

            if (recordingOn() == true) {
                writeNoteOn(vir12NoteNum, noteVelocity, 0);
                writePitchBend(virPitchBend, 0);
            }

            if (getDrumStatus() == true){
                fluid_synth_noteon(keySynth, 9, vir12NoteNum, noteVelocity);
                fluid_synth_pitch_bend(keySynth, 9, virPitchBend);
            } else {
                if (virNoteNum % 2 != 0){
                    fluid_synth_noteon(keySynth, 1, vir12NoteNum, noteVelocity);
                    fluid_synth_pitch_bend(keySynth, 1, virPitchBend);
                } else {
                    fluid_synth_noteon(keySynth, 0, vir12NoteNum, noteVelocity);
                    fluid_synth_pitch_bend(keySynth, 0, virPitchBend);
                }
            }

        } else {
            trem12Note = vir12NoteNum;
            tremPitchBend = virPitchBend;
        }

        keyEvent->accept();
    }
}

/*****************************************************************************************\
 * Key Release Event															     	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void passKeyRelease(QKeyEvent*)							*
* Parameters: *keyRelease - key event parameters				*
* Description: This function accepts a key release event from	*
* the chord	box GUI and passes it to the Virtual class key		*
* handler.														*
\***************************************************************/
void Virtual::passKeyRelease(QKeyEvent* keyRelease){
    Virtual::keyReleaseEvent(keyRelease);
}

/***************************************************************\
* Name: void keyReleaseEvent(QKeyEvent*)						*
* Parameters: *keyRelease - key event parameters				*
* Description: When a key is relesed when the Virtual GUI has	*
* focus, this function is called and passed the parameters of	*
* the event. For each note key, it sets the position in the		*
* array to look for the note number. Then after that is set, it	*
* gets the note number from the determined position in the		*
* array, converts it to a 12 note number, and does a note off	*
* event. If any of the chord flags are set it will pass the note*
* number to the function that ends a chord.						*
\***************************************************************/
void Virtual::keyReleaseEvent(QKeyEvent* keyRelease){
    int virNoteNum = 0, vir12NoteNum = 0;
    int *myArrayPtr;
    int *myTuningPtr;
    int sOnePos, sTwoPos, sThreePos, sFourPos;
    int noteArrayPos = 0;
    int virFretNum;
    int virTrans;

    unsigned int virPitchBend = 8192;

    myArrayPtr = getVirNoteArray();
    myTuningPtr = getCurrentTuning();
    keySynth = getVirtualSynth();

    sOnePos = getArrayPosition(myTuningPtr[0]);
    sTwoPos = getArrayPosition(myTuningPtr[1]);
    sThreePos = getArrayPosition(myTuningPtr[2]);
    sFourPos = getArrayPosition(myTuningPtr[3]);



    if (keyRelease->isAutoRepeat() == false){
        switch(keyRelease->key()){
            //STRING 1 - TOP ROW OF KEYS
        case Qt::Key_1:
            noteArrayPos = 1;
            break;

        case Qt::Key_2:
            noteArrayPos = 2;
            break;

        case Qt::Key_3:
            noteArrayPos = 3;
            break;

        case Qt::Key_4:
            noteArrayPos = 4;
            break;

        case Qt::Key_5:
            noteArrayPos = 5;
            break;

        case Qt::Key_6:
            noteArrayPos = 6;
            break;

        case Qt::Key_7:
            noteArrayPos = 7;
            break;

        case Qt::Key_8:
            noteArrayPos = 8;
            break;

        case Qt::Key_9:
            noteArrayPos = 9;
            break;

        case Qt::Key_0:
            noteArrayPos = 10;
            break;

        case Qt::Key_Minus:
            noteArrayPos = 11;
            break;

            //STRING 2 - 2ND ROW OF KEYS
        case Qt::Key_Q:
            noteArrayPos = 12;
            break;

        case Qt::Key_W:
            noteArrayPos = 13;
            break;

        case Qt::Key_E:
            noteArrayPos = 14;
            break;

        case Qt::Key_R:
            noteArrayPos = 15;
            break;

        case Qt::Key_T:
            noteArrayPos = 16;
            break;

        case Qt::Key_Y:
            noteArrayPos = 17;
            break;

        case Qt::Key_U:
            noteArrayPos = 18;
            break;

        case Qt::Key_I:
            noteArrayPos = 19;
            break;

        case Qt::Key_O:
            noteArrayPos = 20;
            break;

        case Qt::Key_P:
            noteArrayPos = 21;
            break;

        case Qt::Key_BracketLeft:
            noteArrayPos = 22;
            break;

            //STRING 3 - 3RD ROW OF KEYS
        case Qt::Key_A:
            noteArrayPos = 23;
            break;

        case Qt::Key_S:
            noteArrayPos = 24;
            break;

        case Qt::Key_D:
            noteArrayPos = 25;
            break;

        case Qt::Key_F:
            noteArrayPos = 26;
            break;

        case Qt::Key_G:
            noteArrayPos = 27;
            break;

        case Qt::Key_H:
            noteArrayPos = 28;
            break;

        case Qt::Key_J:
            noteArrayPos = 29;
            break;

        case Qt::Key_K:
            noteArrayPos = 30;
            break;

        case Qt::Key_L:
            noteArrayPos = 31;
            break;

        case Qt::Key_Semicolon:
            noteArrayPos = 32;
            break;

        case Qt::Key_Apostrophe:
            noteArrayPos = 33;
            break;

            //STRING 4 - 4TH ROW OF KEYS
        case Qt::Key_Z:
            noteArrayPos = 34;
            break;

        case Qt::Key_X:
            noteArrayPos = 35;
            break;

        case Qt::Key_C:
            noteArrayPos = 36;
            break;

        case Qt::Key_V:
            noteArrayPos = 37;
            break;

        case Qt::Key_B:
            noteArrayPos = 38;
            break;

        case Qt::Key_N:
            noteArrayPos = 39;
            break;

        case Qt::Key_M:
            noteArrayPos = 40;
            break;

        case Qt::Key_Comma:
            noteArrayPos = 41;
            break;

        case Qt::Key_Period:
            noteArrayPos = 42;
            break;

        case Qt::Key_Slash:
            noteArrayPos = 43;
            break;

        case Qt::Key_Shift:
            noteArrayPos = 44;
            break;

            //ACCIDENTAL CASES
        case Qt::Key_Up:
            sharpHeld = false;
            keyRelease->accept();
            break;

        case Qt::Key_Down:
            flatHeld = false;
            keyRelease->accept();
            break;

        case Qt::Key_Left:
            koronHeld = false;
            keyRelease->accept();
            break;

        case Qt::Key_Right:
            soreeHeld = false;
            keyRelease->accept();
            break;
        }
    }

    if (noteArrayPos != 0){
        virNoteNum = noteOnArray[noteArrayPos - 1];

        if (noteArrayPos >= 1 && noteArrayPos <= 11){
            virFretNum = getFretFromNote(virNoteNum, 1);
            endFretHighlight(virFretNum, 1);
        } else if (noteArrayPos >= 12 && noteArrayPos <= 22){
            virFretNum = getFretFromNote(virNoteNum, 2);
            endFretHighlight(virFretNum, 2);
        } else if (noteArrayPos >= 23 && noteArrayPos <= 33){
            virFretNum = getFretFromNote(virNoteNum, 3);
            endFretHighlight(virFretNum, 3);
        } else if (noteArrayPos >= 34 && noteArrayPos <= 44){
            virFretNum = getFretFromNote(virNoteNum, 4);
            endFretHighlight(virFretNum, 4);
        }

        virPitchBend = getPitchBend(virNoteNum, 0);
        vir12NoteNum = (int)get12NoteNumber(virNoteNum);

        if (isTriad == true){
            stopTriadChord(virNoteNum);
        } else if (isSeventh == true){
            stopSeventhChord(virNoteNum);
        } else if (isNinth == true){
            stopNinthChord(virNoteNum);
        } else if (isTremolo == false){
#ifdef withConsole
            cout << "Off Note Number: " << vir12NoteNum << "\n";
            cout << "Off Pitch Bend: " << virPitchBend << "\n";
#endif

            if (recordingOn() == true) {
                writeNoteOff(vir12NoteNum, noteVelocity, 0);
            }

            if (getDrumStatus() == true){
                fluid_synth_noteoff(keySynth, 9, vir12NoteNum);
            } else {
                if (virNoteNum % 2 != 0){
                    fluid_synth_noteoff(keySynth, 1, vir12NoteNum);
                } else {
                    fluid_synth_noteoff(keySynth, 0, vir12NoteNum);
                }
            }
            trem12Note = 0;
        } else {
            fluid_synth_noteoff(keySynth, 0, vir12NoteNum);
            fluid_synth_noteoff(keySynth, 1, vir12NoteNum);
            fluid_synth_noteoff(keySynth, 2, vir12NoteNum);
            fluid_synth_noteoff(keySynth, 3, vir12NoteNum);
            trem12Note = 0;
        }

        keyRelease->accept();
    }
}
/*****************************************************************************************\
 * Mouse Press Event Handler													     	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void mousePressEvent(QMouseEvent*)						*
* Parameters: *mouseEvent - the mouse event parameters			*
* Description: Whenever a note button is pressed on the Virtual	*
* GUI, the parameters of the event are passed to this function.	*
* Each button on the GUI has a different noteId assigned to it,	*
* from 1-160. Then, it maps that ID to the offset from the open	*
* string tuning of the row its on. Then you can add the offset	*
* to the open string note number, and get the note number to be *
* played. It checks transpose & accidentals and adjusts the		*
* note number accordingly. Then it saves it in the noteOnArray,	*
* calculates pitch bend and coverts to 12 note number. Finally, *
* it does a note on, tremolo, or chord. Depending on set flags. *
* Also, right click changes tonic and middle click opens the	*
* freq box to adjust the pitch bend for a note.					*
\***************************************************************/
void QNoteButton::mousePressEvent(QMouseEvent* mouseEvent){
    int virFretNum, virTrans, virNoteId, tuningOffset, *myTuningPtr, virNoteNum = 0, vir12NoteNum = 0;
    unsigned int virPitchBend = 8192;

    clickVirtualPtr = getVirtualPointer();
    myTuningPtr = getCurrentTuning();
    keySynth = getVirtualSynth();

    virNoteId = getNoteId();

    if (virNoteId > 0 && virNoteId <=40){
        tuningOffset = virNoteId - 1;
        virNoteNum = myTuningPtr[0] + tuningOffset;
    } else if (virNoteId > 40 && virNoteId <=80){
        tuningOffset = virNoteId - 41;
        virNoteNum = myTuningPtr[1] + tuningOffset;
    } else if (virNoteId > 80 && virNoteId <= 120){
        tuningOffset = virNoteId - 81;
        virNoteNum = myTuningPtr[2] + tuningOffset;
    } else if (virNoteId > 120 && virNoteId <= 160){
        tuningOffset = virNoteId - 121;
        virNoteNum = myTuningPtr[3] + tuningOffset;
    }

    //LEFT CLICK - NOTE ON
    if (mouseEvent->button() == Qt::LeftButton){

        if (virNoteId > 0 && virNoteId <= 160){
            virTrans = getCurTranspose();
#ifdef withConsole
            cout << "\n\n\nCurrent Transpose: " << virTrans << "\n";
#endif
            virNoteNum = virNoteNum + virTrans;

            if (sharpHeld == true){
#ifdef withConsole
                cout << "Sharp\n";
#endif
                virNoteNum = virNoteNum + 2;
            } else if (flatHeld == true) {
#ifdef withConsole
                cout << "Flat\n";
#endif
                virNoteNum = virNoteNum - 2;
            } else if (soreeHeld == true) {
#ifdef withConsole
                cout << "Soree\n";
#endif
                virNoteNum = virNoteNum + 1;
            } else if (koronHeld == true) {
#ifdef withConsole
                cout << "Koron\n";
#endif
                virNoteNum = virNoteNum - 1;
            }

            if (virNoteId > 0 && virNoteId <=40){
                virFretNum = getFretFromNote(virNoteNum, 1);
                clickVirtualPtr->setFretHighlight(virFretNum, 1);
            } else if (virNoteId > 40 && virNoteId <=80){
                virFretNum = getFretFromNote(virNoteNum, 2);
                clickVirtualPtr->setFretHighlight(virFretNum, 2);
            } else if (virNoteId > 80 && virNoteId <=120){
                virFretNum = getFretFromNote(virNoteNum, 3);
                clickVirtualPtr->setFretHighlight(virFretNum, 3);
            } else if (virNoteId > 120 && virNoteId <=160){
                virFretNum = getFretFromNote(virNoteNum, 4);
                clickVirtualPtr->setFretHighlight(virFretNum, 4);
            }

            clickOnArray[virNoteId - 1] = virNoteNum;
            virPitchBend = getPitchBend(virNoteNum, 0);
            vir12NoteNum = (int)get12NoteNumber(virNoteNum);

            lastPitchBend = virPitchBend;
            lastPlayedNote = virNoteNum;

#ifdef withConsole
            cout << "\nNote Number: " << vir12NoteNum << "\n";
            cout << "Pitch Bend: " << virPitchBend << "\n";
#endif

            if (recordingOn() == true) {
                writeNoteOn(vir12NoteNum, noteVelocity, 0);
                writePitchBend(virPitchBend, 0);
            }

            if (getDrumStatus() == true){
                fluid_synth_noteon(keySynth, 9, vir12NoteNum, noteVelocity);
                fluid_synth_pitch_bend(keySynth, 9, virPitchBend);
            } else {
                if (virNoteNum % 2 != 0){
                    fluid_synth_noteon(keySynth, 1, vir12NoteNum, noteVelocity);
                    fluid_synth_pitch_bend(keySynth, 1, virPitchBend);
                } else {
                    fluid_synth_noteon(keySynth, 0, vir12NoteNum, noteVelocity);
                    fluid_synth_pitch_bend(keySynth, 0, virPitchBend);
                }
            }

            mouseEvent->accept();
        }
	//RIGHT CLICK - CHANGE TONIC
    } else if (mouseEvent->button() == Qt::RightButton){
        if (virNoteId > 0 && virNoteId <=40){
            QString virTempName;
            QByteArray virTempBa;
            char* noteName;
            int virTonicIndex;

            clickVirtualPtr = getVirtualPointer();
            clickVirtualPtr->virTonicSelect(virNoteNum % 24);
            clickVirtualPtr->virTonicSelectBox->setCurrentIndex(virNoteNum % 24);

            mouseEvent->accept();
        }
	//MIDDLE CLICK - CHANGE FREQUENCY
    } else if (mouseEvent->button() == Qt::MidButton){
        if (isFreqWindow == false){
            QString freqNoteOct;
            QString freqNoteName = indexToNoteName(virNoteNum % 24);
            freqNoteOct.setNum(noteNumToOctave(virNoteNum));
            freqNoteName.append(freqNoteOct);

            unsigned int curTablePitch = getPitchBend(virNoteNum, 0);
            setLastFreqNote(virNoteNum);

            lastPlayedNote = virNoteNum;

            clickFreqBox = getFreqBoxPtr();
            clickFreqBox->move(mouseEvent->globalX(), mouseEvent->globalY());
            clickFreqBox->freqBoxNoteLbl->setText(freqNoteName);
            clickFreqBox->freqBoxSpinBox->setValue(curTablePitch);

            clickFreqBox->show();
            isFreqWindow = true;
        }
    }
}

/***************************************************************\
* Name: void mouseReleaseEvent(QMouseEvent*)					*
* Parameters: *mouseRelease - the mouse event parameters		*
* Description: Whenever a note button is released on the Virtual*
* GUI, the parameters of the event are passed to this function.	*
* Each button on the GUI has a different noteId assigned to it,	*
* from 1-160. Then, it maps that ID to the array position in the*
* note on array. It gets the note number, un-highlights the		*
* correct note, gets the 12 note number and does a note off.	*
\***************************************************************/
void QNoteButton::mouseReleaseEvent(QMouseEvent* mouseEvent){
    //LEFT CLICK - NOTE OFF
    if (mouseEvent->button() == Qt::LeftButton){
        int virFretNum, virTrans, virNoteId, *myTuningPtr, virNoteNum = 0, vir12NoteNum = 0;
        unsigned int virPitchBend = 8192;

        clickVirtualPtr = getVirtualPointer();
        keySynth = getVirtualSynth();
        virNoteId = getNoteId();

        isClicked = false;

        if (virNoteId > 0 && virNoteId <= 160){
            virNoteNum = clickOnArray[virNoteId - 1];

            if (virNoteId > 0 && virNoteId <=40){
                virFretNum = getFretFromNote(virNoteNum, 1);
                clickVirtualPtr->endFretHighlight(virFretNum, 1);
            } else if (virNoteId > 40 && virNoteId <=80){
                virFretNum = getFretFromNote(virNoteNum, 2);
                clickVirtualPtr->endFretHighlight(virFretNum, 2);
            } else if (virNoteId > 80 && virNoteId <=120){
                virFretNum = getFretFromNote(virNoteNum, 3);
                clickVirtualPtr->endFretHighlight(virFretNum, 3);
            } else if (virNoteId > 120 && virNoteId <=160){
                virFretNum = getFretFromNote(virNoteNum, 4);
                clickVirtualPtr->endFretHighlight(virFretNum, 4);
            }

            virPitchBend = getPitchBend(virNoteNum, 0);
            vir12NoteNum = (int)get12NoteNumber(virNoteNum);

#ifdef withConsole
            cout << "Click Off Note Number: " << vir12NoteNum << "\n";
            cout << "Click Off Pitch Bend: " << virPitchBend << "\n";
#endif

            if (recordingOn() == true) {
                writeNoteOff(vir12NoteNum, noteVelocity, 0);
            }

            if (getDrumStatus() == true){
                fluid_synth_noteoff(keySynth, 9, vir12NoteNum);
            } else {
                if (virNoteNum % 2 != 0){
                    fluid_synth_noteoff(keySynth, 1, vir12NoteNum);

                } else {
                    fluid_synth_noteoff(keySynth, 0, vir12NoteNum);
                }
            }
            mouseEvent->accept();
        }
    }
}
/*****************************************************************************************\
 * Chord Mouse Events														     	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void QChordButton::mousePressEvent(QMouseEvent*)		*
* Parameters: *mouseEvent - the mouse event parameters			*
* Description: Whenever a chord button is pressed on the chord	*
* box GUI, this function is called and passed the parameters of	*
* the event. Each chord button has a unique ID identifying which*
* chord to play. When this function is first called it sets the	*
* border to inset, to make it look like the button was pressed. *
* Then, if the pressed button was the left button, it sets		*
* the appropriate chord flags, which are used in the key press	*
* handler to determine what to do with note number. Chord IDs	*
* 0-3 = Triad, IDs 4-14 = 7th, and IDs 15-34 = 9th. To get the	*
* position in the pattern array, we map the chord ID to the		*
* position. For triads: playID = chordID. 7th: playID =			*
* chordID - 4. 9th: playID = chordID - 15.	If the button was	*
* a right click, the flags are set the exact same, but this time*
* saveChord is set to true, indicating that the chord is part	*
* of a chord progression.										*
\***************************************************************/
void QChordButton::mousePressEvent(QMouseEvent* mouseEvent){
    setStyleSheet("background-color: qlineargradient(x1: 0, y1: 0, x2: 0, y2: 1, stop: 0 #E0E0E0, stop: 1 #FFFFFF);"
                  "border: 1px inset gray;"
                  "border-radius: 5px;"
                  "margin-top: 1ex;");
    if (mouseEvent->button() == Qt::LeftButton){
        if (chordId >= 0 && chordId <= 3){
            isTriad = true;
            isSeventh = false;
            isNinth = false;
            playChordId = chordId;
        } else if (chordId >= 4 && chordId <= 14){
            isTriad = false;
            isSeventh = true;
            isNinth = false;
            playChordId = (chordId - 4);
        } else if (chordId >= 15 && chordId <= 34){
            isTriad = false;
            isSeventh = false;
            isNinth = true;
            playChordId = (chordId - 15);
        }

        mouseEvent->accept();
    } else if (mouseEvent->button() == Qt::RightButton){
#ifdef withConsole
        cout << "Chord Save On\n";
#endif

        saveChord = true;

        if (chordId >= 0 && chordId <= 3){
            isTriad = true;
            isSeventh = false;
            isNinth = false;
            playChordId = chordId;
        } else if (chordId >= 4 && chordId <= 14){
            isTriad = false;
            isSeventh = true;
            isNinth = false;
            playChordId = (chordId - 4);
        } else if (chordId >= 15 && chordId <= 34){
            isTriad = false;
            isSeventh = false;
            isNinth = true;
            playChordId = (chordId - 15);
        }
        mouseEvent->accept();
    }
}

/***************************************************************\
* Name: void mouseReleaseEvent(QMouseEvent*)					*
* Parameters: *mouseRelease - the mouse event parameters		*
* Description: Whenever a note button is released on the Chord	*
* GUI, the parameters of the event are passed to this function.	*
* It uses the lastPlayedNote variable to turn off any chord that*
* has its flag set to true. If it was right click release,		*
* saveChord is set to false to stop saving the chord into a		*
* progression													*
\***************************************************************/
void QChordButton::mouseReleaseEvent(QMouseEvent* mouseRelease){
    setStyleSheet("background-color: qlineargradient(x1: 0, y1: 0, x2: 0, y2: 1, stop: 0 #E0E0E0, stop: 1 #FFFFFF);"
                  "border: 1px outset gray;"
                  "border-radius: 5px;"
                  "margin-top: 1ex;");
    if (mouseRelease->button() == Qt::LeftButton){
#ifdef withConsole
        cout << "Last Note: " << lastPlayedNote << "\n";
#endif

        if (isTriad == true){
            stopTriadChord(lastPlayedNote);
        } else if (isSeventh == true) {
            stopSeventhChord(lastPlayedNote);
        } else if (isNinth == true) {
            stopNinthChord(lastPlayedNote);
        }

        isTriad = false;
        isSeventh = false;
        isNinth = false;

        mouseRelease->accept();
#ifdef withConsole
        cout << "Mouse release.\n";
#endif
    } else if (mouseRelease->button() == Qt::RightButton){
        if (isTriad == true){
            stopTriadChord(lastPlayedNote);
        } else if (isSeventh == true) {
            stopSeventhChord(lastPlayedNote);
        } else if (isNinth == true) {
            stopNinthChord(lastPlayedNote);
        }

        isTriad = false;
        isSeventh = false;
        isNinth = false;

        saveChord = false;
#ifdef withConsole
        cout << "Chord Save Off\n";
#endif

        mouseRelease->accept();
    }
}

/*****************************************************************************************\
 * Play Chord Functions															     	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void playTriadChord (int)								*
* Parameters: triadNoteNum - root note of triad chord			*
* Description: This function is called from within the key press*
* handler in order to play a triad chord, if the traid flag is	*
* set to true. It accepts a root note number for the chord.		*
* Since there are 3 notes in a triad chord, it enters a loop	*
* that runs 3 times. Chord patterns are saved in a multi-		*
* dimensional array. Rows are different chords, and columns are *
* the note number offset from the root note. It uses the ID of	*
* the chord to determine which row, and uses the loop value +	*
* inversion value to find the column. Everytime it loops a note	*
* of the chord is calculated in both 24 and 12 scales, as well	*
* as its pitch bend. The note name is appended into a QString to* 
* display after the loop runs. If any recording or chord		*
* progression flags are set, it will call the appropriate		*
* function. Finally, it will send a note on event with all the	*
* right parameters, and display the chord on the GUI.			*
\***************************************************************/
void playTriadChord(int triadNoteNum){
    int tempChordNum, tempChord12, tCnt;
    unsigned int tempChordPitch;
    QString triadLabel = "Chord: ";
    QString tempTriad;
    keySynth = getVirtualSynth();
    clickVirtualPtr = getVirtualPointer();
#ifdef withConsole
    cout << "\n";
#endif

    if (saveChord == true){
        newChord();
    }

    for (tCnt = 0; tCnt < 3; tCnt++){
        tempChordNum = (triadNoteNum + triadChordArray[playChordId][(tCnt + triadInversion) % 3]) + (24*((tCnt + triadInversion)/3));
        tempChord12 = (int)get12NoteNumber(tempChordNum);
        tempChordPitch = getPitchBend(tempChordNum, 0);

#ifdef withConsole
        cout << "Note: " << tempChord12 << "\n";
        cout << "Pitch: " << tempChordPitch << "\n";
#endif

        triadLabel.append(indexToNoteName(tempChordNum%24));
        tempTriad.setNum(noteNumToOctave(tempChordNum));
        if (tCnt != 2){
            triadLabel.append(tempTriad + " - ");
        } else {
            triadLabel.append(tempTriad);
        }

        if (recordingOn() == true) {
            if (tCnt == 0){
                writeNoteOn(tempChord12, noteVelocity, 0);
            } else {
                writeChordOn(tempChord12, noteVelocity);
            }
            writePitchBend(tempChordPitch, 0);
        }

        if (saveChord == true){
            if (tCnt != 2){
                saveChordNote(tempChordNum, tempChordPitch, noteVelocity);
            } else {
                saveChordLastNote(tempChordNum, tempChordPitch, noteVelocity);
            }
        }

        if (getDrumStatus() == true){
            fluid_synth_noteon(keySynth, 9, tempChord12, noteVelocity);
            fluid_synth_pitch_bend(keySynth, 9, tempChordPitch);
        } else {
            if (tempChordNum % 2 != 0){
                fluid_synth_noteon(keySynth, 1, tempChord12, noteVelocity);
                fluid_synth_pitch_bend(keySynth, 1, tempChordPitch);
            } else {
                fluid_synth_noteon(keySynth, 0, tempChord12, noteVelocity);
                fluid_synth_pitch_bend(keySynth, 0, tempChordPitch);
            }
        }
        if (isArpeggio == true){
#ifdef windows
            Sleep(150);
#else
            usleep(150000);
#endif
        }
    }

    clickVirtualPtr->virChordNoteLabel->setText(triadLabel);

    if (saveChord == true){
        queueChord();
    }
}

/***************************************************************\
* Name: void playSeventhChord (int)								*
* Parameters: seventhNoteNum - root note of seventh chord		*
* Description: This function is called from within the key press*
* handler in order to play a Seventh chord, if the Seventh flag *
* is set to true. It accepts a root note number for the chord.	*
* Since there are 4 notes in a Seventh chord, it enters a loop	*
* that runs 4 times. Chord patterns are saved in a multi-		*
* dimensional array. Rows are different chords, and columns are *
* the note number offset from the root note. It uses the ID of	*
* the chord to determine which row, and uses the loop value +	*
* inversion value to find the column. Everytime it loops a note	*
* of the chord is calculated in both 24 and 12 scales, as well	*
* as its pitch bend. The note name is appended into a QString to* 
* display after the loop runs. If any recording or chord		*
* progression flags are set, it will call the appropriate		*
* function. Finally, it will send a note on event with all the	*
* right parameters, and display the chord on the GUI.			*
\***************************************************************/
void playSeventhChord(int seventhNoteNum){
    int tempChordNum, tempChord12, sevCnt;
    unsigned int tempChordPitch;
    QString sevLabel = "Chord: ";
    QString tempSev;
    clickVirtualPtr = getVirtualPointer();
    keySynth = getVirtualSynth();
#ifdef withConsole
    cout << "\n";
#endif
    if (saveChord == true){
        newChord();
    }

    for (sevCnt = 0; sevCnt < 4; sevCnt++){
        tempChordNum = seventhNoteNum + sevenChordArray[playChordId][(sevCnt + seventhInversion) % 4] + (24*((sevCnt + seventhInversion)/4));
        tempChord12 = (int)get12NoteNumber(tempChordNum);
        tempChordPitch = getPitchBend(tempChordNum, 0);
#ifdef withConsole
        cout << "Note: " << tempChord12 << "\n";
        cout << "Pitch: " << tempChordPitch << "\n";
#endif

        sevLabel.append(indexToNoteName(tempChordNum%24));
        tempSev.setNum(noteNumToOctave(tempChordNum));
        if (sevCnt != 3){
            sevLabel.append(tempSev + " - ");
        } else {
            sevLabel.append(tempSev);
        }

        if (recordingOn() == true) {
            if (sevCnt == 0){
                writeNoteOn(tempChord12, noteVelocity, 0);
            } else {
                writeChordOn(tempChord12, noteVelocity);
            }
            writePitchBend(tempChordPitch, 0);
        }

        if (saveChord == true){
            if (sevCnt != 3){
                saveChordNote(tempChordNum, tempChordPitch, noteVelocity);
            } else {
                saveChordLastNote(tempChordNum, tempChordPitch, noteVelocity);
            }
        }

        if (getDrumStatus() == true){
            fluid_synth_noteon(keySynth, 9, tempChord12, noteVelocity);
            fluid_synth_pitch_bend(keySynth, 9, tempChordPitch);
        } else {
            if (tempChordNum % 2 != 0){
                fluid_synth_noteon(keySynth, 1, tempChord12, noteVelocity);
                fluid_synth_pitch_bend(keySynth, 1, tempChordPitch);
            } else {
                fluid_synth_noteon(keySynth, 0, tempChord12, noteVelocity);
                fluid_synth_pitch_bend(keySynth, 0, tempChordPitch);
            }
        }
        if (isArpeggio == true){
#ifdef windows
            Sleep(150);
#else
            usleep(150000);
#endif
        }
    }

    clickVirtualPtr->virChordNoteLabel->setText(sevLabel);

    if (saveChord == true){
        queueChord();
    }
}

/***************************************************************\
* Name: void playNinthChord (int)								*
* Parameters: ninthNoteNum - root note of ninth chord			*
* Description: This function is called from within the key press*
* handler in order to play a Ninth chord, if the Ninth flag		*
* is set to true. It accepts a root note number for the chord.	*
* Since there are 5 notes in a Ninth chord, it enters a loop	*
* that runs 5 times. Chord patterns are saved in a multi-		*
* dimensional array. Rows are different chords, and columns are *
* the note number offset from the root note. It uses the ID of	*
* the chord to determine which row, and uses the loop value +	*
* inversion value to find the column. Everytime it loops a note	*
* of the chord is calculated in both 24 and 12 scales, as well	*
* as its pitch bend. The note name is appended into a QString to* 
* display after the loop runs. If any recording or chord		*
* progression flags are set, it will call the appropriate		*
* function. Finally, it will send a note on event with all the	*
* right parameters, and display the chord on the GUI.			*
\***************************************************************/
void playNinthChord(int ninthNoteNum){
    int tempChordNum, tempChord12, nCnt;
    unsigned int tempChordPitch;
    QString nineLabel = "Chord: ";
    QString tempNine;
    clickVirtualPtr = getVirtualPointer();
    keySynth = getVirtualSynth();
#ifdef withConsole
    cout << "\n";
#endif
    if (saveChord == true){
        newChord();
    }

    for (nCnt = 0; nCnt < 5; nCnt++){
        tempChordNum = ninthNoteNum + nineChordArray[playChordId][(nCnt + ninthInversion) % 5] + (24*((nCnt + ninthInversion)/5));
        tempChord12 = (int)get12NoteNumber(tempChordNum);
        tempChordPitch = getPitchBend(tempChordNum, 0);

#ifdef withConsole
        cout << "Note: " << tempChord12 << "\n";
        cout << "Pitch: " << tempChordPitch << "\n";
#endif

        nineLabel.append(indexToNoteName(tempChordNum%24));
        tempNine.setNum(noteNumToOctave(tempChordNum));
        if (nCnt != 4){
            nineLabel.append(tempNine + " - ");
        } else {
            nineLabel.append(tempNine);
        }

        if (recordingOn() == true) {
            if (nCnt == 0){
                writeNoteOn(tempChord12, noteVelocity, 0);
            } else {
                writeChordOn(tempChord12, noteVelocity);
            }
            writePitchBend(tempChordPitch, 0);
        }

        if (saveChord == true){
            if (nCnt != 4){
                saveChordNote(tempChordNum, tempChordPitch, noteVelocity);
            } else {
                saveChordLastNote(tempChordNum, tempChordPitch, noteVelocity);
            }
        }

        if (getDrumStatus() == true){
            fluid_synth_noteon(keySynth, 9, tempChord12, noteVelocity);
            fluid_synth_pitch_bend(keySynth, 9, tempChordPitch);
        } else {
            if (tempChordNum % 2 != 0){
                fluid_synth_noteon(keySynth, 1, tempChord12, noteVelocity);
                fluid_synth_pitch_bend(keySynth, 1, tempChordPitch);
            } else {
                fluid_synth_noteon(keySynth, 0, tempChord12, noteVelocity);
                fluid_synth_pitch_bend(keySynth, 0, tempChordPitch);
            }
        }

        if (isArpeggio == true){
#ifdef windows
            Sleep(150);
#else
            usleep(150000);
#endif
        }
    }

    clickVirtualPtr->virChordNoteLabel->setText(nineLabel);

    if (saveChord == true){
        queueChord();
    }
}
/*****************************************************************************************\
 * Stop Chord Functions															     	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void stopTriadChord (int)								*
* Parameters: triadNoteOff - root note of ninth chord			*
* Description: This function is called when the user releases	*
* either the clicked chord button is released or they root note	*
* key is released. It accepts the root note of the chord as a	*
* parameter. Since it is a triad, it enters a loop that runs 3	*
* times. It calculates the chord notes in the exact same way as	*
* playTriadChord, but instead passes the parameters to a note	*
* off event. If the recording flag or chord progression flag are*
* set, it will call the appropriate functions. At the end it	*
* clears the chord label which will stop it from displaying		*
* on the GUI.													*
\***************************************************************/
void stopTriadChord(int triadNoteOff){
    int tempChordNum, tempChord12, tCnt;
    unsigned int tempChordPitch;
    keySynth = getVirtualSynth();
    clickVirtualPtr = getVirtualPointer();

#ifdef withConsole
    cout << "Stop Triad Chord\n";
#endif

    for (tCnt = 0; tCnt < 3; tCnt++){
        tempChordNum = triadNoteOff + triadChordArray[playChordId][(tCnt + triadInversion) % 3] + (24*((tCnt + triadInversion)/3));
        tempChord12 = (int)get12NoteNumber(tempChordNum);
        tempChordPitch = getPitchBend(tempChordNum, 0);

        if (recordingOn() == true) {
            if (tCnt == 0){
                writeNoteOff(tempChord12, noteVelocity, 0);
            } else {
                writeChordOff(tempChord12, noteVelocity);
            }
        }

        if (getDrumStatus() == true){
            fluid_synth_noteoff(keySynth, 9, tempChord12);
        } else {
            if (tempChordNum % 2 != 0){
                fluid_synth_noteoff(keySynth, 1, tempChord12);
            } else {
                fluid_synth_noteoff(keySynth, 0, tempChord12);
            }
        }
    }

    clickVirtualPtr->virChordNoteLabel->clear();
}

/***************************************************************\
* Name: void stopSeventhChord (int)								*
* Parameters: seventhNoteOff - root note of seventh chord		*
* Description: This function is called when the user releases	*
* either the clicked chord button is released or they root note	*
* key is released. It accepts the root note of the chord as a	*
* parameter. Since it is a seventh, it enters a loop that runs 4*
* times. It calculates the chord notes in the exact same way as	*
* playSeventhChord, but instead passes the parameters to a note	*
* off event. If the recording flag or chord progression flag are*
* set, it will call the appropriate functions. At the end it	*
* clears the chord label which will stop it from displaying		*
* on the GUI.													*
\***************************************************************/
void stopSeventhChord(int seventhNoteOff){
    int tempChordNum, tempChord12, sevCnt;
    unsigned int tempChordPitch;
    keySynth = getVirtualSynth();
    clickVirtualPtr = getVirtualPointer();

#ifdef withConsole
    cout << "Stop Seventh Chord\n";
#endif

    for (sevCnt = 0; sevCnt < 4; sevCnt++){
        tempChordNum = seventhNoteOff + sevenChordArray[playChordId][(sevCnt + seventhInversion) % 4] + (24*((sevCnt + seventhInversion)/4));
        tempChord12 = (int)get12NoteNumber(tempChordNum);
        tempChordPitch = getPitchBend(tempChordNum, 0);

        cout << tempChordNum << " " << seventhNoteOff << " " << tempChord12 << " " << tempChordPitch << "\n";

        if (recordingOn() == true) {
            if (sevCnt == 0){
                writeNoteOff(tempChord12, noteVelocity, 0);
            } else {
                writeChordOff(tempChord12, noteVelocity);
            }
        }

        if (getDrumStatus() == true){
            fluid_synth_noteoff(keySynth, 9, tempChord12);
        } else {
            if (tempChordNum % 2 != 0){
                fluid_synth_noteoff(keySynth, 1, tempChord12);
            } else {
                fluid_synth_noteoff(keySynth, 0, tempChord12);
            }
        }
    }
    clickVirtualPtr->virChordNoteLabel->clear();
}

/***************************************************************\
* Name: void stopNinthChord (int)								*
* Parameters: ninthNoteOff - root note of ninth chord			*
* Description: This function is called when the user releases	*
* either the clicked chord button is released or they root note	*
* key is released. It accepts the root note of the chord as a	*
* parameter. Since it is a ninth, it enters a loop that runs 5  *
* times. It calculates the chord notes in the exact same way as	*
* playNinthChord, but instead passes the parameters to a note	*
* off event. If the recording flag or chord progression flag are*
* set, it will call the appropriate functions. At the end it	*
* clears the chord label which will stop it from displaying		*
* on the GUI.													*
\***************************************************************/
void stopNinthChord(int ninthNoteOff){
    int tempChordNum, tempChord12, nCnt;
    unsigned int tempChordPitch;
    keySynth = getVirtualSynth();
    clickVirtualPtr = getVirtualPointer();

#ifdef withConsole
    cout << "Stop Ninth Chord\n";
#endif

    for (nCnt = 0; nCnt < 5; nCnt++){
        tempChordNum = ninthNoteOff + nineChordArray[playChordId][(nCnt + ninthInversion) % 5] + (24*((nCnt + ninthInversion)/5));
        tempChord12 = (int)get12NoteNumber(tempChordNum);
        tempChordPitch = getPitchBend(tempChordNum, 0);

        if (recordingOn() == true) {
            if (nCnt == 0){
                writeNoteOff(tempChord12, noteVelocity, 0);
            } else {
                writeChordOff(tempChord12, noteVelocity);
            }
        }

        if (getDrumStatus() == true){
            fluid_synth_noteoff(keySynth, 9, tempChord12);
        } else {
            if (tempChordNum % 2 != 0){
                fluid_synth_noteoff(keySynth, 1, tempChord12);
            } else {
                fluid_synth_noteoff(keySynth, 0, tempChord12);
            }
        }
    }
    clickVirtualPtr->virChordNoteLabel->clear();
}
/*****************************************************************************************\
 * Chord Arpeggio Toggle														     	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void arpeggioToggled(bool)								*
* Parameters: bool tArpFlag - state of arpeggio checkbox		*
* Description: When the user checks or unchecks the 'Arpeggio'	*
* checkbox on the Chord Box GUI, the value is passed to this	*	
* function, and the related flag is set appropriately.			*
\***************************************************************/
void chordbox::arpeggioToggled(bool tArpFlag){
    if (tArpFlag == true){
        isArpeggio = true;
    } else if (tArpFlag == false){
        isArpeggio = false;
    }
}

/*****************************************************************************************\
 * Chord Root Functions														     	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void triadRootToggled(bool)								*
* Parameters: bool tRootFlag - state of triad root checkbox		*
* Description: When the user checks or unchecks the triad root	*
* inversion checkbox, the value is passed to this function.		*
* If it has been checked the value is true and the triad		*
* inversion value is set to 0. And it makes sure the other two  *
* checkboxes get unchecked by setting them false. If it has been*
* unchecked the value is false. It will check if anything else	*
* is currently checked, and if not, it will activate the root	*
* inversion.													*
\***************************************************************/
void chordbox::triadRootToggled(bool tRootFlag){
    if (tRootFlag == true){
        triadInversion = 0;
        setCurTriad(0);
        triad1stBox->setChecked(false);
        triad2ndBox->setChecked(false);
    } else if (tRootFlag == false){
        if (triad1stBox->isChecked() == false && triad2ndBox->isChecked() == false){
            triadRootBox->setChecked(true);
        }
    }
}

/***************************************************************\
* Name: void triadFirstToggled(bool)							*
* Parameters: bool tFirstFlag - state of triad first checkbox	*
* Description: When the user checks or unchecks the triad first	*
* inversion checkbox, the value is passed to this function.		*
* If it has been checked the value is true and the triad		*
* inversion value is set to 1. And it makes sure the other two  *
* checkboxes get unchecked by setting them false. If it has been*
* unchecked the value is false. It will check if anything else	*
* is currently checked, and if not, it will activate the root	*
* inversion.													*
\***************************************************************/
void chordbox::triadFirstToggled(bool tFirstFlag){
    if (tFirstFlag == false){
        if (triadRootBox->isChecked() == false && triad2ndBox->isChecked() == false){
            triadRootBox->setChecked(true);
        }
    } else if (tFirstFlag == true){
        triadInversion = 1;
        setCurTriad(1);
        triadRootBox->setChecked(false);
        triad2ndBox->setChecked(false);
    }
}

/***************************************************************\
* Name: void triadSecondToggled(bool)							*
* Parameters: bool tFirstFlag - state of triad second checkbox	*
* Description: When the user checks or unchecks the triad second*
* inversion checkbox, the value is passed to this function.		*
* If it has been checked the value is true and the triad		*
* inversion value is set to 2. And it makes sure the other two  *
* checkboxes get unchecked by setting them false. If it has been*
* unchecked the value is false. It will check if anything else	*
* is currently checked, and if not, it will activate the root	*
* inversion.													*
\***************************************************************/
void chordbox::triadSecondToggled(bool tSecondFlag){
    if (tSecondFlag == false){
        if (triadRootBox->isChecked() == false && triad1stBox->isChecked() == false){
            triadRootBox->setChecked(true);
        }
    } else if (tSecondFlag == true){
        triadInversion = 2;
        setCurTriad(2);
        triadRootBox->setChecked(false);
        triad1stBox->setChecked(false);
    }
}

/***************************************************************\
* Name: void sevRootToggled(bool)								*
* Parameters: bool sRootFlag - state of seventh root checkbox	*
* Description: When the user checks or unchecks the seventh root*
* inversion checkbox, the value is passed to this function.		*
* If it has been checked the value is true and the seventh		*
* inversion value is set to 0. And it makes sure the other three*
* checkboxes get unchecked by setting them false. If it has been*
* unchecked the value is false. It will check if anything else	*
* is currently checked, and if not, it will activate the root	*
* inversion.													*
\***************************************************************/
void chordbox::sevRootToggled(bool sRootFlag){
    if (sRootFlag == true){
        seventhInversion = 0;
        setCurSev(0);
        sev1stBox->setChecked(false);
        sev2ndBox->setChecked(false);
        sev3rdBox->setChecked(false);
    } else if (sRootFlag == false){
        if (sev1stBox->isChecked() == false && sev2ndBox->isChecked() == false && sev3rdBox->isChecked() == false){
            sevRootBox->setChecked(true);
        }
    }
}

/***************************************************************\
* Name: void sevFirstToggled(bool)								*
* Parameters: bool sFirstFlag - state of seventh first checkbox	*
* Description: When the user checks or unchecks the seventh		*
* first inversion checkbox, the value is passed to this			*
* function.	If it has been checked the value is true and the	*
* seventh inversion value is set to 1. And it makes sure the	*
* other three checkboxes get unchecked by setting them false.	*
* If it has been unchecked the value is false. It will check if *
* anything else is currently checked, and if not, it will		*
* activate the root inversion.									*					*
\***************************************************************/
void chordbox::sevFirstToggled(bool sFirstFlag){
    if (sFirstFlag == false){
        if (sevRootBox->isChecked() == false && sev2ndBox->isChecked() == false && sev3rdBox->isChecked() == false){
            sevRootBox->setChecked(true);
        }
    } else if (sFirstFlag == true){
        seventhInversion = 1;
        setCurSev(1);
        sevRootBox->setChecked(false);
        sev2ndBox->setChecked(false);
        sev3rdBox->setChecked(false);
    }
}

/***************************************************************\
* Name: void sevSecondToggled(bool)								*
* Parameters: bool sSecondFlag - state of seventh second		*
*													checkbox	*
* Description: When the user checks or unchecks the seventh		*
* second inversion checkbox, the value is passed to this		*
* function.	If it has been checked the value is true and the	*
* seventh inversion value is set to 2. And it makes sure the	*
* other three checkboxes get unchecked by setting them false.	*
* If it has been unchecked the value is false. It will check if *
* anything else is currently checked, and if not, it will		*
* activate the root inversion.									*					*
\***************************************************************/
void chordbox::sevSecondToggled(bool sSecondFlag){
    if (sSecondFlag == false){
        if (sevRootBox->isChecked() == false && sev1stBox->isChecked() == false && sev3rdBox->isChecked() == false){
            sevRootBox->setChecked(true);
        }
    } else if (sSecondFlag == true){
        seventhInversion = 2;
        setCurSev(2);
        sevRootBox->setChecked(false);
        sev1stBox->setChecked(false);
        sev3rdBox->setChecked(false);
    }
}

/***************************************************************\
* Name: void sevThirdToggled(bool)								*
* Parameters: bool sThirdFlag - state of seventh third checkbox	*
* Description: When the user checks or unchecks the seventh		*
* third inversion checkbox, the value is passed to this			*
* function.	If it has been checked the value is true and the	*
* seventh inversion value is set to 3. And it makes sure the	*
* other three checkboxes get unchecked by setting them false.	*
* If it has been unchecked the value is false. It will check if *
* anything else is currently checked, and if not, it will		*
* activate the root inversion.									*					*
\***************************************************************/
void chordbox::sevThirdToggled(bool sThirdFlag){
    if (sThirdFlag == false){
        if (sevRootBox->isChecked() == false && sev1stBox->isChecked() == false && sev2ndBox->isChecked() == false){
            sevRootBox->setChecked(true);
        }
    } else if (sThirdFlag == true){
        seventhInversion = 3;
        setCurSev(3);
        sevRootBox->setChecked(false);
        sev1stBox->setChecked(false);
        sev2ndBox->setChecked(false);
    }
}

/***************************************************************\
* Name: void nineRootToggled(bool)								*
* Parameters: bool nRootFlag - state of ninth root checkbox		*
* Description: When the user checks or unchecks the ninth		*
* root inversion checkbox, the value is passed to this			*
* function.	If it has been checked the value is true and the	*
* ninth inversion value is set to 0. And it makes sure the		*
* other four checkboxes get unchecked by setting them false.	*
* If it has been unchecked the value is false. It will check if *
* anything else is currently checked, and if not, it will		*
* activate the root inversion.									*					*
\***************************************************************/
void chordbox::nineRootToggled(bool nRootFlag){
    if (nRootFlag == true){
        ninthInversion = 0;
        setCurNine(0);
        nine1stBox->setChecked(false);
        nine2ndBox->setChecked(false);
        nine3rdBox->setChecked(false);
        nine4thBox->setChecked(false);
    } else if (nRootFlag == false){
        if (nine1stBox->isChecked() == false && nine2ndBox->isChecked() == false && nine3rdBox->isChecked() == false && nine4thBox->isChecked() == false){
            nineRootBox->setChecked(true);
        }
    }
}

/***************************************************************\
* Name: void nineFirstToggled(bool)								*
* Parameters: bool nFirstFlag - state of ninth first checkbox	*
* Description: When the user checks or unchecks the ninth		*
* first inversion checkbox, the value is passed to this			*
* function.	If it has been checked the value is true and the	*
* ninth inversion value is set to 1. And it makes sure the		*
* other four checkboxes get unchecked by setting them false.	*
* If it has been unchecked the value is false. It will check if *
* anything else is currently checked, and if not, it will		*
* activate the root inversion.									*					*
\***************************************************************/
void chordbox::nineFirstToggled(bool nFirstFlag){
    if (nFirstFlag == false){
        if (nineRootBox->isChecked() == false && nine2ndBox->isChecked() == false && nine3rdBox->isChecked() == false && nine4thBox->isChecked() == false){
            nineRootBox->setChecked(true);
        }
    } else if (nFirstFlag == true){
        ninthInversion = 1;
        setCurNine(1);
        nineRootBox->setChecked(false);
        nine2ndBox->setChecked(false);
        nine3rdBox->setChecked(false);
        nine4thBox->setChecked(false);
    }
}

/***************************************************************\
* Name: void nineSecondToggled(bool)							*
* Parameters: bool nSecondFlag - state of ninth second checkbox	*
* Description: When the user checks or unchecks the ninth		*
* second inversion checkbox, the value is passed to this		*
* function.	If it has been checked the value is true and the	*
* ninth inversion value is set to 2. And it makes sure the		*
* other four checkboxes get unchecked by setting them false.	*
* If it has been unchecked the value is false. It will check if *
* anything else is currently checked, and if not, it will		*
* activate the root inversion.									*					*
\***************************************************************/
void chordbox::nineSecondToggled(bool nSecondFlag){
    if (nSecondFlag == false){
        if (nineRootBox->isChecked() == false && nine1stBox->isChecked() == false && nine3rdBox->isChecked() == false && nine4thBox->isChecked() == false){
            nineRootBox->setChecked(true);
        }
    } else if (nSecondFlag == true){
        ninthInversion = 2;
        setCurNine(2);
        nineRootBox->setChecked(false);
        nine1stBox->setChecked(false);
        nine3rdBox->setChecked(false);
        nine4thBox->setChecked(false);
    }
}

/***************************************************************\
* Name: void nineThirdToggled(bool)								*
* Parameters: bool nThirdFlag - state of ninth third checkbox	*
* Description: When the user checks or unchecks the ninth		*
* third inversion checkbox, the value is passed to this			*
* function.	If it has been checked the value is true and the	*
* ninth inversion value is set to 3. And it makes sure the		*
* other four checkboxes get unchecked by setting them false.	*
* If it has been unchecked the value is false. It will check if *
* anything else is currently checked, and if not, it will		*
* activate the root inversion.									*					*
\***************************************************************/
void chordbox::nineThirdToggled(bool nThirdFlag){
    if (nThirdFlag == false){
        if (nineRootBox->isChecked() == false && nine1stBox->isChecked() == false && nine2ndBox->isChecked() == false && nine4thBox->isChecked() == false){
            nineRootBox->setChecked(true);
        }
    } else if (nThirdFlag == true){
        ninthInversion = 3;
        setCurNine(3);
        nineRootBox->setChecked(false);
        nine1stBox->setChecked(false);
        nine2ndBox->setChecked(false);
        nine4thBox->setChecked(false);
    }
}

/***************************************************************\
* Name: void nineFourthToggled(bool)							*
* Parameters: bool nThirdFlag - state of ninth fourth checkbox	*
* Description: When the user checks or unchecks the ninth		*
* fourth inversion checkbox, the value is passed to this		*
* function.	If it has been checked the value is true and the	*
* ninth inversion value is set to 4. And it makes sure the		*
* other four checkboxes get unchecked by setting them false.	*
* If it has been unchecked the value is false. It will check if *
* anything else is currently checked, and if not, it will		*
* activate the root inversion.									*					*
\***************************************************************/
void chordbox::nineFourthToggled(bool nFourthFlag){
    if (nFourthFlag == false){
        if (nineRootBox->isChecked() == false && nine1stBox->isChecked() == false && nine2ndBox->isChecked() == false && nine3rdBox->isChecked() == false){
            nineRootBox->setChecked(true);
        }
    } else if (nFourthFlag == true){
        ninthInversion = 4;
        setCurNine(4);
        nineRootBox->setChecked(false);
        nine1stBox->setChecked(false);
        nine2ndBox->setChecked(false);
        nine3rdBox->setChecked(false);
    }
}

/*****************************************************************************************\
 * Dynamics															     	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void setCurDynamic(int)									*
* Parameters: int dynVal - velocity related to seleced dynamic	*
* Description: This function is called when the user pressed a	*
* dynamic button on the GUI. Each button has a different		*
* MIDI Velocity associated with it. When the button is pressed	*	
* it calls this function and passes it the appropriate velocity *
* value. This is placed into a global variable that is used for	*
* the velocity value of every note on.							*
\***************************************************************/
void setCurDynamic(int dynVal){
    noteVelocity = dynVal;
}

/***************************************************************\
* Name: int getCurVelocity()									*
* Parameters: N/A												*
* Description: This function returns the velocity value of		*
* the currently selected dynamic.								*
\***************************************************************/
int getCurVelocity(){
    return noteVelocity;
}
/*****************************************************************************************\
 * Accidentals															     	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void virSharpPressed()									*
* Parameters: N/A												*
* Description: When the sharp button on the GUI is pressed this	*
* function is called. It sets the sharpHeld flag to true and	*
* every other accidental flag to false. This flag is checked	*
* in the key press handler to see if a sharp needs to be added. *
\***************************************************************/
void Virtual::virSharpPressed(){
    sharpHeld = true;
    flatHeld = false;
    koronHeld = false;
    soreeHeld = false;
}

/***************************************************************\
* Name: void virSharpRelease()									*
* Parameters: N/A												*
* Description: When the sharp button on the GUI is released this*
* function is called. It sets the sharpHeld flag to false so no *
* sharp will be added on a key press.							*
\***************************************************************/
void Virtual::virSharpRelease(){
    sharpHeld = false;
}

/***************************************************************\
* Name: void virFlatPressed()									*
* Parameters: N/A												*
* Description: When the flat button on the GUI is pressed this	*
* function is called. It sets the flatHeld flag to true and		*
* every other accidental flag to false. This flag is checked	*
* in the key press handler to see if a flat needs to be added. *
\***************************************************************/
void Virtual::virFlatPressed(){
    sharpHeld = false;
    flatHeld = true;
    koronHeld = false;
    soreeHeld = false;
}

/***************************************************************\
* Name: void virFlatRelease()									*
* Parameters: N/A												*
* Description: When the flat button on the GUI is released this *
* function is called. It sets the flatHeld flag to false so no  *
* flat will be added on a key press.							*
\***************************************************************/
void Virtual::virFlatRelease(){
    flatHeld = false;
}

/***************************************************************\
* Name: void virKoronPressed()									*
* Parameters: N/A												*
* Description: When the koron button on the GUI is pressed this	*
* function is called. It sets the sharpHeld flag to true and	*
* every other accidental flag to false. This flag is checked	*
* in the key press handler to see if a koron needs to be added. *
\***************************************************************/
void Virtual::virKoronPressed(){
    sharpHeld = false;
    flatHeld = false;
    koronHeld = true;
    soreeHeld = false;
}


/***************************************************************\
* Name: void virKoronRelease()									*
* Parameters: N/A												*
* Description: When the koron button on the GUI is released this*
* function is called. It sets the koronHeld flag to false so no *
* koron will be added on a key press.							*
\***************************************************************/
void Virtual::virKoronRelease(){
    koronHeld = false;
}

/***************************************************************\
* Name: void virSoreePressed()									*
* Parameters: N/A												*
* Description: When the soree button on the GUI is pressed this	*
* function is called. It sets the soreeHeld flag to true and	*
* every other accidental flag to false. This flag is checked	*
* in the key press handler to see if a soree needs to be added. *
\***************************************************************/
void Virtual::virSoreePressed(){
    sharpHeld = false;
    flatHeld = false;
    koronHeld = false;
    soreeHeld = true;
}


/***************************************************************\
* Name: void virSoreeRelease()									*
* Parameters: N/A												*
* Description: When the soree button on the GUI is released this*
* function is called. It sets the soreeHeld flag to false so no *
* soree will be added on a key press.							*
\***************************************************************/
void Virtual::virSoreeRelease(){
    soreeHeld = false;
}

/*****************************************************************************************\
 * Last Played Note																		  *
\*****************************************************************************************/
/***************************************************************\
* Name: int getLastPitch()										*
* Parameters: N/A												*
* Description: Returns the last used pitch bend value			*
\***************************************************************/
int getLastPitch(){
    return lastPitchBend;
}

/***************************************************************\
* Name: void setLastPitch(int)									*
* Parameters: int setPitch - pitch bend value					*
* Description: Sets the last used pitch bend value				*
\***************************************************************/
void setLastPitch(int setPitch){
    lastPitchBend = setPitch;
}

/***************************************************************\
* Name: int getLastNote()										*
* Parameters: N/A												*
* Description: Returns the last used note number value			*
\***************************************************************/
int getLastNote(){
    return lastPlayedNote;
}

/*****************************************************************************************\
 * Tremolo & Staccato															     	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void virStacPressed()									*
* Parameters: N/A												*
* Description: When the user pressed the stacatto button this	*
* function is called. It stops the note abruptly. It turns		*
* sustain off and then does a note off with the last played note*
\***************************************************************/
void Virtual::virStacPressed(){
    int stac12Note = (int)get12NoteNumber(lastPlayedNote);
#ifdef withConsole
    cout << "staccato\n";
#endif
    if (getVirtualSustain() == true){
        setVirtualSustain(false);

        isStac = true;
        if (getDrumStatus() == true){
            fluid_synth_noteoff(keySynth, 9, stac12Note);
        } else {
            if (lastPlayedNote % 2 != 0){
                fluid_synth_noteoff(keySynth, 1, stac12Note);
            } else {
                fluid_synth_noteoff(keySynth, 0, stac12Note);
            }
        }
    }

}

/***************************************************************\
* Name: void virStacreleased()									*
* Parameters: N/A												*
* Description: When the user releases the stacatto button this	*
* function is called. It turns the sustain back on.				*
\***************************************************************/
void Virtual::virStacReleased(){
    if (isStac == true){
        isStac = false;
        setVirtualSustain(true);
    }
}

/***************************************************************\
* Name: void virTremoloPressed()								*
* Parameters: N/A												*
* Description: When the user presses the tremolo button this	*
* function is called. It sets the tremolo flag true, and creates*
* a background thread that the tremolo function can run in.		*
\***************************************************************/
void Virtual::virTremoloPressed(){
    if (getVirtualSustain() == true){
        setVirtualSustain(false);
        susWasChanged = true;
    }

    isTremolo = true;
    virSS.end = false;
    int createRet = pthread_create(&vir_thread, NULL, vir_check_thread, (void*) &virSS);
    if (createRet == 0){
#ifdef withConsole
        cout << "Tremolo thead created.\n";
#endif
    }
}

/***************************************************************\
* Name: void virTremoloReleased()								*
* Parameters: N/A												*
* Description: When the user releases the tremolo button this	*
* function is called. It sets the tremolo and thread flags to	*
* false and then ends the tremolo thread.						*
\***************************************************************/
void Virtual::virTremoloReleased(){
    isTremolo = false;
    virSS.end = true;
    int joinRet = pthread_join(vir_thread, NULL);
    if (joinRet == 0){
#ifdef withConsole
        cout << "Tremolo thread ended.\n";
#endif
    }
    trem12Note = 0;

    keySynth = getVirtualSynth();
    fluid_synth_noteoff(keySynth, 0, trem12Note);
    fluid_synth_noteoff(keySynth, 1, trem12Note);
    fluid_synth_noteoff(keySynth, 2, trem12Note);
    fluid_synth_noteoff(keySynth, 3, trem12Note);

    if (susWasChanged == true){
        setVirtualSustain(true);
        susWasChanged = false;
    }
}

/***************************************************************\
* Name: void vir_check_thread(void *)							*
* Parameters: void * ptr - void pointer to custom parameter		*
* Description: This is the function that runs in the tremolo	*
* background thread. It runs in a loop until the thread is ended*
* and plays the last played note over and over with 100ms		*
* between each note.											*
\***************************************************************/
void *vir_check_thread(void *ptr){
    keySynth = getVirtualSynth();
    while(((START_STOP*)ptr)->end == false){
        while (isTremolo == true && trem12Note != 0){
            if (getDrumStatus() == true){
                fluid_synth_noteon(keySynth, 9, trem12Note , noteVelocity);
                fluid_synth_pitch_bend(keySynth, 9, tremPitchBend);
            } else {
                if (lastPlayedNote % 2 != 0){
                    fluid_synth_noteon(keySynth, 2, trem12Note , noteVelocity);
                    fluid_synth_pitch_bend(keySynth, 2, tremPitchBend);
                } else {
                    fluid_synth_noteon(keySynth, 3, trem12Note , noteVelocity);
                    fluid_synth_pitch_bend(keySynth, 3, tremPitchBend);
                }
            }
#ifdef windows
            Sleep(100);
#else
            usleep(100000);
#endif
            if (isTremolo == false){
                if (getDrumStatus() == true){
                    fluid_synth_noteoff(keySynth, 9, trem12Note);
                } else {
                    if (lastPlayedNote % 2 != 0){
                        fluid_synth_noteoff(keySynth, 2, trem12Note);
                    } else {
                        fluid_synth_noteoff(keySynth, 3, trem12Note);
                    }
                }
            }
        }
    }
    return NULL;
}

/*****************************************************************************************\
 * Misc																   	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void setFreqWindowFlag(bool)							*
* Parameters: freqWinFlag - value of flag						*
* Description: This function sets the global variable			*
* indicating if the freq box is open.							*
\***************************************************************/
void setFreqWindowFlag(bool freqWinFlag){
    isFreqWindow = freqWinFlag;
}
