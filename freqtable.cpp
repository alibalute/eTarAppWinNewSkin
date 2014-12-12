#include "StdAfx.h"
#include "freqtable.h"
#include <fstream>
#include "conversion.h"
#include "sustain.h"
#include "percussion.h"
#include "freqbox.h"


#include "virtual.h"


/*************************************************\
* Frequency Table Variables                     *
\*************************************************/
#define SEPARATORS " \t\n"     // token sparators

MainWindowImpl *freqMe;

fluid_synth_t* freqMeSynth;

#ifndef mini6410
freqbox *freqBoxPtr;
Virtual *freqVirtualPtr;
#endif

QVector<QVector<unsigned int> > pitchTable(1, QVector<unsigned int>(208)); //208 is the number of values on each row of freq table file
QVector<int> curTable(1, 0);
int currentSelectedNote = 60; //For custom table
/****************************************************************************************\
* Frequency Table Functions															     *
\****************************************************************************************/
/***************************************************************\
* Name: freqTableSelected(int)									*
* Parameters: int freqTableIndex - index value of frequency		*
* table drop down menu											*
* Description: When the user selects a new frequency table from	*
* the drop down menu on the GUI this function is called and		*
* passed the index value from the drop down menu. It will		*
* pass that index value to the function that will change		*
* the active frequency table.									*
\***************************************************************/
void MainWindowImpl::freqTableSelected(int freqTableIndex) {
	int eNum = 0;





#ifdef virtualEtar
	freqVirtualPtr = getVirtualPointer();
#endif

	if (isConcertMode() == true) {
#ifndef mini6410
		QString eName = MainWindowImpl::freqDevSelect->currentText();
		eNum = getEtarNum(eName);
#endif
	} else {
		eNum = 0;
	}

	doSelectFreqTable(freqTableIndex , eNum);

	//tell eTar which freq table got selected
	sendMessageToEtar(0xB1, 0x34 , (unsigned char)freqTableIndex , eNum);



}

void MainWindowImpl::doSelectFreqTable ( int freqTableIndex , int eNum)
{

	 MainWindowImpl::freqTableSelect->setCurrentIndex ( freqTableIndex) ; //for cases where the user does not select this through gui. 
	QString currentFreqTable = MainWindowImpl::freqTableSelect->currentText();

	if (freqTableIndex != CUSTOM_PITCH){ //if custom freq table is not selected , hide all the customizing gui
#ifdef virtualEtar
		freqVirtualPtr->virFreqSaveBtn->setEnabled(false);
		freqVirtualPtr->virFreqResetBtn->setEnabled(false);
#endif
		MainWindowImpl::noteEditLbl->setVisible(false);
		MainWindowImpl::octEditLbl->setVisible(false);
		MainWindowImpl::pitchEditLbl->setVisible(false);
		MainWindowImpl::noteEditSelect->setVisible(false);
		MainWindowImpl::octEditSelect->setVisible(false);
		MainWindowImpl::pitchEditSelect->setVisible(false);
		MainWindowImpl::customFreqSaveBtn->setVisible(false);
		MainWindowImpl::customFreqResBtn->setVisible(false);
#ifndef mini6410
		MainWindowImpl::curFreqLbl->setText(currentFreqTable);
#endif
		MainWindowImpl::profileCurFreq->setText(currentFreqTable);
		getFreqTable(freqTableIndex, eNum); //in the new approach, for non-custom options, the pitchbend comes from the PIC, so freqtable is not used in PB calculations, but for other purposes, we still call it
	} else {
#ifdef freeVersion
		freqVirtualPtr->virFreqSaveBtn->setEnabled(false);
		freqVirtualPtr->virFreqResetBtn->setEnabled(false);
		QMessageBox::information(0, "Requires Paid Version", "This feature is not included in the free version of the vTar");
		freqVirtualPtr->virFreqBox->setCurrentIndex(0);
#else

#ifdef virtualEtar
		freqVirtualPtr->virFreqSaveBtn->setEnabled(true);
		freqVirtualPtr->virFreqResetBtn->setEnabled(true);
#endif
		//for cutom freq table show customizing gui
		MainWindowImpl::noteEditLbl->setVisible(true);
		MainWindowImpl::octEditLbl->setVisible(true);
		MainWindowImpl::pitchEditLbl->setVisible(true);
		MainWindowImpl::noteEditSelect->setVisible(true);
		MainWindowImpl::octEditSelect->setVisible(true);
		MainWindowImpl::pitchEditSelect->setVisible(true);
		MainWindowImpl::customFreqSaveBtn->setVisible(true);
		MainWindowImpl::customFreqResBtn->setVisible(true);
#ifndef mini6410
		MainWindowImpl::curFreqLbl->setText(currentFreqTable);
#endif
		MainWindowImpl::profileCurFreq->setText(currentFreqTable);
		getFreqTable(freqTableIndex, eNum);
#endif
	}

}

/***************************************************************\
* Name: getFreqTable(int)										*
* Parameters: int tableSel - table selection value passed from	*
* freqTableSelected()											*
* Description: This function will take the value passed from	*
* freqTableSelected() and use it to determine the new frequency *
* table to be used. It refers to a file that contains the pitch	*
* bend value at each fret for a particular frequency table.		*
* There is an ID associated with each table, and it corresponds	*
* to the value passed to this function. It reads the file line	*
* by line and compares the received value to the first element	*
* of the line. If it matches the received value it will proceed	*
* to fill an array with the rest of the table. This array is	*
* used to get the pitch bend value for a played note.			*
\***************************************************************/
void getFreqTable(int tableSel, int btNum) {
	QString tmpNum;
	char * args[209];            // pointers to arg strings
	char ** arg;                // working pointer thru args
	int count, table;
	char freqArray[1500];		//array to hold pitch bend values
	fstream freqFile;			//frequency table file

	freqMe = getWindowPointer();

	tmpNum.setNum(tableSel);
	freqMe->consoleWriteStatus("table selected = " + tmpNum);



	//open up the file
	if (!freqFile.is_open()){
#ifdef ubuntu_dev
		freqFile.open("freqTable.vtar", fstream::in);
#elif defined ubuntu
#ifdef freeVersion
		freqFile.open("/usr/share/vTar Lite/Data/freqTable.vtar", fstream::in);
#else
		freqFile.open("/usr/share/vTar/Data/freqTable.vtar", fstream::in);
#endif
#elif defined macosx
#ifdef freeVersion
		freqFile.open("vTar Lite.app/Contents/Resources/freqTable.vtar", fstream::in);
#else
		freqFile.open("eTarApp.app/Contents/Resources/freqTable.vtar", fstream::in);
#endif
#elif defined mini6410
		freqFile.open("/home/balute/freqTable.vtar", fstream::in);
#else
		freqFile.open("./freqTable.vtar", fstream::in);
#endif
	}

	if (freqFile.is_open()){
#ifdef debugMsg
		freqMe->consoleWriteStatus("Freq Table File Opened");
#endif

		while (!freqFile.eof()) {
			//get first line
			freqFile.getline(freqArray, 1500);
			arg = args;
			*arg = strtok(freqArray,SEPARATORS);   // tokenize input

			//store table selection
			table = atoi(args[0]);

			//check against GUI value
			if (table == tableSel){
				tmpNum.setNum(table);

#ifdef debugMsg
				freqMe->consoleWriteStatus("Table selection is: " + tmpNum);
#endif

				count = 0;
				//while (*arg != NULL) {
				while (count < 208) {
					arg++;
					*arg = strtok(NULL,SEPARATORS);
					count++;
				}
				break;
			}
		}

		for (int z = 0; z < 208; z++) {
			//converts pitchbend values and puts them into appropriate array
			pitchTable[btNum][z] = (unsigned int)atoi(args[z+1]);
		}

		freqFile.close();

#ifdef debugMsg
		freqMe->consoleWriteStatus("File Closed");
#endif

		curTable[btNum] = tableSel;

		freqMe->consoleWriteStatus("Frequency Table Successfully Loaded");

	} else {
#ifdef debugMsg
		freqMe->consoleWriteWarning("File not opened");
#endif
	}
}
/****************************************************************************************\
* Custom Freq Table Functions														     *
\****************************************************************************************/
/***************************************************************\
* Name:															*
* Parameters:													*
* Description:													*
\***************************************************************/
void MainWindowImpl::freqNoteSelected(QString freqEdit){
	int freqNoteNumber, octOffsetValue, cNum;
	unsigned int freqEditPitchBend;

	if (isConcertMode() == true){
#ifndef mini6410
		QString eName = MainWindowImpl::freqDevSelect->currentText();
		cNum = getEtarNum(eName);
#endif
	} else {
		cNum = 0;
	}

	QByteArray freqEditBA = freqEdit.toLocal8Bit();
	char* freqNoteName = freqEditBA.data();
	int freqNoteIndex = noteNameToIndex(freqNoteName);
	int freqNoteOct = octEditSelect->currentIndex() + 3;

	octOffsetValue = ((freqNoteOct+1) * 24);
	freqNoteNumber = freqNoteIndex + octOffsetValue;
	currentSelectedNote = freqNoteNumber;

	freqEditPitchBend = getPitchBend(freqNoteNumber, cNum);
	pitchEditSelect->setValue(freqEditPitchBend);
}

/***************************************************************\
* Name:															*
* Parameters:													*
* Description:													*
\***************************************************************/
void MainWindowImpl::freqOctSelected(int freqOctEdit){
	int freqNoteNumber, octOffsetValue, cNum;
	unsigned int freqEditPitchBend;

	if (isConcertMode() == true){
#ifndef mini6410
		QString eName = MainWindowImpl::freqDevSelect->currentText();
		cNum = getEtarNum(eName);
#endif
	} else {
		cNum = 0;
	}

	QString freqEdit = noteEditSelect->currentText();
	QByteArray freqEditBA = freqEdit.toLocal8Bit();
	char* freqNoteName = freqEditBA.data();
	int freqNoteIndex = noteNameToIndex(freqNoteName);
	int freqNoteOct = freqOctEdit + 3;

	octOffsetValue = ((freqNoteOct+1) * 24);
	freqNoteNumber = freqNoteIndex + octOffsetValue;
	currentSelectedNote = freqNoteNumber;

	freqEditPitchBend = getPitchBend(freqNoteNumber, cNum);
	pitchEditSelect->setValue(freqEditPitchBend);
}

/***************************************************************\
* Name:															*
* Parameters:													*
* Description:													*
\***************************************************************/
void MainWindowImpl::freqSavePressed(){
	fstream saveFreq, readFreq;
	size_t myStrLen;
	char tempFreqArray[1500];
	char tempPitchArray[1500] ;
	//itoa(CUSTOM_PITCH, tempPitchArray , 10);
	char* tempFreqLine = new char[1500];
	int sCnt, cNum;
	QString tmpNum;

	sprintf(tempPitchArray, "%d"  , CUSTOM_PITCH);

	if (isConcertMode() == true){
#ifndef mini6410
		QString eName = MainWindowImpl::freqDevSelect->currentText();
		cNum = getEtarNum(eName);
#endif
	} else {
		cNum = 0;
	}

	int tempArrayPos = currentSelectedNote - 32;
	unsigned int tempPitchBend = (unsigned int)pitchEditSelect->value();
	pitchTable[cNum][tempArrayPos] = tempPitchBend;

#ifdef debugMsg
	consoleWriteStatus("Saving Custom Note Pitch");
	tmpNum.setNum(currentSelectedNote);
	consoleWriteStatus("Note = " + tmpNum);
	tmpNum.setNum(tempPitchBend);
	consoleWriteStatus("Pitch = " + tmpNum);
#endif

#ifdef macosx
#ifdef freeVersion
	readFreq.open("vTar Lite.app/Contents/Resources/freqTable.vtar", fstream::in);
	saveFreq.open("vTar Lite.app/Contents/Resources/tempFreq.vtar", fstream::out | fstream::app);
#else
	readFreq.open("eTarApp.app/Contents/Resources/freqTable.vtar", fstream::in);
	saveFreq.open("eTarApp.app/Contents/Resources/tempFreq.vtar", fstream::out | fstream::app);
#endif
#elif defined ubuntu
#ifdef freeVersion
	readFreq.open("/usr/share/vTar Lite/Data/freqTable.vtar", fstream::in);
	saveFreq.open("/usr/share/vTar Lite/Data/tempFreq.vtar", fstream::out | fstream::app);
#else
	readFreq.open("/usr/share/vTar/Data/freqTable.vtar", fstream::in);
	saveFreq.open("/usr/share/vTar/Data/tempFreq.vtar", fstream::out | fstream::app );
#endif
#elif defined mini6410
	readFreq.open("/home/balute/freqTable.vtar", fstream::in);
	saveFreq.open("/home/balute/tempFreq.vtar", fstream::out | fstream::app );
#else
	readFreq.open("./freqTable.vtar", fstream::in);
	saveFreq.open("./tempFreq.vtar", fstream::out | fstream::app);
#endif

	//read all the lines from freq table file except the last one which is related to the custom pitch
	//write them in saveFreq stream
	for (int i = 0 ;  i < CUSTOM_PITCH ; i++ )
	{
		readFreq.getline(tempFreqArray, 1500);
		myStrLen = strlen(tempFreqArray);
		saveFreq.write(tempFreqArray, myStrLen);

		saveFreq.put('\n');
	}
	/*
	readFreq.getline(tempFreqArray, 1500);
	myStrLen = strlen(tempFreqArray);
	saveFreq.write(tempFreqArray, myStrLen);

	saveFreq.put('\n');*/

	//to add the last line, first read from pitchTable, which is pointing to custom pitch table, put it into tempPitchArray 
	for (sCnt = 0; sCnt < 208; sCnt++){
		strcat(tempPitchArray, " ");
		sprintf(tempFreqLine, "%d", pitchTable[cNum][sCnt]);
		strcat(tempPitchArray, tempFreqLine);
	}

	//add the tempPitchArray to saveFreq
	myStrLen = strlen(tempPitchArray);
	saveFreq.write(tempPitchArray, myStrLen);

	saveFreq.put('\n');

	readFreq.close();
	saveFreq.close();

#ifdef macosx
#ifdef freeVersion
	remove("vTar Lite.app/Contents/Resources/freqTable.vtar");
	rename("vTar Lite.app/Contents/Resources/tempFreq.vtar", "vTar Lite.app/Contents/Resources/freqTable.vtar");
#else
	remove("eTarApp.app/Contents/Resources/freqTable.vtar");
	rename("eTarApp.app/Contents/Resources/tempFreq.vtar", "eTarApp.app/Contents/Resources/freqTable.vtar");
#endif
#elif defined ubuntu
#ifdef freeVersion
	remove("/usr/share/vTar Lite/Data/freqTable.vtar");
	rename("/usr/share/vTar Lite/Data/tempFreq.vtar", "/usr/share/vTar Lite/Data/freqTable.vtar");
#else
	remove("/usr/share/vTar/Data/freqTable.vtar");
	rename("/usr/share/vTar/Data/tempFreq.vtar", "/usr/share/vTar/Data/freqTable.vtar");
#endif
#elif defined mini6410
	remove("/home/balute/freqTable.vtar");
	rename("/home/balute/tempFreq.vtar", "/home/balute/freqTable.vtar");
#else
	remove("./freqTable.vtar");
	rename("./tempFreq.vtar", "./freqTable.vtar");
#endif
}

/***************************************************************\
* Name:															*
* Parameters:													*
* Description:													*
\***************************************************************/
void MainWindowImpl::freqResetPressed(){
	fstream saveFreq, readFreq;
	size_t myStrLen;
	char tempFreqArray[1500];
	char tempPitchArray[1500];
	int cNum;
	char c[1];

	if (isConcertMode() == true){
#ifndef mini6410
		QString eName = MainWindowImpl::freqDevSelect->currentText();
		cNum = getEtarNum(eName);
#endif
	} else {
		cNum = 0;
	}

	getFreqTable(0, cNum); //reads the EDO_24 freq table to write it into custom freq table

#ifdef macosx
#ifdef freeVersion
	readFreq.open("vTar Lite.app/Contents/Resources/freqTable.vtar", fstream::in);
	saveFreq.open("vTar Lite.app/Contents/Resources/tempFreq.vtar", fstream::out | fstream::app);
#else
	readFreq.open("eTarApp.app/Contents/Resources/freqTable.vtar", fstream::in);
	saveFreq.open("eTarApp.app/Contents/Resources/tempFreq.vtar", fstream::out | fstream::app);
#endif
#elif defined ubuntu
#ifdef freeVersion
	readFreq.open("/usr/share/vTar Lite/Data/freqTable.vtar", fstream::in);
	saveFreq.open("/usr/share/vTar Lite/Data/tempFreq.vtar", fstream::out | fstream::app );
#else
	readFreq.open("/usr/share/vTar/Data/freqTable.vtar", fstream::in);
	saveFreq.open("/usr/share/vTar/Data/tempFreq.vtar", fstream::out | fstream::app);
#endif
#elif defined mini6410
	readFreq.open("/home/balute/freqTable.vtar", fstream::in);
	saveFreq.open("/home/balute/tempFreq.vtar", fstream::out | fstream::app );
#else
	readFreq.open("./freqTable.vtar", fstream::in);
	saveFreq.open("./tempFreq.vtar", fstream::out | fstream::app);
#endif


	//read the first line of freq table file, whice is reset values (EDO_24), into tempFreqArray then write it into saveFreq and tempPitcharray
	readFreq.getline(tempFreqArray, 1500);
	myStrLen = strlen(tempFreqArray);
	saveFreq.write(tempFreqArray, myStrLen);
	strcat(tempPitchArray, tempFreqArray);
	saveFreq.put('\n');

	//read rest of the lines from freq table file except the last line. write it into saveFreq
	for(int i = 1 ; i < CUSTOM_PITCH ; i++)
	{
		readFreq.getline(tempFreqArray, 1500);
		myStrLen = strlen(tempFreqArray);
		saveFreq.write(tempFreqArray, myStrLen);

		saveFreq.put('\n');
	}



	//as the last line, write tempPitch array into saveFreq, but first replace the line number to the custom pitch line number
	//itoa(CUSTOM_PITCH , c , 10);  //convert custom_pitch to char
	//tempPitchArray[0] = c[0] ;
	sprintf(tempPitchArray, "%d"  , CUSTOM_PITCH);
	myStrLen = strlen(tempPitchArray);
	saveFreq.write(tempPitchArray, myStrLen);

	saveFreq.put('\n');

	readFreq.close();
	saveFreq.close();

#ifdef macosx
#ifdef freeVersion
	remove("vTar Lite.app/Contents/Resources/freqTable.vtar");
	rename("vTar Lite.app/Contents/Resources/tempFreq.vtar", "vTar Lite.app/Contents/Resources/freqTable.vtar");
#else
	remove("eTarApp.app/Contents/Resources/freqTable.vtar");
	rename("eTarApp.app/Contents/Resources/tempFreq.vtar", "eTarApp.app/Contents/Resources/freqTable.vtar");
#endif
#elif defined ubuntu
#ifdef freeVersion
	remove("/usr/share/vTar Lite/Data/freqTable.vtar");
	rename("/usr/share/vTar Lite/Data/tempFreq.vtar", "/usr/share/vTar Lite/Data/freqTable.vtar");
#else
	remove("/usr/share/vTar/Data/freqTable.vtar");
	rename("/usr/share/vTar/Data/tempFreq.vtar", "/usr/share/vTar/Data/freqTable.vtar");
#endif
#elif defined mini6410
	remove("/home/balute/freqTable.vtar");
	rename("/home/balute/tempFreq.vtar", "/home/balute/freqTable.vtar");
#else
	remove("./freqTable.vtar");
	rename("./tempFreq.vtar", "./freqTable.vtar");
#endif

#ifdef windows
	Sleep(1000);
#else
	usleep(1000000);
#endif

	getFreqTable(CUSTOM_PITCH, cNum);
}

/***************************************************************\
* Name:															*
* Parameters:													*
* Description:													*
\***************************************************************/
void MainWindowImpl::playMainFreqNote(int freqMainPlayPitch){
	int freqMainModValue;
	freqMeSynth = getActiveSynth();

	QString freqEdit = noteEditSelect->currentText();
	QByteArray freqEditBA = freqEdit.toLocal8Bit();
	char* freqNoteName = freqEditBA.data();
	int freqNoteIndex = noteNameToIndex(freqNoteName);
	int freqNoteOct = octEditSelect->currentIndex() + 3;

	int octOffsetValue = ((freqNoteOct+1) * 24);
	int freqNoteNumber = freqNoteIndex + octOffsetValue;

	int freqMain12NoteNum = (int)get12NoteNumber(freqNoteNumber);
#ifndef mini6410
	int freqMainVelocity = getCurVelocity();
	setLastPitch(freqMainPlayPitch);
#else
	int freqMainVelocity = 88;
#endif



	freqMainModValue = freqNoteNumber % 2;

	if (freqMainModValue != 0){
		fluid_synth_noteon(freqMeSynth, 1, freqMain12NoteNum, freqMainVelocity);
		fluid_synth_pitch_bend(freqMeSynth, 1, freqMainPlayPitch);
	} else if (freqMainModValue == 0) {
		fluid_synth_noteon(freqMeSynth, 0, freqMain12NoteNum, freqMainVelocity);
		fluid_synth_pitch_bend(freqMeSynth, 0, freqMainPlayPitch);
	}

	if (sustainEnabled(0) == false){
		if (freqMainModValue != 0){
			fluid_synth_noteoff(freqMeSynth, 1, freqMain12NoteNum);
		} else if (freqMainModValue == 0) {
			fluid_synth_noteoff(freqMeSynth, 0, freqMain12NoteNum);
		}
	}
}

/****************************************************************************************\
* Virtual FreqTable Functions														     *
\****************************************************************************************/
/***************************************************************\
* Name: setPitchBend(int)										*
* Parameters: int pNum - note to change pbend for				*								*
* Description: When the user opens the frequency change box on	*
* the vTar GUI, this function is called whenever the pitch value*
* is changed. It palces the value into the array at the correct *
* position for the note being changed.							*
\***************************************************************/
void setPitchBend(int pNote){
	int tempArrayPos = pNote - 32;

#ifndef mini6410
	freqBoxPtr = getFreqBoxPtr();
	unsigned int tempPitchBend = (unsigned int)freqBoxPtr->freqBoxSpinBox->value();
#else
	freqMe = getWindowPointer();
	unsigned int tempPitchBend = (unsigned int)freqMe->pitchEditSelect->value();
#endif

	pitchTable[0][tempArrayPos] = tempPitchBend;
}
#ifdef virtualEtar
/***************************************************************\
* Name: virSaveCustomFreq()										*
* Parameters: N/A												*	
* Description: When the user presses the button to save a custom*
* frequency table, this function is called. It opens two files, *
* the original freqTable.txt file and a temp file. First it		*
* copies the first two lines into the temp file, because they	*
* are unalterable. These are EDO_24 and EDO_51 tables. Then,	*
* it takes the current pitch bend array which will contain any	*
* custom changes made to the pitch bend of notes, copy it into	*
* a char *, and write it to the file. Then, it deletes the		*
* original freqTable.txt and renames the temp file to			*
* freqTable.txt													*
\***************************************************************/
void Virtual::virSaveCustomFreq(){
	fstream saveFreq, readFreq;
	size_t myStrLen;
	char tempFreqArray[1500];
	char tempPitchArray[1500];// = (char)itoa(CUSTOM_PITCH);
	//itoa(CUSTOM_PITCH,tempPitchArray,10);
	sprintf(tempPitchArray, "%d"  , CUSTOM_PITCH);

	char* tempFreqLine = new char[1500];
	int sCnt;

#ifdef macosx
#ifdef freeVersion
	readFreq.open("vTar Lite.app/Contents/Resources/freqTable.vtar", fstream::in);
	saveFreq.open("vTar Lite.app/Contents/Resources/tempFreq.vtar", fstream::out | fstream::app);
#else
	readFreq.open("eTarApp.app/Contents/Resources/freqTable.vtar", fstream::in);
	saveFreq.open("eTarApp.app/Contents/Resources/tempFreq.vtar", fstream::out | fstream::app);
#endif
#elif defined ubuntu
#ifdef freeVersion
	readFreq.open("/usr/share/vTar Lite/Data/freqTable.vtar", fstream::in);
	saveFreq.open("/usr/share/vTar Lite/Data/tempFreq.vtar", fstream::out | fstream::app);
#else
	readFreq.open("/usr/share/vTar/Data/freqTable.vtar", fstream::in);
	saveFreq.open("/usr/share/vTar/Data/tempFreq.vtar", fstream::out | fstream::app);
#endif
#elif defined mini6410
	readFreq.open("/home/balute/freqTable.vtar", fstream::in);
	saveFreq.open("/home/balute/tempFreq.vtar", fstream::out | fstream::app );
#else
	readFreq.open("./freqTable.vtar", fstream::in);
	saveFreq.open("./tempFreq.vtar", fstream::out | fstream::app);
#endif

	//read CUSTOM_PITCH lines from the freq table file and write it back into savefreq stream
	for (int i = 0; i < CUSTOM_PITCH ; i++)

		readFreq.getline(tempFreqArray, 1500);
	myStrLen = strlen(tempFreqArray);
	saveFreq.write(tempFreqArray, myStrLen);

	saveFreq.put('\n');
}


//the last line of savefreq stream should be the altered custom pitch table
for (sCnt = 0; sCnt < 208; sCnt++){
	strcat(tempPitchArray, " ");
	sprintf(tempFreqLine, "%u", pitchTable[0][sCnt]);
	strcat(tempPitchArray, tempFreqLine);
}

myStrLen = strlen(tempPitchArray);
saveFreq.write(tempPitchArray, myStrLen);

saveFreq.put('\n');

readFreq.close();
saveFreq.close();

#ifdef macosx
#ifdef freeVersion
remove("vTar Lite.app/Contents/Resources/freqTable.vtar");
rename("vTar Lite.app/Contents/Resources/tempFreq.vtar", "vTar Lite.app/Contents/Resources/freqTable.vtar");
#else
remove("eTarApp.app/Contents/Resources/freqTable.vtar");
rename("eTarApp.app/Contents/Resources/tempFreq.vtar", "eTarApp.app/Contents/Resources/freqTable.vtar");
#endif
#elif defined ubuntu
#ifdef freeVersion
remove("/usr/share/vTar Lite/Data/freqTable.vtar");
rename("/usr/share/vTar Lite/Data/tempFreq.vtar", "/usr/share/vTar Lite/Data/freqTable.vtar");
#else
remove("/usr/share/vTar/Data/freqTable.vtar");
rename("/usr/share/vTar/Data/tempFreq.vtar", "/usr/share/vTar/Data/freqTable.vtar");
#endif
#elif defined mini6410
remove("/home/balute/freqTable.vtar");
rename("/home/balute/tempFreq.vtar", "/home/balute/freqTable.vtar");
#else
remove("./freqTable.vtar");
rename("./tempFreq.vtar", "./freqTable.vtar");
#endif
}

/***************************************************************\
* Name: virResetCustomFreq()									*
* Parameters: N/A												*	
* Description: When the user presses the button to reset the	*
* custom frequency table, this function is called. It opens two *
* files, the original freqTable.txt file and a temp file. First *
* it copies the first CUSTOM_PITC - 1 lines into the temp file, because they*
* are unalterable. These are EDO_24 and EDO_51 tables. Then,	*
* it takes the current pitch bend array which will contain any	*
* custom changes made to the pitch bend of notes, copy it into	*
* a char *, and write it to the file. It also saves the EDO_24	*
* table into a temp buffer, because that is what the custom		*
* table will be reset to. When it writes the custom table,		*
* it uses the temp buffer prepended with CUSTOM_PITCH . Then it deletes *
* the original freqTable.txt and renames the temp file to		*
* freqTable.txt													*
\***************************************************************/
void Virtual::virResetCustomFreq(){
	fstream saveFreq, readFreq;
	size_t myStrLen;
	char tempFreqArray[1500];
	char tempPitchArray[1500];
	char c[1];

	getFreqTable(0, 0);

#ifdef macosx
#ifdef freeVersion
	readFreq.open("vTar Lite.app/Contents/Resources/freqTable.vtar", fstream::in);
	saveFreq.open("vTar Lite.app/Contents/Resources/tempFreq.vtar", fstream::out | fstream::app);
#else
	readFreq.open("eTarApp.app/Contents/Resources/freqTable.vtar", fstream::in);
	saveFreq.open("eTarApp.app/Contents/Resources/tempFreq.vtar", fstream::out| fstream::app);
#endif
#elif defined ubuntu
#ifdef freeVersion
	readFreq.open("/usr/share/vTar Lite/Data/freqTable.vtar", fstream::in);
	saveFreq.open("/usr/share/vTar Lite/Data/tempFreq.vtar", fstream::out | fstream::app);
#else
	readFreq.open("/usr/share/vTar/Data/freqTable.vtar", fstream::in);
	saveFreq.open("/usr/share/vTar/Data/tempFreq.vtar", fstream::out | fstream::app);
#endif
#elif defined mini6410
	readFreq.open("/home/balute/freqTable.vtar", fstream::in);
	saveFreq.open("/home/balute/tempFreq.vtar", fstream::out | fstream::app);
#else
	readFreq.open("./freqTable.vtar", fstream::in);
	saveFreq.open("./tempFreq.vtar", fstream::out | fstream::app);
#endif



	//read the first line of freq table file, whice is reset values (EDO_24), into tempFreqArray then write it into saveFreq and tempPitcharray
	readFreq.getline(tempFreqArray, 1500);
	myStrLen = strlen(tempFreqArray);
	saveFreq.write(tempFreqArray, myStrLen);
	strcat(tempPitchArray, tempFreqArray);
	saveFreq.put('\n');

	//read rest of the lines from freq table file except the last line. write it into saveFreq
	for(int i = 1 ; i < CUSTOM_PITCH ; i++)
	{
		readFreq.getline(tempFreqArray, 1500);
		myStrLen = strlen(tempFreqArray);
		saveFreq.write(tempFreqArray, myStrLen);

		saveFreq.put('\n');
	}



	//as the last line, write tempPitch array into saveFreq, but first replace the line number to the custom pitch line number
	//itoa(CUSTOM_PITCH , c , 10);  //convert custom_pitch to char
	tempPitchArray[0] = c[0] ;
	sprintf(tempPitchArray, "%d"  , CUSTOM_PITCH);
	myStrLen = strlen(tempPitchArray);
	saveFreq.write(tempPitchArray, myStrLen);

	saveFreq.put('\n');

	readFreq.close();
	saveFreq.close();


#ifdef macosx
#ifdef freeVersion
	remove("vTar Lite.app/Contents/Resources/freqTable.vtar");
	rename("vTar Lite.app/Contents/Resources/tempFreq.vtar", "vTar Lite.app/Contents/Resources/freqTable.vtar");
#else
	remove("eTarApp.app/Contents/Resources/freqTable.vtar");
	rename("eTarApp.app/Contents/Resources/tempFreq.vtar", "eTarApp.app/Contents/Resources/freqTable.vtar");
#endif
#elif defined ubuntu
#ifdef freeVersion
	remove("/usr/share/vTar Lite/Data/freqTable.vtar");
	rename("/usr/share/vTar Lite/Data/tempFreq.vtar", "/usr/share/vTar Lite/Data/freqTable.vtar");
#else
	remove("/usr/share/vTar/Data/freqTable.vtar");
	rename("/usr/share/vTar/Data/tempFreq.vtar", "/usr/share/vTar/Data/freqTable.vtar");
#endif
#elif defined mini6410
	remove("/home/balute/freqTable.vtar");
	rename("/home/balute/tempFreq.vtar", "/home/balute/freqTable.vtar");
#else
	remove("./freqTable.vtar");
	rename("./tempFreq.vtar", "./freqTable.vtar");
#endif

#ifdef windows
	Sleep(1000);
#else
	usleep(1000000);
#endif

	getFreqTable(CUSTOM_PITCH, 0);
}
#endif
/****************************************************************************************\
* Frequency Table Conversion Functions												     *
\****************************************************************************************/
/***************************************************************\
* Name: getPitchBend(unsigned int)								*
* Parameters: unsigned int noteNum - the note number of a		*
* played note													*
* Description: When the application receives a strummed note	*
* from the eTar it will pass the note number to this function.	*
* This function will then relate the note number to its			*
* position in the frequency table array, and return the pitch	*
* bend value from the array for that note number. This will be	*
* used by FluidSynth as the pitch bend value.					*
\***************************************************************/
unsigned int getPitchBend(unsigned int noteNum, int btNum) {
	unsigned int tempPitch;
	int temp = noteNum - 32;
	tempPitch = pitchTable[btNum][temp];
	return tempPitch;
}

/***************************************************************\
* Name: getFreqTableIndexFromName(char*)						*
* Parameters: char* loadFreq - name of the freq table to get	*
*				index value for									*
* Description: When the user loads a profile the name of the	*
* freq table is passed to this function at one point to get the	*	
* index value relative to the frequency table drop down menu	*
* on the GUI. It will return the integer value of the index.	*
\***************************************************************/
int getFreqTableIndexFromName(char *freqTableName){
	if (strcmp(freqTableName, "EDO_24") == 0){
		return 0;
	} else if (strcmp(freqTableName, "SETSR_JAZAYERI") == 0){
		return 1;
	} else if (strcmp(freqTableName, "EDO_51_TURKISH") == 0){
		return 2;
	} else if (strcmp(freqTableName, "EDO_51_SHARIF") == 0){
		return 3;
	}
}

/****************************************************************************************\
* Profile Functions																	     *
\****************************************************************************************/
/***************************************************************\
* Name: loadProfileFreqTable(char*)								*
* Parameters: char* loadFreq - name of the freq table to load	*
* Description: When the user loads a profile the name of		*
* the saved frequency table is passed to this function. It		*
* converts the freq. table name into its related index number	*
* on the drop-down menu and then set the drop down menu to		*
* that index. This causes the signal to activate for picking	*
* a frequency table, and the correct fequency table is loaded	*
\***************************************************************/
void loadProfileFreqTable(char *loadFreq){
	freqMe = getWindowPointer();
	int loadFreqIndex = getFreqTableIndexFromName(loadFreq);
	freqMe->freqTableSelect->setCurrentIndex(loadFreqIndex);
	freqMe->freqTableSelected(loadFreqIndex);
}

void MainWindowImpl::updateFreqProfile(){
	int eNum;

	if (isConcertMode() == true){
#ifndef mini6410
		QString eName = MainWindowImpl::profDevSelect->currentText();
		eNum = getEtarNum(eName);
#endif
	} else {
		eNum = 0;
	}

	if (curTable[eNum] == 0){
		MainWindowImpl::profileCurFreq->setText("EDO_24");
	}else if (curTable[eNum] == 1){
		MainWindowImpl::profileCurFreq->setText("SETAR_JAZAYERI");
	}else if (curTable[eNum] == 2){
		MainWindowImpl::profileCurFreq->setText("EDO_51_TURKISH");
	}else if (curTable[eNum] == 3){
		MainWindowImpl::profileCurFreq->setText("EDO_51_SHARIF");
	}else if (curTable[eNum] == 4){
		MainWindowImpl::profileCurFreq->setText("Custom");
	}
}

/***************************************************************\
* Name:	getFreqStatus()											*
* Parameters: N/A												*
* Description: This function will update the GUI for the freq	*
* page with the current settings for the selected device from	*
* the concert mode drop down menu.								*
\***************************************************************/
void MainWindowImpl::getFreqStatus(){
	int eNum;

	if (isConcertMode() == true){
#ifndef mini6410
		QString eName = MainWindowImpl::freqDevSelect->currentText();
		eNum = getEtarNum(eName);
#endif
	} else {
		eNum = 0;
	}

	MainWindowImpl::freqTableSelect->setCurrentIndex(curTable[eNum]);
	QString currentFreqTable = MainWindowImpl::freqTableSelect->currentText();
#ifndef mini6410
	MainWindowImpl::curFreqLbl->setText(currentFreqTable);
#endif
	MainWindowImpl::profileCurFreq->setText(currentFreqTable);

	if (curTable[eNum] != CUSTOM_PITCH){
		MainWindowImpl::noteEditLbl->setVisible(false);
		MainWindowImpl::octEditLbl->setVisible(false);
		MainWindowImpl::pitchEditLbl->setVisible(false);
		MainWindowImpl::noteEditSelect->setVisible(false);
		MainWindowImpl::octEditSelect->setVisible(false);
		MainWindowImpl::pitchEditSelect->setVisible(false);
		MainWindowImpl::customFreqSaveBtn->setVisible(false);
		MainWindowImpl::customFreqResBtn->setVisible(false);
#ifndef mini6410
		MainWindowImpl::curFreqLbl->setText(currentFreqTable);
#endif
		MainWindowImpl::profileCurFreq->setText(currentFreqTable);
	} else {
#ifdef freeVersion
		freqVirtualPtr->virFreqSaveBtn->setEnabled(false);
		freqVirtualPtr->virFreqResetBtn->setEnabled(false);
		QMessageBox::information(0, "Requires Paid Version", "This feature is not included in the free version of the vTar");
		freqVirtualPtr->virFreqBox->setCurrentIndex(0);
#else
		MainWindowImpl::noteEditLbl->setVisible(true);
		MainWindowImpl::octEditLbl->setVisible(true);
		MainWindowImpl::pitchEditLbl->setVisible(true);
		MainWindowImpl::noteEditSelect->setVisible(true);
		MainWindowImpl::octEditSelect->setVisible(true);
		MainWindowImpl::pitchEditSelect->setVisible(true);
		MainWindowImpl::customFreqSaveBtn->setVisible(true);
		MainWindowImpl::customFreqResBtn->setVisible(true);

#endif
	}
}

/****************************************************************************************\
* Vector Functions																		*
\****************************************************************************************/
/***************************************************************\
* Name:void newFreqVectorElement							    *
* Parameters: N/A												*
* Description: This function will resize all vectors used in	*
* freqtable.cpp to be 1 element larger. If the vector needs a	*
* default value, that value is passed to it though append().	*
\***************************************************************/
void newFreqVectorElement(){
	curTable.append(0);
	pitchTable.resize(pitchTable.size() + 1);
	pitchTable[pitchTable.size() - 1].resize(208);
	getFreqTable(0, pitchTable.size() - 1);
}

/***************************************************************\
* Name: void delFreqVectorElement							    *
* Parameters: int vPos - vector position						*
* Description: This function will remove the element at position*
* vPos in all vectors used by freqtable.cpp						*
\***************************************************************/
void delFreqVectorElement(int vPos){
	curTable.remove(vPos);
	pitchTable.remove(vPos);
}

/***************************************************************\
* Name:	void delFreqVector									    *
* Parameters: N/A												*
* Description: This function will clear all vectors used in		*
* freqtable.cpp and release all memory used by them.			*
\***************************************************************/
void delFreqVector(){
	curTable.clear();
	pitchTable.clear();
}
