#include "StdAfx.h"
#include "tuning.h"
//#include "libusb2.h"
#include "bluetooth.h"
#include "winmm.h"
#include "conversion.h"
#ifdef virtualEtar
    #include "virtual.h"
#endif

/*************************************************\
 * Base Table									  *
\*************************************************/
const unsigned char baseTable[40][4] = {
    { C4,  G3,  C4,  C3},
    { C4,  G3,  C4,  F3},
    { C4,  G3,  D4,  D3},
    { C4,  F3,  C4,  C3},
    { C4,  G3,  A3,  D3},
    { C4,  F3,  AS4, AS3},  //tork sib
    { C4,  G3,  AS4,  F3},
    { C4,  F3,  DS4,  DS3},  //tork mib
    { C4,  G3,  GSs3,  D3},  
    { C4,  F3,  G3,  C3},          //homayoon la koron
    { C4,  F3,  FSs3,  DS3},  //homayoon sol koron
    { C4,  C4,  G3,  G3},  //tanboor
    { C4,  C4,  F3,  F3},   //tanboor
    { D4,  A3,  E3,  B2},   //oud
    { C4,  G3,  D3,  A2},   //oud
    { A4,  E4,  D4,  A3},  //pipa
    { A4,  E4,  C4,  G3},  //ukelele
    { A4,  D4,  G3,  C3},  //4-banjo
    { E4,  B3,  G3,  D3},  //4-banjo
    { D4,  B3,  G3,  C3},  //5-banjo
    { C4,  C4,  G3,  C3},   //5-banjo
    { D4,  A3,  FS3,  D3},  //5-banjo
    { E4,  CS4,  A3,  DS3},//5-banjo
    { D4,  B3,  G3,  D3},  //5-banjo
    { E4,  A3,  D3,  G2}, //mandoline
    { G4,  D3,  A4,  E3},//bass guitar
    { E5,  A4,  D4,  G3},//violin
    { A4,  D4,  G3,  C3},//viola
    { A3,  D3,  G2,  G2},//cello
    { A4,  D4,  G3,  G3},//bozuk
    { A4,  D4,  E3,  E3},//asik
    { A4,  D4,  FS3,  FS3},//misket
    { D4,  G3,  A2,  A2},//baglama
    { F4,  D4,  A3,  A3},//mustizat
    { G4,  A3,  A2,  A2},//abdal
    { A4,  D4,  D3,  D3},//zurna
    { E4,  A3,  A2,  A2},//husseini
    { F4,  A3,  A2,  A2},//acemasiran
    { FS4,  A3,  A2,  A2},//huzzam
    { C4,  G3,  D3,  D3},//azari sazi

};
/*  //replaced this table with  octave = note#/24 - 1
const int baseOctaves[3][4] = 
{
    {4, 3, 4, 3},
    {3, 3, 4, 3},
    {3, 3, 3, 4}
};
*/

QVector<QString> sOneCurNote(1, "C");
QVector<QString> sOneCurOct(1, "4");
QVector<QString> sTwoCurNote(1, "G");
QVector<QString> sTwoCurOct(1, "3");
QVector<QString> sThreeCurNote(1, "C");
QVector<QString> sThreeCurOct(1, "4");
QVector<QString> sFourCurNote(1, "C");
QVector<QString> sFourCurOct(1, "3");

QVector<QVector<QString> > curOctArray(1, QVector<QString>(0));

QVector<int> sOneNoteNum(1, C4);
QVector<int> sTwoNoteNum(1, G3);
QVector<int> sThreeNoteNum(1, C4);
QVector<int> sFourNoteNum(1, C3);

int tempCurTuning[4];

QVector<int> currentTuningIndex(1, 0);

#define TUNESEPARATORS "-"     // token sparators

MainWindowImpl *tuningMe;

#ifdef virtualEtar
    Virtual *tuningVir;
#endif

/****************************************************************************************\
* Tuning Control Functions				     				 *
\****************************************************************************************/
/***************************************************************\
* Name: tuningSelected(int)                             	*
* Parameters: int index - index of selected tuning              *
* Description: When the user selects one of the predefined	*
* tunings from the drop down menu, the index is passed to this	*
* function. It will then transfer that index value with the	*
* correct command byte to the eTar. The PIC will then change	*
* the tuning using the index to explore a multidimensional	*
* array.							*
\***************************************************************/
void MainWindowImpl::tuningSelected(int index)
{
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::tuneDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    QString currentTuning = MainWindowImpl::tuningList->currentText();
#ifndef mini6410
    MainWindowImpl::curTuningLbl->setText(currentTuning);
#endif
    MainWindowImpl::profileCurTune->setText(currentTuning);

	doTuning(index , eNum);


}

void MainWindowImpl::doTuning(int index , int eNum)
{
	
	currentTuningIndex[eNum] = index;
	tuningList->setCurrentIndex(index);

    int tempBaseTable[4]; //one row of the baseTable
    for (int t = 0; t < 4; t++){
        tempBaseTable[t] = (int)baseTable[index][t];
    }

    string1tune->setCurrentIndex(tempBaseTable[0]%24);
    string2tune->setCurrentIndex(tempBaseTable[1]%24);
    string3tune->setCurrentIndex(tempBaseTable[2]%24);
    string4tune->setCurrentIndex(tempBaseTable[3]%24);

    string1oct->setValue(tempBaseTable[0]/24 - 1); //note#/24 - 1 gives the octave #, e.g.  72 -> oct 2  ,95 -> oct 2
    string2oct->setValue(tempBaseTable[1]/24 - 1);
    string3oct->setValue(tempBaseTable[2]/24 - 1);
    string4oct->setValue(tempBaseTable[3]/24 - 1);

    sOneCurNote[eNum] = string1tune->currentText();
    sOneCurOct[eNum].setNum(tempBaseTable[0]/24 - 1);
    curOctArray[eNum][0] = sOneCurOct[eNum];
    sOneNoteNum[eNum] = (int)baseTable[index][0];

    sTwoCurNote[eNum] = string2tune->currentText();
    sTwoCurOct[eNum].setNum(tempBaseTable[1]/24 - 1);
    curOctArray[eNum][1] = sTwoCurOct[eNum];
    sTwoNoteNum[eNum] = (int)baseTable[index][1];

    sThreeCurNote[eNum] = string3tune->currentText();
    sThreeCurOct[eNum].setNum(tempBaseTable[2]/24 - 1);
    curOctArray[eNum][2] = sThreeCurOct[eNum];
    sThreeNoteNum[eNum] = (int)baseTable[index][2];

    sFourCurNote[eNum] = string4tune->currentText();
    sFourCurOct[eNum].setNum(tempBaseTable[3]/24 - 1);
    curOctArray[eNum][3] = sFourCurOct[eNum];
    sFourNoteNum[eNum] = (int)baseTable[index][3];

    //USB Command, BT Command, Data
    sendMessageToEtar(0x93, 0x0E, (unsigned char)index, eNum);

#ifdef virtualEtar
    tuningVir = getVirtualPointer();
    if (tuningVir != NULL){
        tuningVir->setNoteLabels();
        tuningVir->highlightScale();
    }
#endif

}



/***************************************************************\
* Name: stringOneTuneChange(int)								*
* Parameters: int noteIndex - index value of selected note	    *
* Description: When the user selects a note to change the 		*
* tuning of the first string, this function is called and		*
* passed the index value of the drop down menu. It will then	*
* pass this index to a function that returns the related note	*
* number, which is transferred to the PIC and used as the new	*
* base note.													*
\***************************************************************/
void MainWindowImpl::stringOneTuneChange() {
    int note;
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::tuneDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    int noteIndex = string1tune->currentIndex();

    sOneCurNote[eNum] = string1tune->currentText();
    sOneCurOct[eNum].setNum(string1oct->value());
    curOctArray[eNum][0] = sOneCurOct[eNum];

    note = indexToNoteNum(noteIndex, 1);
    sOneNoteNum[eNum] = note;

    //USB Command, BT Command, Data
    sendMessageToEtar(0x95, 0x0F, (unsigned char)note, eNum);

#ifdef virtualEtar
    tuningVir = getVirtualPointer();
    if (tuningVir != NULL){
        tuningVir->setNoteLabels();
        tuningVir->highlightScale();
    }
#endif
}

/***************************************************************\
* Name: stringTwoTuneChange(int)								*
* Parameters: int noteIndex - index value of selected note	    *
* Description: When the user selects a note to change the 		*
* tuning of the second string, this function is called and		*
* passed the index value of the drop down menu. It will then	*
* pass this index to a function that returns the related note	*
* number, which is transferred to the PIC and used as the new	*
* base note.													*
\***************************************************************/
void MainWindowImpl::stringTwoTuneChange() {
    int note;
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::tuneDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    int noteIndex = string2tune->currentIndex();

    sTwoCurNote[eNum] = string2tune->currentText();
    sTwoCurOct[eNum].setNum(string2oct->value());
    curOctArray[eNum][1] = sTwoCurOct[eNum];

    note = indexToNoteNum(noteIndex, 2);
    sTwoNoteNum[eNum] = note;

    //USB Command, BT Command, Data
    sendMessageToEtar(0x96, 0x11, (unsigned char)note, eNum);

#ifdef virtualEtar
    tuningVir = getVirtualPointer();
    if (tuningVir != NULL){
        tuningVir->setNoteLabels();
        tuningVir->highlightScale();
    }
#endif
}

/***************************************************************\
* Name: stringThreeTuneChange(int)								*
* Parameters: int noteIndex - index value of selected note	    *
* Description: When the user selects a note to change the 		*
* tuning of the third string, this function is called and		*
* passed the index value of the drop down menu. It will then	*
* pass this index to a function that returns the related note	*
* number, which is transferred to the PIC and used as the new	*
* base note.													*
\***************************************************************/
void MainWindowImpl::stringThreeTuneChange() {
    int note;
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::tuneDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    int noteIndex = string3tune->currentIndex();

    sThreeCurNote[eNum] = string3tune->currentText();
    sThreeCurOct[eNum].setNum(string3oct->value());
    curOctArray[eNum][2] = sThreeCurOct[eNum];

    note = indexToNoteNum(noteIndex, 3);
    sThreeNoteNum[eNum] = note;

    //USB Command, BT Command, Data
    sendMessageToEtar(0x97, 0x12, (unsigned char)note, eNum);

#ifdef virtualEtar
    tuningVir = getVirtualPointer();
    if (tuningVir != NULL){
        tuningVir->setNoteLabels();
        tuningVir->highlightScale();
    }
#endif
}

/***************************************************************\
* Name: stringFourTuneChange(int)								*
* Parameters: int noteIndex - index value of selected note	    *
* Description: When the user selects a note to change the 		*
* tuning of the fourth string, this function is called and		*
* passed the index value of the drop down menu. It will then	*
* pass this index to a function that returns the related note	*
* number, which is transferred to the PIC and used as the new	*
* base note.													*
\***************************************************************/
void MainWindowImpl::stringFourTuneChange() {
    int note;
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::tuneDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    int noteIndex = string4tune->currentIndex();

    sFourCurNote[eNum] = string4tune->currentText();
    sFourCurOct[eNum].setNum(string4oct->value());
    curOctArray[eNum][3] = sFourCurOct[eNum];
    
    note = indexToNoteNum(noteIndex, 4);
    sFourNoteNum[eNum] = note;

    //USB Command, BT Command, Data
    sendMessageToEtar(0x98, 0x13, (unsigned char)note, eNum);

#ifdef virtualEtar
    tuningVir = getVirtualPointer();
    if (tuningVir != NULL){
        tuningVir->setNoteLabels();
        tuningVir->highlightScale();
    }
#endif
}

//Tunes all strings at once when button is clicked
void MainWindowImpl::tuneStrings(){
    //add a check here to see if the note has actually changed
    consoleWriteStatus("1");
    stringOneTuneChange();
    consoleWriteStatus("2");
    stringTwoTuneChange();
    consoleWriteStatus("3");
    stringThreeTuneChange();
    consoleWriteStatus("4");
    stringFourTuneChange();
    consoleWriteStatus("5");
    updateTuningString();
    consoleWriteStatus("6");
}
/****************************************************************************************\
* Tuning Custom String Functions		 											     *
\****************************************************************************************/
/***************************************************************\
* Name: updateTuningString()									*
* Parameters: N/A											    *
* Description: When this function is called it creates a		*
* QString in the format of "C4-G3-C4-C3" using all the current	*
* values for each string. This allows a string to be made for	*
* any custom tuning that can be displayed as the current		*
* setting for tuning on the GUI. After the string is made it	*
* will reflect the custom tuning on the GUI. This is also the	*
* string that gets saved to a profile.							*	
\***************************************************************/
void MainWindowImpl::updateTuningString(){
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::tuneDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    QString customTuning = sOneCurNote[eNum];
    customTuning.append(sOneCurOct[eNum]);
    customTuning.append('-');
    customTuning.append(sTwoCurNote[eNum]);
    customTuning.append(sTwoCurOct[eNum]);
    customTuning.append('-');
    customTuning.append(sThreeCurNote[eNum]);
    customTuning.append(sThreeCurOct[eNum]);
    customTuning.append('-');
    customTuning.append(sFourCurNote[eNum]);
    customTuning.append(sFourCurOct[eNum]);

#ifndef mini6410
    curTuningLbl->setText(customTuning);
#endif
    profileCurTune->setText(customTuning);
}

/****************************************************************************************\
* Tuning Conversion Functions				     									     *
\****************************************************************************************/
/***************************************************************\
* Name: getOctave(char*)										*
* Parameters: char* loadNote - the note to get octave for		*
*							in the format "C4"					*
* Description: This function is passed the name of a note and	*
* octave and it returns the octave number as an int. It works	*
* by looping through each character in the note name and finding*
* the number in it. Since the only number in the string is the	*
* octave number, once it finds a '3' or '4' in the string, it	*
* will return that value.										*
\***************************************************************/
int getOctave(char* loadNote){
    for (int x = 0; x < strlen(loadNote); x ++){
        if (loadNote[x] == '0'){
            return 0;
        } else if (loadNote[x] == '1'){
            return 1;
        } else if (loadNote[x] == '2'){
            return 2;
        } else if (loadNote[x] == '3'){
            return 3;
        } else if (loadNote[x] == '4'){
            return 4;
        } else if (loadNote[x] == '5'){
            return 5;
        }
    }
    return 0;
}

/***************************************************************\
* Name: getCurrentOctaves()										*
* Parameters: N/A											    *
* Return: QString * - pointer to QString of current octaves		*
* Description: When this function is called it returns the		*
* current octave of each open string note in a QString array.	*		
\***************************************************************/
QString *getCurrentOctaves(){
    tuningMe = getWindowPointer();
    int eNum = 0;

    if (tuningMe->isConcertMode() == true){
#ifndef mini6410
        QString eName = tuningMe->tuneDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    //Fix this -- Messed up by vectors, only affects virtual
    return &curOctArray[eNum][0];
}

/***************************************************************\
* Name: getIndexFromName(char*)									*
* Parameters: char* loadNote - the note to get index for		*
*							in the format "C4"					*
* Description: This function is passed the name of a note and	*
* octave and it returns the index value of the note name		*
* relative to the note drop down menu. It will then return the	*
* related index value. It loops through the note name and		*
* places any character that is not a '3', '4' or '/n' character	*
* into a temporary array. So "C#4" would become "C#". From there*
* the name is passed to a function that relates the note name	*
* to its index number. The index value is then returned.		*
\***************************************************************/
int getIndexFromName(char* loadName){
    char tempNoteName[3] = { '\0' };
    int tempNameCount = 0;
    int nameLen = strlen(loadName);

    for (int x = 0; x < nameLen; x++){
        if (loadName[x] != '2' && loadName[x] != '3' && loadName[x] != '4' && loadName[x] != '\n'){
            tempNoteName[tempNameCount] = loadName[x];
            tempNameCount++;
        }
    }

    int tempIndex = noteNameToIndex(tempNoteName);

    return tempIndex;
}

/***************************************************************\
* Name: syncTuning()											*
* Parameters: N/A												*
* Description: When this function is called it syncs the tuning	*
* of the PIC with the currently selected tuning of the app.		* 
\***************************************************************/
void syncTuning(int btNum){
    //USB Command, BT Command, Data
    //string 1
#ifdef windows
    Sleep(100);
#else
    usleep(100000);
#endif
    sendMessageToEtar(0x95, 0x0F, (unsigned char)sOneNoteNum[btNum], btNum);

    //string 2
#ifdef windows
    Sleep(100);
#else
    usleep(100000);
#endif
    sendMessageToEtar(0x96, 0x11, (unsigned char)sTwoNoteNum[btNum], btNum);

    //string 3
#ifdef windows
    Sleep(100);
#else
    usleep(100000);
#endif
    sendMessageToEtar(0x97, 0x12, (unsigned char)sThreeNoteNum[btNum], btNum);

    //string 4
#ifdef windows
    Sleep(100);
#else
    usleep(100000);
#endif
    sendMessageToEtar(0x98, 0x13, (unsigned char)sFourNoteNum[btNum], btNum);
}

/***************************************************************\
* Name: getCurrentTuning										*
* Parameters: N/A											    *
* Return: int * - a pointer to an int array of open string notes*
* Description: When this function is called it returns the		*
* current tuning of each open string in an int array.			*		
\***************************************************************/
int *getCurrentTuning(){
    int *tempCurTunePtr;
    int eNum = 0;

    if (tuningMe->isConcertMode() == true){
#ifndef mini6410
        QString eName = tuningMe->tuneDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    tempCurTuning[0] = sOneNoteNum[eNum];
    tempCurTuning[1] = sTwoNoteNum[eNum];
    tempCurTuning[2] = sThreeNoteNum[eNum];
    tempCurTuning[3] = sFourNoteNum[eNum];
    tempCurTunePtr = tempCurTuning;
    return tempCurTunePtr;
}

/****************************************************************************************\
* Profile Load Functions		     												     *
\****************************************************************************************/
/***************************************************************\
* Name: loadProfileTuning(char*)								*
* Parameters: char* profileTuning - the tuning to load			*
* Description: When the user loads a profile, this function is	*
* called and passed the tuning value. It takes this value and	*
* tokenizes it using the dash character ("-") as a seperator,	*
* because the tuning string is formatted like "C4-G3-C4-C3".	*
* Once each strings tuning is tokenized, it enters a loop that	*
* gets the octave number and index number of each note, then	*
* passes those to a function that will update the appropriate	*
* strings tunings with those values.							*
\***************************************************************/
void loadProfileTuning(char* profileTuning){
    char * tuneArgs[5];            // pointers to arg strings
    char ** tuneArg;                // working pointer thru args
    int pIndex, pOctave;

    tuneArg = tuneArgs;
    *tuneArg = strtok(profileTuning,TUNESEPARATORS);   // tokenize input
    int tuneCount = 0;
    while (*tuneArg != NULL) {
        tuneArg++;
        *tuneArg = strtok(NULL,TUNESEPARATORS);
        tuneCount++;
    }

    for (int x = 0; x < tuneCount; x++){
        pIndex= getIndexFromName(tuneArgs[x]);
        pOctave = getOctave(tuneArgs[x]);
        updateProfileTuning(x, pIndex, pOctave);
    }

}

/***************************************************************\
* Name: updateProfileTuning(int, int, int)						*
* Parameters: int stringNum - which string to tune				*
* int profIndex - index number of the note to tune				*
* int profOctave - octave number of the note to tune			*
* Description: This function is called during the load tuning	*
* from profile function. It is called 4 times in a loop, once	*
* for each string. The note index and octave for each string is	*
* passed to it, as well as the string number. It first sets the	*
* octave spinbox to the octave value, then based on the string	*
* number, passes the note index to the appropriate function. It	*
* sets the current index to update the GUI then passes the		*
* index value to the function that actually changes the tuning.	*
* It uses the index number of the drop down menu to know which	*
* note to tune for.												*
\***************************************************************/
void updateProfileTuning(int stringNum, int profIndex, int profOctave){
    int eNum = 0;

    tuningMe = getWindowPointer();

    if (tuningMe->isConcertMode() == true){
#ifndef mini6410
        QString eName = tuningMe->profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    if (stringNum == 3){
        tuningMe->string1tune->setCurrentIndex(profIndex);
        tuningMe->string1oct->setValue(profOctave);
        tuningMe->sOneTuneProfile(profIndex, eNum);
    } else if (stringNum == 2){
        tuningMe->string2tune->setCurrentIndex(profIndex);
        tuningMe->string2oct->setValue(profOctave);
        tuningMe->sTwoTuneProfile(profIndex, eNum);
    } else if (stringNum == 1){
        tuningMe->string3tune->setCurrentIndex(profIndex);
        tuningMe->string3oct->setValue(profOctave);
        tuningMe->sThreeTuneProfile(profIndex, eNum);
    } else if (stringNum == 0){
        tuningMe->string4tune->setCurrentIndex(profIndex);
        tuningMe->string4oct->setValue(profOctave);
        tuningMe->sFourTuneProfile(profIndex, eNum);
    }
}

/***************************************************************\
* Name: stringOneTuneProfile(int)								*
* Parameters: int noteIndex - index value of selected note	    *
*			int btNum - device to tune							*
* Description: When a profile is loaded, this function is called* 
* and will set the tuning of the first string to the selected	*
* note on the selected device.									*
\***************************************************************/
void MainWindowImpl::sOneTuneProfile(int noteIndex, int btNum) {
    int note;

    sOneCurNote[btNum] = string1tune->currentText();
    sOneCurOct[btNum].setNum(string1oct->value());
    curOctArray[btNum][0] = sOneCurOct[btNum];
    updateTuningString();

    note = indexToNoteNum(noteIndex, 1);
    sOneNoteNum[btNum] = note;

    //USB Command, BT Command, Data
    sendMessageToEtar(0x95, 0x0F, (unsigned char)note, btNum);

#ifdef virtualEtar
    tuningVir = getVirtualPointer();
    if (tuningVir != NULL){
        tuningVir->setNoteLabels();
        tuningVir->highlightScale();
    }
#endif
}

/***************************************************************\
* Name: stringTwoTuneProfile(int)								*
* Parameters: int noteIndex - index value of selected note	    *
*			int btNum - device to tune							*
* Description: When a profile is loaded, this function is called* 
* and will set the tuning of the second string to the selected	*
* note on the selected device.									*
\***************************************************************/
void MainWindowImpl::sTwoTuneProfile(int noteIndex, int btNum) {
    int note;

    sTwoCurNote[btNum] = string2tune->currentText();
    sTwoCurOct[btNum].setNum(string2oct->value());
    curOctArray[btNum][1] = sTwoCurOct[btNum];
    updateTuningString();

    note = indexToNoteNum(noteIndex, 2);
    sTwoNoteNum[btNum] = note;

    //USB Command, BT Command, Data
    sendMessageToEtar(0x96, 0x11, (unsigned char)note, btNum);

#ifdef virtualEtar
    tuningVir = getVirtualPointer();
    if (tuningVir != NULL){
        tuningVir->setNoteLabels();
        tuningVir->highlightScale();
    }
#endif
}

/***************************************************************\
* Name: stringThreeTuneProfile(int)								*
* Parameters: int noteIndex - index value of selected note	    *
*			int btNum - device to tune							*
* Description: When a profile is loaded, this function is called* 
* and will set the tuning of the third string to the selected	*
* note on the selected device.									*
\***************************************************************/
void MainWindowImpl::sThreeTuneProfile(int noteIndex, int btNum) {
    int note;

    sThreeCurNote[btNum] = string3tune->currentText();
    sThreeCurOct[btNum].setNum(string3oct->value());
    curOctArray[btNum][2] = sThreeCurOct[btNum];
    updateTuningString();

    note = indexToNoteNum(noteIndex, 3);
    sThreeNoteNum[btNum] = note;

    //USB Command, BT Command, Data
    sendMessageToEtar(0x97, 0x12, (unsigned char)note, btNum);

#ifdef virtualEtar
    tuningVir = getVirtualPointer();
    if (tuningVir != NULL){
        tuningVir->setNoteLabels();
        tuningVir->highlightScale();
    }
#endif
}

/***************************************************************\
* Name: stringFourTuneProfile(int)								*
* Parameters: int noteIndex - index value of selected note	    *
*			int btNum - device to tune							*
* Description: When a profile is loaded, this function is called* 
* and will set the tuning of the fourth string to the selected	*
* note on the selected device.									*
\***************************************************************/
void MainWindowImpl::sFourTuneProfile(int noteIndex, int btNum) {
    int note;

    sFourCurNote[btNum] = string4tune->currentText();
    sFourCurOct[btNum].setNum(string4oct->value());
    curOctArray[btNum][3] = sFourCurOct[btNum];
    updateTuningString();

    note = indexToNoteNum(noteIndex, 4);
    sFourNoteNum[btNum] = note;

    //USB Command, BT Command, Data
    sendMessageToEtar(0x98, 0x13, (unsigned char)note, btNum);

#ifdef virtualEtar
    tuningVir = getVirtualPointer();
    if (tuningVir != NULL){
        tuningVir->setNoteLabels();
        tuningVir->highlightScale();
    }
#endif
}

/***************************************************************\
* Name:	getTuningStatus()										*
* Parameters: N/A												*
* Description: This function is called when the user selects a	*
* new device from the drop down menu on the tuning page. It		*
* will update the tuning GUI with the currently selected		*
* options for that device.										*
\***************************************************************/
void MainWindowImpl::getTuningStatus(){
    int eNum = 0;

    if (isConcertMode() == true){
#ifndef mini6410
        QString eName = MainWindowImpl::tuneDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    MainWindowImpl::string1tune->setCurrentIndex(sOneNoteNum[eNum] % 24);
    MainWindowImpl::string2tune->setCurrentIndex(sTwoNoteNum[eNum] % 24);
    MainWindowImpl::string3tune->setCurrentIndex(sThreeNoteNum[eNum] % 24);
    MainWindowImpl::string4tune->setCurrentIndex(sFourNoteNum[eNum] % 24);
    MainWindowImpl::tuningList->setCurrentIndex(currentTuningIndex[eNum]);

    updateTuningString();
}

/*****************************************************************************************\
 * Vector Functions																	   	  *
\*****************************************************************************************/
/***************************************************************\
* Name:void newTuningVectorElement							    *
* Parameters: N/A												*
* Description: This function will resize all vectors used in	*
* tuning.cpp to be 1 element larger. If the vector needs a		*
* default value, that value is passed to it though append().	*
\***************************************************************/
void newTuningVectorElement(){
    sOneCurNote.append("C");
    sOneCurOct.append("4");
    sTwoCurNote.append("G");
    sTwoCurOct.append("3");
    sThreeCurNote.append("C");
    sThreeCurOct.append("4");
    sFourCurNote.append("C");
    sFourCurOct.append("3");

    sOneNoteNum.append(C4);
    sTwoNoteNum.append(G3);
    sThreeNoteNum.append(C4);
    sFourNoteNum.append(C3);

    currentTuningIndex.append(0);

    curOctArray.resize(curOctArray.size() + 1);
    fillCurOct(curOctArray.size() - 1);
}

/***************************************************************\
* Name: void fileCurOct											*
* Parameters: int btNum - vector position						*
* Description: Fills a new element in the current octave vector	*
* with the current octave values.								*
\***************************************************************/
void fillCurOct(int btNum){
    curOctArray[btNum].append(sOneCurOct[btNum]);
    curOctArray[btNum].append(sTwoCurOct[btNum]);
    curOctArray[btNum].append(sThreeCurOct[btNum]);
    curOctArray[btNum].append(sFourCurOct[btNum]);
}

/***************************************************************\
* Name: void delTuningVectorElement							    *
* Parameters: int vPos - vector position						*
* Description: This function will remove the element at position*
* vPos in all vectors used by tuning.cpp						*
\***************************************************************/
void delTuningVectorElement(int vPos){
    sOneCurNote.remove(vPos);
    sOneCurOct.remove(vPos);
    sTwoCurNote.remove(vPos);
    sTwoCurOct.remove(vPos);
    sThreeCurNote.remove(vPos);
    sThreeCurOct.remove(vPos);
    sFourCurNote.remove(vPos);
    sFourCurOct.remove(vPos);

    sOneNoteNum.remove(vPos);
    sTwoNoteNum.remove(vPos);
    sThreeNoteNum.remove(vPos);
    sFourNoteNum.remove(vPos);

    currentTuningIndex.remove(vPos);

    curOctArray.remove(vPos);
}

/***************************************************************\
* Name:	void delTuningVector								    *
* Parameters: N/A												*
* Description: This function will clear all vectors used in		*
* tuning.cpp and release all memory used by them.				*
\***************************************************************/
void delTuningVector(){
    sOneCurNote.clear();
    sOneCurOct.clear();
    sTwoCurNote.clear();
    sTwoCurOct.clear();
    sThreeCurNote.clear();
    sThreeCurOct.clear();
    sFourCurNote.clear();
    sFourCurOct.clear();

    sOneNoteNum.clear();
    sTwoNoteNum.clear();
    sThreeNoteNum.clear();
    sFourNoteNum.clear();

    currentTuningIndex.clear();

    curOctArray.clear();
}




