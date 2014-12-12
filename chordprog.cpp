#include "StdAfx.h"
#include "chordprog.h"
#include "chordbox.h"
#include "virtual.h"
#include "conversion.h"
#include "mainwindowimpl.h"
#include "recording.h"

#include <qqueue.h>

/****************************************************************************************\
* Chord Progression Variables			  													 *
\****************************************************************************************/	
QQueue<QString> chordQueue;
QString tempChord;
fluid_synth_t *chordProgSynth;
MainWindowImpl *chordProgMe;
Virtual *chordVir;
chordbox *chordProgBox;

START_STOP chordSS;
pthread_t chordThread;

bool isChordPlaying = false;

/****************************************************************************************\
* Chord Progression Queue Functions			  										 *
\****************************************************************************************/	
/***************************************************************\
* Name: saveChordNote(unsigned int, unsigned int, unsigned int) *
* Parameters: cNote - note to save								*
*			cPitch - pitch bend to save							*		
			cVel - velocity to save								*
* Description: When this function is called it is passed a		*
* note number, pitch bend and velocity value to convert into a	*
* QString with a space between each value. This is a note of a	*
* chord in a chord progression. It is immediatley queued up
* afterward. 
\***************************************************************/
void saveChordNote(unsigned int cNote, unsigned int cPitch, unsigned int cVel){
    QString tempNum;

    tempNum.setNum(cNote);
    tempChord.append(tempNum + " ");
    tempNum.setNum(cPitch);
    tempChord.append(tempNum + " ");
    tempNum.setNum(cVel);
    tempChord.append(tempNum + " ");
}

/***************************************************************\
* Name: saveChordLastNote(unsigned int, unsigned int,			*
*										unsigned int)			*
* Parameters: cNote - note to save								*
*			cPitch - pitch bend to save							*		
*			cVel - velocity to save								*
* Description: When this function is called it is passed a		*
* note number, pitch bend and velocity value to convert into a	*
* QString with a space between each value. This is the last note*
* of a chord in a chord progression. It is immediatley queued up*
* afterward. Since it is the last note it does not put a space  *
* after the final value.										*
\***************************************************************/
void saveChordLastNote(unsigned int cNote, unsigned int cPitch, unsigned int cVel){
    QString tempNum;

    tempNum.setNum(cNote);
    tempChord.append(tempNum + " ");
    tempNum.setNum(cPitch);
    tempChord.append(tempNum + " ");
    tempNum.setNum(cVel);
    tempChord.append(tempNum);
}

/***************************************************************\
* Name: queueChord()											*
* Parameters: N/A												*
* Description: This function takes the last saved chord in the	*
* tempChord QString and queues it in the chordQueue. Every chord*
* in the queue is part of a progression.						*
\***************************************************************/
void queueChord(){
    chordQueue.enqueue(tempChord);
}

/***************************************************************\
* Name: newChord()												*
* Parameters: N/A												*
* Description: After every chord is queued, the tempChord		*
* QString must be cleared by calling this function				*
\***************************************************************/
void newChord(){
    tempChord.clear();
}

/***************************************************************\
* Name: chordClearProg()										*
* Parameters: N/A												*
* Description: When the user presses the 'CLEAR' button on the	*
* chord box GUI, this function is called. It dequeues items in	*
* the chord queue until the queue is empty.						*
\***************************************************************/
void chordbox::chordClearProg(){
    while (!chordQueue.isEmpty()){
        chordQueue.dequeue();
    }
}

/***************************************************************\
* Name: chordUndoProg()											*
* Parameters: N/A												*
* Description: When the user presses the 'UNDO' button on the	*
* chord box, this function is called. It calls another function	*
* that isn't a memeber, that handles the undoing.				*
\***************************************************************/
void chordbox::chordUndoProg(){
    undoChordProg();
}

/***************************************************************\
* Name: undoChordProg()											*
* Parameters: N/A												*
* Description: When this function is called it removes the last	*
* placed item in the queue. dequeue() can't be used because it	*
* removes an item from the head of the queue, FIFO style.		*
* removeLast() dequeues an item from the TAIL of the queue, aka	*
* the last thing placed in the queue.							*
\***************************************************************/
void undoChordProg(){
    if(chordQueue.empty() == false){
        chordQueue.removeLast();
    }
}

/****************************************************************************************\
* Chord Progression Play Functions			  											 *
\****************************************************************************************/	
/***************************************************************\
* Name: chordPlayProg()											*
* Parameters: N/A												*
* Description: When the user presses the 'PLAY' button on the	*
* chord box gui, this function is called. It checks the state of*
* chord progression playback, and either starts or stops the	*
* playback. Since the playback is done in a while loop, it locks*
* the GUI unless done in a background thread. This function		*
* either starts or stops that thread, and changes the GUI/flags	*
* accordingly.													*
\***************************************************************/
void chordbox::chordPlayProg(){
    if (isChordPlaying == false){
        chordSS.end = false;
        int createRet = pthread_create(&chordThread, NULL, chordPlayThread, (void*) &chordSS);
        if (createRet == 0){
#ifdef withConsole
            cout << "Chord thead created.\n";
#endif
            isChordPlaying = true;
            chordPlayBtn->setIcon(QIcon(":/icons/stop.png"));
            chordPlayBtn->setText("Stop");
        }
    } else if (isChordPlaying == true){
        chordSS.end = true;
        int joinRet = pthread_join(chordThread, NULL);
        if (joinRet == 0){
#ifdef withConsole
            cout << "Chord thread ended.\n";
#endif
            isChordPlaying = false;
            chordPlayBtn->setIcon(QIcon(":/icons/play.png"));
            chordPlayBtn->setText("Play");
        }
    }
}

/***************************************************************\
* Name: chordPlayThread(void *ptr)								*
* Parameters: *ptr - pointer to custom parameter				*
* Description: This is the function that is run when the		*
* background thread is started. It calls the playback function, *
* which handles the actual playback, adjusts the GUI and flags	*
* accordingly and then exits the thread.						*
\***************************************************************/
void *chordPlayThread(void *ptr){
    chordProgBox = getChordBoxPtr();
    playChordProg();
    isChordPlaying = false;
    chordProgBox->chordPlayBtn->setIcon(QIcon(":/icons/play.png"));
    chordProgBox->chordPlayBtn->setText("Play");
    pthread_exit(NULL);
    return NULL;
}

/***************************************************************\
* Name: playChordProg()											*
* Parameters: N/A												*
* Description: When this function is called it plays back the	*
* queued chord progression. First, it enters a while loops that *
* dequeues a chord from the queue one by one. For each chord	*
* dequeued, it splits the QString with all the values into a	*
* QStringList separated by a space. Then it enters a while loop	*
* that goes through each member of the QStringList, converts it *
* to an unsigned integer, and places it into a new data queue.	*
* Each item in this queue is a single value from the chord, note*
* number, pitch bend or velocity. After that queue is filled	*
* with the values of a chord, it then begins to dequeue them	*
* value by value. Everytime it dequeues a value, it places it	*
* into a 3 wide unsigned int array, and increases a count		*
* variable. Every 3 values it will process a Note On and Pitch	*
* Bend event. After every value of the chord is processed, it	*
* will be playing. Then it sleeps for 1 second, and does the	*
* same thing for Note Off. This means the chord will sound for 1*
* second. At the beginning, the full chord queue was saved into	*
* a temp queue, and at the end the temp queue is copied into	*
* the chord queue. This is because dequeue actually removes the	*
* item from the queue permanently.								*
\***************************************************************/
void playChordProg(){
    QQueue<QString> tempQueue;
    QQueue<unsigned int> dataQueue, tempDataQueue;
    QString dequeueChord, tempValue;
    QStringList chordNoteList;
    QByteArray chordBA;
    char * tempChordData;
    int dataCount;
    unsigned int chordData[3], chordOffData[3];
    unsigned int chord12num;

    chordProgSynth = getVirtualSynth();
    chordProgBox = getChordBoxPtr();

    //copies full chord queue into tempQueue
    tempQueue = chordQueue;

    //this loop dequeues the QString containing a full chord
    while (!chordQueue.isEmpty() && chordSS.end == false){
        dequeueChord = chordQueue.dequeue();
        chordNoteList = dequeueChord.split(" ");
        //this loop enqueues each value from the QString into an unsigned int queue
        while (!chordNoteList.isEmpty()){
            tempValue = chordNoteList.takeFirst();
            chordBA = tempValue.toLocal8Bit();
            tempChordData = chordBA.data();
            dataQueue.enqueue((unsigned int)atoi(tempChordData));
        }

#ifdef withConsole
        cout << "\n";
#endif

        dataCount = 0;

        //this loop processes the chord values and handles MIDI Note On & Pitch Bend Events
        while (!dataQueue.isEmpty()){
            chordData[dataCount] = dataQueue.dequeue();
            tempDataQueue.enqueue(chordData[dataCount]);
            dataCount++;
            if (dataCount == 3){
                chord12num = get12NoteNumber(chordData[0]);
#ifdef withConsole
                cout << "Note: " << chord12num << "\n";
#endif
                if (chordData[0] % 2 != 0){
                    fluid_synth_noteon(chordProgSynth, 1, chord12num, chordData[2]);
                    fluid_synth_pitch_bend(chordProgSynth, 1, chordData[1]);
                } else {
                    fluid_synth_noteon(chordProgSynth, 0, chord12num, chordData[2]);
                    fluid_synth_pitch_bend(chordProgSynth, 0, chordData[1]);
                }
                dataCount = 0;
            }
        }
#ifdef windows
        Sleep(1000);
#else
        usleep(1000000);
#endif

        dataCount = 0;

        //this loop processes the chord values and handles MIDI Note Off Events
        while (!tempDataQueue.isEmpty()){
            chordOffData[dataCount] = tempDataQueue.dequeue();
            dataCount++;

            if (dataCount == 3){
                chord12num = get12NoteNumber(chordOffData[0]);
#ifdef withConsole
                cout << "Note: " << chord12num << "\n";
#endif
                if (chordOffData[0] % 2 != 0){
                    fluid_synth_noteoff(chordProgSynth, 1, chord12num);
                } else {
                    fluid_synth_noteoff(chordProgSynth, 0, chord12num);
                }
                dataCount = 0;
            }

        }
    }

    //copies full chord queue in tempQueue back into chordQueue
    chordQueue = tempQueue;
}

/****************************************************************************************\
* Chord Progression Save Functions			  											 *
\****************************************************************************************/	
/***************************************************************\
* Name: chordSaveProg()											*
* Parameters: N/A												*
* Description: When the user presses the 'SAVE' button on the	*
* chord box GUI, this function is called. It calls the function	*
* that handles the actual saving of the chord progression into	*
* a MIDI file													*
\***************************************************************/
void chordbox::chordSaveProg(){
    saveChordProg();
}

/***************************************************************\
* Name: saveChordProg()											*
* Parameters: N/A												*
* Description: When this funciton is called it will save the	*
* queued chord progression into a specified *.mid file.			*
* First, it enters a while loops that dequeues a chord from the *
* queue one by one. For each chord dequeued, it splits the		*
* QString with all the values into a QStringList separated by a	*
* space. Then it enters a while loop that goes through each		*
* member of the QStringList, converts it to an unsigned integer,*
* and places it into a new data queue. Each item in this queue	*
* is a single value from the chord, note number, pitch bend or	*
* velocity. After that queue is filled with the values of a		*
* chord, it then begins to dequeue them value by value.			*
* Everytime it dequeues a value, it places it into a 3 wide		*
* unsigned int array, and increases a count	 variable. Every 3	*
* values it will process a Write Note On and Write Pitch Bend	*
* event. After every value of the chords note On & pitch bend	*
* messages will be saved. Then it does the same thing for Write *
* Note Off. The delta time between chords is always 1 second.	*
* This means the chord will sound for 1 second. At the			*
* beginning, the full chord queue was saved into a temp queue,	*
* and at the end the temp queue is copied into the chord queue. *
* This is because dequeue actually removes the item from the	*
* queue permanently. Recording is activated by setting the		*
* chord flag to true, which causes delta times between chords	*
* to be 1 second, and then calling recordOnPressed(). Chord flag*
* must be set to false afterwards.								*
\***************************************************************/
void saveChordProg(){
#ifdef freeVersion
    QMessageBox::information(0, "Requires Paid Version", "This feature is not included in the free version of the vTar");
#else
    QQueue<QString> tempQueue;
    QQueue<unsigned int> dataQueue, tempDataQueue;
    QString dequeueChord, tempValue;
    QStringList chordNoteList;
    QByteArray chordBA;
    char * tempChordData;
    int dataCount;
    unsigned int chordData[3], chordOffData[3];
    unsigned int chord12num;
    bool firstNote = true;

    chordVir = getVirtualPointer();

    if (chordQueue.empty() == false){

        chordProgSynth = getVirtualSynth();
        chordProgMe = getWindowPointer();

        setChordFlag(true);
        chordProgMe->recordOnPressed();

        if (recordingOn() == true && isVirRec() == false) {
            while (!chordQueue.isEmpty()){
                dequeueChord = chordQueue.dequeue();
                tempQueue.enqueue(dequeueChord);
                chordNoteList = dequeueChord.split(" ");
                while (!chordNoteList.isEmpty()){
                    tempValue = chordNoteList.takeFirst();
                    chordBA = tempValue.toLocal8Bit();
                    tempChordData = chordBA.data();
                    dataQueue.enqueue((unsigned int)atoi(tempChordData));
                }

                dataCount = 0;

                while (!dataQueue.isEmpty()){
                    chordData[dataCount] = dataQueue.dequeue();
                    tempDataQueue.enqueue(chordData[dataCount]);
                    dataCount++;
                    if (dataCount == 3){
                        chord12num = get12NoteNumber(chordData[0]);
                        if (firstNote == true){
                            writeNoteOn(chord12num, chordData[2], 0);
                            firstNote = false;
                        } else {
                            writeChordOn(chord12num, chordData[2]);
                        }
                        writePitchBend(chordData[1], 0);
                        dataCount = 0;
                    }
                }
                firstNote = true;

                dataCount = 0;

                while (!tempDataQueue.isEmpty()){
                    chordOffData[dataCount] = tempDataQueue.dequeue();
                    dataCount++;

                    if (dataCount == 3){
                        chord12num = get12NoteNumber(chordOffData[0]);
                        if (firstNote == true){
                            writeNoteOff(chord12num, chordOffData[2], 0);
                            firstNote = false;
                        } else {
                            writeChordOff(chord12num, chordOffData[2]);
                        }
                        dataCount = 0;
                    }

                }
                firstNote = true;
            }
#ifdef withConsole
            cout << "Successfully saved chord progression.\n";
#endif

            chordQueue = tempQueue;

            chordProgMe->recordOffPressed();
            setChordFlag(false);
        } else {
#ifdef withConsole
            cout << "Recording not on or already recording\n";
#endif
        }
    }
#endif
}
