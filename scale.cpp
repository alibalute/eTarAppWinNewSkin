#include "StdAfx.h"
#include "scale.h"
#include "conversion.h"

/*************************************************\
 * Scale Variables                               *
\*************************************************/
const int scaleArray[16][7] =
{
    {4, 4, 2, 4, 4, 4, 2},	//major
    {4, 2, 4, 4, 2, 6, 2},	//minor
    {3, 3, 4, 4, 2, 4, 4},  //shoor
    {3, 5, 2, 4, 2, 4, 4},  //homayun
    {3, 4, 3, 4, 3, 4, 3},	//segah
    {3, 5, 2, 4, 3, 5, 2},	//chargah
    {4, 2, 4, 4, 2, 4 ,4},  //natural minor
    {4, 2, 4, 4, 4, 4, 2},  //melodic minor
    {4, 2, 4, 4, 2, 6, 2},	//harmonic minor
    {4, 4, 2, 4, 4, 4, 2},  //ionian
    {4, 2, 4, 4, 4, 2, 4},  //dorian
    {2, 4, 4, 4, 2, 4, 4},  //phrygian
    {4, 4, 4, 2, 4, 4, 2},  //lydian
    {4, 4, 2, 4, 4, 2, 4},  //mixolydian
    {4, 2, 4, 4, 2, 4, 4},  //aeolian
    {2, 4, 4, 2, 4, 4, 4},  //locrian

};

const int keySigValues[16][24] = 
{
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0}, //major
    {-3, 0,	4, 0, -1, 0, 6,	0, 1, 0, -4, 0,	3, 0, -2, 0, 5, 0, 0, 0, -5, 0, 2, 0}, //minor
    {-3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0, 0, 0, -5, 0, 2, 0}, //shoor
    {-3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0, 0, 0, -5, 0, 2, 0}, //humayun
    {0, 2, 0, -3, 0, 4,	0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0, 0, 0, -5}, //segah
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //chargah
    {-3, 0,	4, 0, -1, 0, 6,	0, 1, 0, -4, 0,	3, 0, -2, 0, 5, 0, 0, 0, -5, 0, 2, 0},  //natural minor
    {-3, 0,	4, 0, -1, 0, 6,	0, 1, 0, -4, 0,	3, 0, -2, 0, 5, 0, 0, 0, -5, 0, 2, 0},  //melodic minor
    {-3, 0,	4, 0, -1, 0, 6,	0, 1, 0, -4, 0,	3, 0, -2, 0, 5, 0, 0, 0, -5, 0, 2, 0},	//harmonic minor
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //ionian
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //dorian
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //phrygian
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //lydian
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //mixolydian
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //aeolian
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //locrian

};

const int lowestNote = 72;
unsigned int noteBuffer;

QVector<QVector<int> > noteArray(1, QVector<int>(32));
QVector<bool> scaleFlag(1, false);
QVector<int> curScaleIndex(1, 0);
QVector<int> curTonicIndex(1, 0);

MainWindowImpl *scaleMe;

/****************************************************************************************\
* Scale Quantization Functions														     *
\****************************************************************************************/
/***************************************************************\
* Name: scaleSelected(int)									    *
* Parameters: int scaleSelect - the selected scale index value  *
* Description: When the user selects a scale from the drop down *
* menu this function will take that index value, look up the	*
* corresponding values at that row in a multidimensional array, *
* and will another array with those values. This second array	*
* is used when scale quantization is active.					*
\***************************************************************/
void MainWindowImpl::scaleSelected(int scaleSelection) {
    QString currentScale, currentTonic;
    int i = 0;
    int scaleCount = 7;
    int eNum = 0;

    if (isConcertMode() == true) {
#ifndef mini6410
        QString eName = MainWindowImpl::scalDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    int tonicSelection = curTonicIndex[eNum];
    curScaleIndex[eNum] = scaleSelection;

    currentScale = MainWindowImpl::scaleSelect->currentText();
    currentTonic = MainWindowImpl::tonicSelect->currentText();
    MainWindowImpl::profileCurScale->setText(currentScale);
    MainWindowImpl::profileCurTonic->setText(currentTonic);

    //the first note is 72 (the lowest note) + the offset from tonic selection
    noteBuffer = lowestNote + tonicSelection;

    //do while scaleCount < 14 because it starts at 7, so 1 octave
    do {
        if (noteBuffer >= 96 ) { //within the playable range
            noteArray[eNum][scaleCount] = noteBuffer;   //put into array
            noteBuffer = noteBuffer + scaleArray[scaleSelection][i%7];  //move to next note
            scaleCount++;
            i++;
        } else {
            noteBuffer = noteBuffer + scaleArray[scaleSelection][i%7];  //move to next note
            i++;
        }
    }while (scaleCount < 14);

    //fills up an octave before
    for (int i = 0; i < 7; i++) {
        noteArray[eNum][i] = noteArray[eNum][i+7] - 24;
    }

    //takes the first octave and determines the rest of the notes
    // 7 - 25 will fill the rest of the array
    for (int j = 7; j < 25; j++) {
        //adds 24 to get an octave above
        noteArray[eNum][j+7] = noteArray[eNum][j] + 24;
    }
}

/***************************************************************\
* Name: tonicSelected(int)									    *
* Parameters: int tonicSelect - the selected tonic index value  *
* Description: When the user selects a tonic from the drop down *
* menu this function will take that index value, look up the	*
* corresponding values at that row in a multidimensional array, *
* and will another array with those values. This second array	*
* is used when scale quantization is active.					*
\***************************************************************/
void MainWindowImpl::tonicSelected(int tonicSelection) {
    QString currentScale, currentTonic;
    int i = 0;
    int scaleCount = 7;
    int eNum = 0;

    if (isConcertMode() == true) {
#ifndef mini6410
        QString eName = MainWindowImpl::scalDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    int scaleSelection = curScaleIndex[eNum];
    curTonicIndex[eNum] = tonicSelection;

    currentScale = MainWindowImpl::scaleSelect->currentText();
    currentTonic = MainWindowImpl::tonicSelect->currentText();
    MainWindowImpl::profileCurScale->setText(currentScale);
    MainWindowImpl::profileCurTonic->setText(currentTonic);

    //finds where to start the array from based on tonic note
    noteBuffer = lowestNote + tonicSelection;

    do {
        if (noteBuffer >= 96 ) {   //if our note is within the acceptable range
            noteArray[eNum][scaleCount] = noteBuffer;    //fill the array
            noteBuffer = noteBuffer + scaleArray[scaleSelection][i%7];     //move to next increment
            scaleCount++;
            i++;
        } else {
            noteBuffer = noteBuffer + scaleArray[scaleSelection][i%7];
            i++;
        }
    }while (scaleCount < 14);   //fill the first octave

    //fill the previous octave to prevent errors when the note is low
    for (int i = 0; i < 7; i++) {
        noteArray[eNum][i] = noteArray[eNum][i+7] - 24;
    }

    //takes the first octave and determines the rest of the notes
    //7 - 25 because our array is 32 positions long
    for (int j = 7; j < 25; j++) {
        //adds 24 to get an octave above
        noteArray[eNum][j+7] = noteArray[eNum][j] + 24;
    }
}

/***************************************************************\
* Name: quantizeToScale(unsigned int)						    *
* Parameters: unsigned int noteNum - note number to quantize	*
* Description: This function accepts a note number, checks each *
* position of the scale array to find if the received note		*
* number is equal to any of notes in the scale, and if not,     *
* finds where it fits, and returns the next closest note in the *
* scale.														*
\***************************************************************/
unsigned int quantizeToScale(unsigned int noteNum, int btNum) {
    unsigned int tempNote;

    //goes through the whole array
    for (int m = 0; m < 32; m++) {
        //if the note played is between two notes, or equal to the higher note
        if (noteNum > noteArray[btNum][m] && noteNum <= noteArray[btNum][m+1]) {
            tempNote = noteArray[btNum][m+1]; //new note is the higher note
        } else if (noteNum == noteArray[btNum][m]) {  //if equal to the lower note
            tempNote = noteArray[btNum][m];  //new note is lower note
        }
    }
    return tempNote;
}

/***************************************************************\
* Name: fillScale(int)											*
* Parameters: int tmpIndex - the selected scale index value		*
*			int btNum - vector position to fill					*
* Description: This function will fill a new vector element with*
* the scale values for index tmpIndex							*
\***************************************************************/
void fillScale(int tmpIndex, int btNum){
    QString currentScale, currentTonic;
    int i = 0;
    int scaleCount = 7;
    int eNum = 0;

    int tonicSelection = curTonicIndex[btNum];
    curScaleIndex[btNum] = tmpIndex;

    //the first note is 72 (the lowest note) + the offset from tonic selection
    noteBuffer = lowestNote + tonicSelection;

    //do while scaleCount < 14 because it starts at 7, so 1 octave
    do {
        if (noteBuffer >= 96 ) { //within the playable range
            noteArray[btNum][scaleCount] = noteBuffer;   //put into array
            noteBuffer = noteBuffer + scaleArray[tmpIndex][i%7];  //move to next note
            scaleCount++;
            i++;
        } else {
            noteBuffer = noteBuffer + scaleArray[tmpIndex][i%7];  //move to next note
            i++;
        }
    }while (scaleCount < 14);

    //fills up an octave before
    for (int i = 0; i < 7; i++) {
        noteArray[btNum][i] = noteArray[btNum][i+7] - 24;
    }

    //takes the first octave and determines the rest of the notes
    // 7 - 25 will fill the rest of the array
    for (int j = 7; j < 25; j++) {
        //adds 24 to get an octave above
        noteArray[btNum][j+7] = noteArray[btNum][j] + 24;
    }
}

/***************************************************************\
* Name: scaleToggle()										    *
* Parameters: ---												*
* Description: This function toggles scale quantization on      *
* or off and reflects that in the GUI.							*					
\***************************************************************/
void MainWindowImpl::scaleToggle()
{
    int eNum = 0;

    if (isConcertMode() == true) {
#ifndef mini6410
        QString eName = MainWindowImpl::scalDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    scaleFlag[eNum] = !scaleFlag[eNum];
    if (scaleFlag[eNum] == false) {
        MainWindowImpl::scaleToggleLbl->setText("Scale Quantization: Off");
#ifndef mini6410
        MainWindowImpl::curQuantizeLbl->setText("Off");
#endif
    } else if (scaleFlag[eNum] == true) {
        MainWindowImpl::scaleToggleLbl->setText("Scale Quantization: On ");
#ifndef mini6410
        MainWindowImpl::curQuantizeLbl->setText("On");
#endif
    }
}

void MainWindowImpl::setScale(bool scaleOnOff){
    scaleFlag[0] = scaleOnOff;
    if (scaleFlag[0] == false) {
        MainWindowImpl::scaleToggleLbl->setText("Scale Quantization: Off");
#ifndef mini6410
        MainWindowImpl::curQuantizeLbl->setText("Off");
#endif
    } else if (scaleFlag[0] == true) {
        MainWindowImpl::scaleToggleLbl->setText("Scale Quantization: On ");
#ifndef mini6410
        MainWindowImpl::curQuantizeLbl->setText("On");
#endif
    }
}

/***************************************************************\
* Name: scaleOn()												*
* Parameters: N/A												*
* Description: This function will return the status of the		*
* Scale On flag. It is used by other functions to obtain the	*
* status of the scale quantization feature.						*
\***************************************************************/
bool scaleOn(int btNum){
    if (scaleFlag[btNum] == true){
        return true;
    } else {
        return false;
    }
}

/***************************************************************\
* Name:	getScaleStatus()										*
* Parameters: N/A												*
* Description: This function is called when the user selects a	*
* new device from the drop down menu on the scale page. It		*
* will update the scale GUI with the currently selected			*
* options for that device.										*
\***************************************************************/
void MainWindowImpl::getScaleStatus(){
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::scalDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    MainWindowImpl::scaleSelect->setCurrentIndex(curScaleIndex[eNum]);
    MainWindowImpl::tonicSelect->setCurrentIndex(curTonicIndex[eNum]);

    if (scaleFlag[eNum] == false) {
        MainWindowImpl::scaleToggleLbl->setText("Scale Quantization: Off");
#ifndef mini6410
        MainWindowImpl::curQuantizeLbl->setText("Off");
#endif
    } else if (scaleFlag[eNum] == true) {
        MainWindowImpl::scaleToggleLbl->setText("Scale Quantization: On ");
#ifndef mini6410
        MainWindowImpl::curQuantizeLbl->setText("On");
#endif
    }
}

/***************************************************************\
* Name: getKeySigValue											*
* Parameters: btNum - vector position to look in				*
* Description: Returns the current key signature value for		*
* the current scale and tonic at the provided position. Used for*
* recording and setting an appropriate key signature.			*
\***************************************************************/
int getKeySigValue(int btNum){
    return keySigValues[curScaleIndex[btNum]][curTonicIndex[btNum]];
}

/****************************************************************************************\
* Profile Load Functions		     												     *
\****************************************************************************************/
/***************************************************************\
* Name: loadProfileScaleTonic(char*, char*)					    *
* Parameters: char* loadScale - name of scale from profile		*
* char* loadTonic - name of tonic from profile					*
* Description: When the user selects a profile to load, this	*
* function is called and passed the Scale & Tonic values for	*
* Scale Quantization. It uses these values and loads the		*
* appropriate settings.	It uses two functions to get the index	*
* value of both the Scale and Tonic and then sets the Current	*
* Index of the related drop down menus to those values. This	*
* will initiate a signal to the appropriate slot, and			*
* effectively the appropriate scale quantization will be set.	*
\***************************************************************/
void loadProfileScaleTonic(char* loadScale, char* loadTonic){
    scaleMe = getWindowPointer();

    int eNum = 0;

    if (scaleMe->isConcertMode() == true){
#ifndef mini6410
        QString eName = scaleMe->profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    int scaleIndex = getScaleIndex(loadScale);
    int tonicIndex = noteNameToIndex(loadTonic);

    scaleMe->scaleSelect->setCurrentIndex(scaleIndex);
    scaleMe->tonicSelect->setCurrentIndex(tonicIndex);

    curScaleIndex[eNum] = scaleIndex;
    curTonicIndex[eNum] = tonicIndex;

    scaleMe->profileCurScale->setText(getScaleName(scaleIndex));
    scaleMe->profileCurTonic->setText(getTonicName(tonicIndex));

}

/***************************************************************\
* Name: updateScaleProfile										*
* Parameters: N/A												*
* Description: Updates all the labels on the profile page with	*
* the current scale settings for the selected device on the		*
* profile page.													*
\***************************************************************/
void MainWindowImpl::updateScaleProfile(){
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    MainWindowImpl::profileCurScale->setText(getScaleName(curScaleIndex[eNum]));
    MainWindowImpl::profileCurTonic->setText(getTonicName(curTonicIndex[eNum]));
}

/****************************************************************************************\
* Vector Functions		     															*
\****************************************************************************************/
/***************************************************************\
* Name:void newScaleVectorElement								*
* Parameters: N/A												*
* Description: This function will resize all vectors used in	*
* scale.cpp to be 1 element larger. If the vector needs a		*
* default value, that value is passed to it though append().	*
\***************************************************************/
void newScaleVectorElement(){
    scaleFlag.append(false);
    curScaleIndex.append(0);
    curTonicIndex.append(0);
    noteArray.resize(noteArray.size() + 1);
    noteArray[noteArray.size() - 1].resize(32);
    fillScale(0, noteArray.size() - 1);
}

/***************************************************************\
* Name: void delScaleVectorElement							    *
* Parameters: int vPos - vector position						*
* Description: This function will remove the element at position*
* vPos in all vectors used by scale.cpp							*
\***************************************************************/
void delScaleVectorElement(int vPos){
    scaleFlag.remove(vPos);
    curScaleIndex.remove(vPos);
    curTonicIndex.remove(vPos);
    noteArray.remove(vPos);
}

/***************************************************************\
* Name:	void delScaleVector									    *
* Parameters: N/A												*
* Description: This function will clear all vectors used in		*
* scale.cpp and release all memory used by them.			*
\***************************************************************/
void delScaleVector(){
    scaleFlag.clear();
    curScaleIndex.clear();
    curTonicIndex.clear();
    noteArray.clear();
}
