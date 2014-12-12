#include "StdAfx.h"
#include "recording.h"
#include "sustain.h"
#include "percussion.h"
#include "virtual.h"
#include "chordbox.h"
#include "virtualscales.h"
#include "scale.h"
#include "bluetooth.h"

#ifdef windows
    #include "sharewindow.h"
#endif

#include <fstream>

#ifndef mini6410
/*************************************************\
 * Record Variables                              *
\*************************************************/
//Multi Track
int numDev;
char* tmpSFile = NULL;

QVector<int> trkByteCnt(1, 13);
QVector<unsigned int> startTime(1);
QVector<unsigned int> stopTime(1);
QVector<unsigned int> dOne(1);
QVector<unsigned int> dTwo(1);
unsigned int recStartTime;

QVector<float> dOnOff(1);
QVector<float> dOffOn(1);

bool firstEvent = true;

//for saving
FILE* ourFile;
QString saveFilePath = NULL;
QByteArray ba2;
char * saveFile = NULL;
QVector<QString> trackPath(1);
QVector<FILE*> trackFile(1);
fstream midiFile, trkFile;

//values
unsigned int time1, time2, time3, time4, delta1, delta2;
float lengthOfTick;
float deltaOnOff, deltaOffOn;
unsigned char delta[1];
unsigned char delta_byte[2];

//byte count
int byteCount = 17;
int byteCount_byte1, byteCount_byte2, byteCount_byte3, byteCount_buffer;

//midi file data
unsigned char header[14] = { 0x4D, 0x54, 0x68, 0x64, 0x00, 0x00, 0x00, 0x06, 0x00, 0x00, 0x00, 0x01, 0x00, 0x80 };
char multiHeader[14] = { 0x4D, 0x54, 0x68, 0x64, 0x00, 0x00, 0x00, 0x06, 0x00, 0x01, 0x00, 0x05, 0x00, 0x80 };
unsigned char trackHeader[4] = { 0x4D, 0x54, 0x72, 0x6B };
unsigned char tempoEvent[7];
unsigned char sizeInBytes[4] = { 0x00, 0x00, 0x00, 0x00 };
unsigned char noteEvent[3];
unsigned char trackOut[4] = { 0x00, 0xFF, 0x2F, 0x00 };
unsigned char sustainEvent[4] = { 0x00, 0xB0, 0x40, 0x7F };
unsigned char keySigEvent[6];
unsigned char programEvent[3];

bool recordFlag = false;
MainWindowImpl *recMe;
Virtual *recVir;
fluid_synth_t *recSynth;
fluid_audio_driver_t *recDriver;
fluid_player_t *recordPlayer;
bool recordPlayback = false;
bool recordSynthFlag = false;

bool recordChord = false;

#ifdef virtualEtar
    sharewindow *recShare;
#endif

/****************************************************************************************\
* Recording Control Functions		     											     *
\****************************************************************************************/
/***************************************************************\
* Name: recordOnPressed()									    *
* Parameters: ---												*
* Description: When the user presses the record button this	    *
* function is called. It will set up the MIDI header with		*
* the correct data including key signature and tempo, prompt	*
* the user to select a save location with a file browser, and	*
* created a MIDI *.mid file in that location. It will place the *
* MIDI header data into the file, and activate the recording	*
* flag.															*
\***************************************************************/
void MainWindowImpl::recordOnPressed() {
    int key;
    //Tempo variables
    unsigned int recordBPM;
    int MICRO_PER_MIN = 60000000;
    float MPQN, MPQN_buffer;
    int MPQN_byte1, MPQN_byte2, MPQN_byte3;
	QString tmpNum;

    if (recordingOn() == false) { 
		if (isConcertMode() == false) { //Single Track MIDI
			//save dialog and convert to useable format
			#ifdef ubuntu_dev
			saveFilePath = QFileDialog::getSaveFileName(this, tr("Save Midi File"), "./midi", tr("Midi File (*.mid)"));
			#elif defined ubuntu
				#ifdef freeVersion
				saveFilePath = QFileDialog::getSaveFileName(this, tr("Save Midi File"), "/usr/share/vTar Lite/Data/midi", tr("Midi File (*.mid)"));
				#else
				saveFilePath = QFileDialog::getSaveFileName(this, tr("Save Midi File"), "/usr/share/vTar/Data/midi", tr("Midi File (*.mid)"));
				#endif
			#elif defined macosx
			char macSavePath[1000];
			char* envHome = getenv("HOME");
			strcpy(macSavePath, envHome);
            strcat(macSavePath, "/Documents/eTar MIDI");
			saveFilePath = QFileDialog::getSaveFileName(this, tr("Save Midi File"), macSavePath, tr("Midi File (*.mid)"));
			#else
			saveFilePath = QFileDialog::getSaveFileName(this, tr("Save Midi File"), ".//midi", tr("Midi File (*.mid)"));
			#endif
        
			if (saveFilePath == NULL){
				#ifdef debugMsg
					consoleWriteWarning("Save File Path is NULL");
				#endif
			} else {
				recordFlag = true;

				QFileInfo saveFileInfo(saveFilePath);
				QString saveFileName = saveFileInfo.fileName();
				MainWindowImpl::recCurFile->setText(saveFileName);

				//disable/enable buttons
				MainWindowImpl::recPlayButton->setEnabled(false);
				MainWindowImpl::recPlayStopButton->setEnabled(false);
				MainWindowImpl::recOffButton->setEnabled(true);
//				MainWindowImpl::curRecLbl->setText("On");
				MainWindowImpl::recStatus->setText("Recording: On");

				byteCount = 17;										//reset byte count
				//recordBPM = MainWindowImpl::recBPM->value();		//get BPM
				recordBPM = 120;
				//key = getVirKeyValue();                                //get Key Value for keysignature
				key = getKeySigValue(0);
				MPQN = MICRO_PER_MIN / recordBPM;					//Microseconds per Quarternote
				lengthOfTick = MPQN / 128;							//length of a single delta tick

				//turn MPQN into 3 bytes
				MPQN_buffer = MPQN;
				MPQN_byte1 = (int)MPQN_buffer / 65536;
				MPQN_buffer = (int)MPQN_buffer % 65536;
				MPQN_byte2 = (int)MPQN_buffer / 256;
				MPQN_buffer = (int)MPQN_buffer % 256;
				MPQN_byte3 = (int)MPQN_buffer / 1;

				//fill tempo event
				tempoEvent[0] = 0x00;		//delta-time
				tempoEvent[1] = 0xFF;		//meta-event
				tempoEvent[2] = 0x51;		//tempo change
				tempoEvent[3] = 0x03;		//3 data bits
				tempoEvent[4] = MPQN_byte1;	//data
				tempoEvent[5] = MPQN_byte2;	//data
				tempoEvent[6] = MPQN_byte3;	//data

				//fill key sig event
				keySigEvent[0] = 0x00;		//delta-time
				keySigEvent[1] = 0xFF;		//meta event
				keySigEvent[2] = 0x59;		//key signature
				keySigEvent[3] = 0x02;		//2 data bits
				keySigEvent[4] = key;		//our key value
				keySigEvent[5] = 0x00;		//major scale

				if(getGMStatus() == true){
					programEvent[0] = 0x00;
					programEvent[1] = 0xC0;
					programEvent[2] = (unsigned int)getCurrentProgram();
				}

				#ifdef linux_app
				saveFilePath.append(".mid");
				#endif

				//midiFilePath = saveFilePath;
				ba2 = saveFilePath.toLocal8Bit();
				saveFile = ba2.data();

				ourFile = fopen (saveFile, "wb");									//open midifile
				fwrite (header, 1, sizeof(header), ourFile);						//write midi header
				fwrite (trackHeader, 1, sizeof(trackHeader), ourFile);				//write track header
				fwrite (sizeInBytes, 1, sizeof(sizeInBytes), ourFile);				//write byte size
				//fwrite (tempoEvent, 1, sizeof(tempoEvent), ourFile);				//write tempo event
				fwrite (keySigEvent, 1, sizeof(keySigEvent), ourFile);				//write key signature event

				//byteCount = byteCount - sizeof(tempoEvent);

				if (getGMStatus() == true){
					fwrite (programEvent, 1, sizeof(programEvent), ourFile);		//write sustain event
					byteCount = byteCount + 3;
				}

				//if the soundfont requires it, write the sustain pedal event
				if (sustainEnabled(0) == true) {
					fwrite (sustainEvent, 1, sizeof(sustainEvent), ourFile);		//write sustain event
					byteCount = byteCount + 4;
				}

				time2 = 0;
				consoleWriteStatus("Begin Recording");
			}
		} else { //Multi Track MIDI
            #ifdef ubuntu_dev
                saveFilePath = QFileDialog::getSaveFileName(this, tr("Save Midi File"), "./midi", tr("Midi File (*.mid)"));
            #elif defined ubuntu
                #ifdef freeVersion
                    saveFilePath = QFileDialog::getSaveFileName(this, tr("Save Midi File"), "/usr/share/vTar Lite/Data/midi", tr("Midi File (*.mid)"));
                #else
                    saveFilePath = QFileDialog::getSaveFileName(this, tr("Save Midi File"), "/usr/share/vTar/Data/midi", tr("Midi File (*.mid)"));
                #endif
            #elif defined macosx
                char tmpSavePath[1000];
                char macSavePath[1000];
                char* envHome = getenv("HOME");
                strcpy(macSavePath, envHome);
                strcat(macSavePath, "/Documents/eTar MIDI");
                saveFilePath = QFileDialog::getSaveFileName(this, tr("Save Midi File"), macSavePath, tr("Midi File (*.mid)"));
            #else
                saveFilePath = QFileDialog::getSaveFileName(this, tr("Save Midi File"), ".//midi", tr("Midi File (*.mid)"));
            #endif
        
			if (saveFilePath == NULL){
				#ifdef debugMsg
					consoleWriteWarning("Save File Path is NULL");
				#endif
			} else {
				int numDev = numOfDevices();

				#ifdef debugMsg
					tmpNum.setNum(numDev);
					consoleWriteStatus(tmpNum + " track files");
				#endif

				QString tmpVal, tmpPath;
				QByteArray tmpBa;

				recordFlag = true;

				//disable/enable buttons
				MainWindowImpl::recPlayButton->setEnabled(false);
				MainWindowImpl::recPlayStopButton->setEnabled(false);
				MainWindowImpl::recOffButton->setEnabled(true);
//				MainWindowImpl::curRecLbl->setText("On");
				MainWindowImpl::recStatus->setText("Recording: On");

				recordBPM = 120;
				MPQN = MICRO_PER_MIN / recordBPM;	//Microseconds per Quarternote
				lengthOfTick = MPQN / 128;			//length of a single delta tick

				//turn MPQN into 3 bytes
				MPQN_buffer = MPQN;
				MPQN_byte1 = (int)MPQN_buffer / 65536;
				MPQN_buffer = (int)MPQN_buffer % 65536;
				MPQN_byte2 = (int)MPQN_buffer / 256;
				MPQN_buffer = (int)MPQN_buffer % 256;
				MPQN_byte3 = (int)MPQN_buffer / 1;

				for (int x = 0; x < numDev; x++){
					key = getKeySigValue(x);                                //get Key Value for keysignature

					//fill key sig event
					keySigEvent[0] = 0x00;		//delta-time
					keySigEvent[1] = 0xFF;		//meta event
					keySigEvent[2] = 0x59;		//key signature
					keySigEvent[3] = 0x02;		//2 data bits
					keySigEvent[4] = key;		//our key value
					keySigEvent[5] = 0x00;		//major scale

					programEvent[0] = 0x00;
					programEvent[1] = 0xC0;
					programEvent[2] = (unsigned int)getSfIndex(x);
					//programEvent[2] = (unsigned int)getCurrentProgram();

					tmpVal.setNum(x);

#ifdef windows
					tmpPath = ".//midi/trk";
#elif defined macosx
                    strcpy(tmpSavePath, envHome);
                    strcat(tmpSavePath, "/Documents/eTar MIDI/trk");
                    tmpPath = tmpSavePath;
#endif

					tmpPath.append(tmpVal);
					tmpPath.append(".txt");

					trackPath[x] = tmpPath;

					tmpBa = tmpPath.toLocal8Bit();
					tmpSFile = tmpBa.data();
				
					trackFile[x] = fopen (tmpSFile, "wb");

					fwrite (trackHeader, 1, sizeof(trackHeader), trackFile[x]);				//write track header
					fwrite (sizeInBytes, 1, sizeof(sizeInBytes), trackFile[x]);				//write byte size
					fwrite (keySigEvent, 1, sizeof(keySigEvent), trackFile[x]);				//write key signature event
					fwrite (programEvent, 1, sizeof(programEvent), trackFile[x]);		//write sustain event

					trkByteCnt[x] = 13;

					//if the soundfont requires it, write the sustain pedal event
					if (sustainEnabled(x) == true) {
						fwrite (sustainEvent, 1, sizeof(sustainEvent), trackFile[x]);		//write sustain event
						trkByteCnt[x] = trkByteCnt[x] + 4;
					}

					stopTime[x] = 0;
				}
			}
		}
    } else {
		consoleWriteWarning("Already recording");
    }
}

/***************************************************************\
* Name: recordOffPressed()									    *
* Parameters: ---												*
* Description: When the user presses the record stop button		*
* this function is called. It will check if the program is		*
* currently recording, and if so, it will add the track out		*
* data to the MIDI file, adjust the total byte record of the	*
* file and close the file. It will deactivate the recording		*
* flag as well.													*
\***************************************************************/
void MainWindowImpl::recordOffPressed() {
	QString tmpNum, tmpNum2;
	
	if (recordingOn() == true) {
		if (isConcertMode() == false){
			recordFlag = false;
			
			//enable buttons
			MainWindowImpl::recPlayButton->setEnabled(true);
			MainWindowImpl::recPlayStopButton->setEnabled(true);
//			MainWindowImpl::curRecLbl->setText("Off");
			MainWindowImpl::recStatus->setText("Recording: Off");

			#ifdef debugMsg
				tmpNum.setNum(byteCount);
				consoleWriteStatus("Total Recorded Bytes = " + tmpNum);
			#endif

			fwrite (trackOut, 1, sizeof(trackOut), ourFile); //write end of track event

			//put byteCount into 3 bytes
			int temp;
			temp = byteCount;
			byteCount_byte1 = temp / 65536;
			temp = temp % 65536;
			byteCount_byte2 = temp / 256;
			temp = temp % 256;
			byteCount_byte3 = temp / 1;

			//fill the sizeInBytes array
			sizeInBytes[0] = 0x00;
			sizeInBytes[1] = byteCount_byte1;
			sizeInBytes[2] = byteCount_byte2;
			sizeInBytes[3] = byteCount_byte3;

			//seek to the correct position (doesnt change) and write it
			fseek (ourFile, 18, SEEK_SET );
			fwrite (sizeInBytes, 1, sizeof(sizeInBytes), ourFile);

			//close midifile
			fclose (ourFile);

			#ifdef virtualEtar
				recVir = getVirtualPointer();
				recShare = getSharePtr();
				recVir->shareQuickSendBtn->setEnabled(true);
				recShare->setAttachment(saveFilePath);
				recShare->updateFileList();
			#elif defined win_smtp
				shaSetAttachment(saveFilePath);
				shaUpdateFileList();
			#endif

		} else { //Multi Track
			recordFlag = false;
			int temp;
			QByteArray midiBa, trackBa;
			char *tmpMidiFile, *tmpTrkFile;
			
			int conNum = numOfDevices();

			for (int x = 0; x < conNum; x++){
				fwrite (trackOut, 1, sizeof(trackOut), trackFile[x]); //write end of track event

				temp = trkByteCnt[x];
				byteCount_byte1 = temp / 65536;
				temp = temp % 65536;
				byteCount_byte2 = temp / 256;
				temp = temp % 256;
				byteCount_byte3 = temp / 1;

				//fill the sizeInBytes array
				sizeInBytes[0] = 0x00;
				sizeInBytes[1] = byteCount_byte1;
				sizeInBytes[2] = byteCount_byte2;
				sizeInBytes[3] = byteCount_byte3;

				//seek to the correct position (doesnt change) and write it
				fseek (trackFile[x], 4, SEEK_SET );
				fwrite (sizeInBytes, 1, sizeof(sizeInBytes), trackFile[x]);
				fclose(trackFile[x]);

				#ifdef debugMsg
					tmpNum.setNum(x+1);
					tmpNum2.setNum(trkByteCnt[x]);
					consoleWriteStatus("Track " + tmpNum + " total bytes = " + tmpNum2);
				#endif
			}
				
			#ifdef debugMsg
				consoleWriteStatus("Creating " + saveFilePath);
				tmpNum.setNum(conNum);
				consoleWriteStatus(tmpNum + " tracks");
			#endif

			midiBa = saveFilePath.toLocal8Bit();
			tmpMidiFile = midiBa.data();

			multiHeader[11] = conNum; //Sets track num in header. won't work for over 255 tracks

			midiFile.open(tmpMidiFile, fstream::out | fstream::binary);
			midiFile.write(multiHeader, sizeof(multiHeader));

			for (int x = 0; x < conNum; x++){
				trackBa = trackPath[x].toLocal8Bit();
				tmpTrkFile = trackBa.data();
				trkFile.open(tmpTrkFile, fstream::in | fstream::binary);

				trkFile.seekg(0, trkFile.end);
				int len = trkFile.tellg();
				trkFile.seekg(0, trkFile.beg);

				char * trkBuff = new char[len];

				trkFile.read(trkBuff, len);

				#ifdef debugMsg
				if (trkFile){
					tmpNum.setNum(len);
					consoleWriteStatus("All " + tmpNum + " bytes read successfuly");
				} else {
					tmpNum.setNum(trkFile.gcount());
					consoleWriteError("Only " + tmpNum + " bytes could be read");
				}
				#endif

				midiFile.write(trkBuff, len);

				trkFile.close();

				delete[] trkBuff;
			}
			midiFile.close();

			firstEvent = true;
		}
	} else {
		consoleWriteWarning("Not recording");
	}
}

/****************************************************************************************\
* Recording Time Functions															     *
\****************************************************************************************/
/***************************************************************\
* Name: convertToTicks()									    *
* Parameters: int deltaTime - time between events				*
* Description: This function is passed a delta time value.		*
* On a Windows system this value is in milliseconds, and on		*
* a Linux system this value is in microseconds. The				*
* lengthOfTick variable is in microseconds. It will calculate	*
* the number of ticks that has occured in the delta time value	*
* and return that number.										*
\***************************************************************/
float convertToTicks (int deltaTime) {
    float numOfTicks;
#ifdef windows
    numOfTicks = (((float)deltaTime * 1000) / lengthOfTick);
#elif defined macosx
    numOfTicks = (float)deltaTime / lengthOfTick;
#elif defined linux_app
    numOfTicks = (float)deltaTime / lengthOfTick;
#else
    numOfTicks = (int)((float)deltaTime / lengthOfTick);
#endif
    return numOfTicks;
}

/***************************************************************\
* Name: getTimeInMSec()											*
* Parameters: ---												*
* Description: When this function is called it will get the		*
* current time of day. On a Windows system this value is in		*
* milliseconds and on a Linux system this value is in			*
* microseconds. The time value is then returned.				*
\***************************************************************/
unsigned int getTimeInMsec() {
#ifdef windows
    SYSTEMTIME tv;
    GetSystemTime(&tv);
    return (((tv.wMinute * 60) + tv.wSecond) * 1000) + tv.wMilliseconds;
#else
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000000 ) + tv.tv_usec;
#endif
}

/****************************************************************************************\
* Recording Write Functions				     											     *
\****************************************************************************************/
/***************************************************************\
* Name: writeNoteOn(unsigned int, unsigned int)					*
* Parameters: unsigned int noteNum - note number to be written  *
* unsigned int veloc - velocity value to be written				*
* Description: If the user plays a note while the recording		*
* flag is active, this function will be called for the note on	* 
* event. It is passed the note number and velocity of the		*
* event. It will get the current time, store it, and calculate	*
* the delta time value based on the saved time of the last		*
* event. It then converts the delta time value into a Variable	*
* Length Value. The note on status, note number, velocity, and	*
* delta time will then be written into the MIDI file.			*				
\***************************************************************/
void writeNoteOn(unsigned int noteNum, unsigned int veloc, int tNum) {
	unsigned long temp;
	unsigned long buffer;
	unsigned char tempByte[1];
	QString tmpNum;
	recMe = getWindowPointer();

	if (recMe->isConcertMode() == false){ //Single Track MIDI
		if (recordChord == false){
			//get current time
			time1 = getTimeInMsec();

			#ifdef debugMsg
				tmpNum.setNum(time1);
				recMe->consoleWriteStatus("Note On Time: " + tmpNum);
			#endif

			if (time2 != 0) {
				//find difference from last event
				delta1 = time1 - time2;

				#ifdef debugMsg
					tmpNum.setNum(delta1);
					recMe->consoleWriteStatus("Time Diff.: " + tmpNum);
				#endif

				//convert to delta ticks
				deltaOffOn = convertToTicks(delta1);
				
			} else {
				deltaOffOn = 0;
			}

			#ifdef debugMsg
				tmpNum.setNum(deltaOffOn);
				recMe->consoleWriteStatus("# Ticks: " + tmpNum);
			#endif			
		} else if (recordChord == true){
			if (time2 == 0){
				deltaOffOn = 0;
				time2 = 1;
			} else {
				#ifdef windows
					deltaOffOn = convertToTicks(1000);
				#else
					deltaOffOn = convertToTicks(1000000);
				#endif
			}
		}
		//BEGIN CONVERT DELTA-TIME TO VLV
		temp = (unsigned long)deltaOffOn;
		buffer = temp & 0x7F;

		while ( (temp >>= 7) )
		{
			buffer <<= 8;
			buffer |= ((temp & 0x7F) | 0x80);
		}

		while (TRUE)
		{
			tempByte[0] = buffer & 0xFF;
			fwrite(tempByte ,1 ,sizeof(tempByte) ,ourFile); //writes the delta-time byte
			byteCount = byteCount + 1;						//increases byte count

			if (buffer & 0x80) {
				buffer >>= 8;

			} else {
				break;
			}

		}
		//END CONVERT DELTA-TIME TO VLV

		//fill note event
		noteEvent[0] = 0x90;
		noteEvent[1] = noteNum;
		noteEvent[2] = veloc;

		//write noteOn event
		fwrite(noteEvent, 1, sizeof(noteEvent), ourFile);
		byteCount = byteCount + 3;

	} else { //Multi-Track MIDI
		//get current time
		startTime[tNum] = getTimeInMsec();

		if (stopTime[tNum] != 0) {
			//find difference from last event
			dOne[tNum] = startTime[tNum] - stopTime[tNum];

			//convert to delta ticks
			dOffOn[tNum] = convertToTicks(dOne[tNum]);

		} else {
			if (firstEvent == true){
				dOffOn[tNum] = 0;
				recStartTime = startTime[tNum];
				firstEvent = false;
			} else {
				dOne[tNum] = startTime[tNum] - recStartTime;
				dOffOn[tNum] = convertToTicks(dOne[tNum]);
			}
		}

		//BEGIN CONVERT DELTA-TIME TO VLV
		temp = (unsigned long)dOffOn[tNum];
		buffer = temp & 0x7F;

		while ( (temp >>= 7) )
		{
			buffer <<= 8;
			buffer |= ((temp & 0x7F) | 0x80);
		}

		while (TRUE)
		{
			tempByte[0] = buffer & 0xFF;
			fwrite(tempByte ,1 ,sizeof(tempByte) ,trackFile[tNum]);	//writes the delta-time byte
			trkByteCnt[tNum] = trkByteCnt[tNum] + 1;				//increases byte count

			if (buffer & 0x80) {
				buffer >>= 8;

			} else {
				break;
			}

		}
		//END CONVERT DELTA-TIME TO VLV

		//fill note event
		noteEvent[0] = 0x90;
		noteEvent[1] = noteNum;
		noteEvent[2] = veloc;

		//write noteOn event
		fwrite(noteEvent, 1, sizeof(noteEvent), trackFile[tNum]);
		trkByteCnt[tNum] = trkByteCnt[tNum] + 3;
	}
}

/***************************************************************\
* Name: writeChordOn(unsigned int, unsigned int)				*
* Parameters: unsigned int chordNum - note number to be written *
* unsigned int cVeloc - velocity value to be written			*
* Description: This function is used to write the note of a		*
* chord with 0 delta time. This way all the notes of a chord	*
* occur at exactly the same time.								*
\***************************************************************/
void writeChordOn(unsigned int chordNum, unsigned int cVeloc) {
    //fill note event
    noteEvent[0] = 0x90;
    noteEvent[1] = chordNum;
    noteEvent[2] = cVeloc;

    //delta-time = 0
    delta[0] = 0x00;

    //write noteOn event
    fwrite(delta, 1, 1, ourFile);
    fwrite(noteEvent, 1, sizeof(noteEvent), ourFile);
    byteCount = byteCount + 4;
}

/***************************************************************\
* Name: writeNoteOff(unsigned int, unsigned int)					*
* Parameters: unsigned int noteNum - note number to be written  *
* unsigned int veloc - velocity value to be written				*
* Description: If the user plays a note while the recording		*
* flag is active, this function will be called for the note off	* 
* event. It is passed the note number and velocity of the		*
* event. It will get the current time, store it, and calculate	*
* the delta time value based on the saved time of the last		*
* event. It then converts the delta time value into a Variable	*
* Length Value. The note off status, note number, velocity, and	*
* delta time will then be written into the MIDI file.			*				
\***************************************************************/
void writeNoteOff(unsigned int noteNum, unsigned int veloc, int tNum) {
	unsigned long temp;
	unsigned long buffer;
	unsigned char tempByte[1];
	QString tmpNum;
	recMe = getWindowPointer();
	

	if (recMe->isConcertMode() == false){ //Single Track MIDI
		if (recordChord == false){
			//get current time
			time2 = getTimeInMsec();
			#ifdef debugMsg
				tmpNum.setNum(time2);
				recMe->consoleWriteStatus("Note Off Time: " + tmpNum);
			#endif

			//find difference from last event
			delta2 = time2 - time1;

			#ifdef debugMsg
				tmpNum.setNum(delta2);
				recMe->consoleWriteStatus("Time Diff.: " + tmpNum);
			#endif

			//convert to delta ticks
			deltaOnOff = convertToTicks(delta2);

			#ifdef debugMsg
				tmpNum.setNum(deltaOnOff);
				recMe->consoleWriteStatus("# Ticks: " + tmpNum);
			#endif

		} else if (recordChord == true){
			#ifdef windows
				deltaOnOff = convertToTicks(1000);
			#else
				deltaOnOff = convertToTicks(1000000);
			#endif
		}

		//BEGIN CONVERT DELTA-TIME TO VLV
		temp = (unsigned long)deltaOnOff;
		buffer = temp & 0x7F;

		while ( (temp >>= 7) )
		{
			buffer <<= 8;
			buffer |= ((temp & 0x7F) | 0x80);
		}

		while (TRUE)
		{
			tempByte[0] = buffer & 0xFF;
			fwrite(tempByte ,1 ,sizeof(tempByte) ,ourFile); //writes the delta-time byte
			byteCount = byteCount + 1;

			if (buffer & 0x80) {
				buffer >>= 8;

			} else {
				break;
			}

		}

		//END CONVERT DELTA-TIME TO VLV

		//fill note event
		noteEvent[0] = 0x80;
		noteEvent[1] = noteNum;
		noteEvent[2] = veloc;

		//write noteOff event
		fwrite(noteEvent, 1, sizeof(noteEvent), ourFile);
		byteCount = byteCount + 3;
	} else { //Multi Track MIDI
		//get current time
		stopTime[tNum] = getTimeInMsec();

		//find difference from last event
		dTwo[tNum] = stopTime[tNum] - startTime[tNum];

		//convert to delta ticks
		dOnOff[tNum] = convertToTicks(dTwo[tNum]);

		//BEGIN CONVERT DELTA-TIME TO VLV
		temp = (unsigned long)dOnOff[tNum];
		buffer = temp & 0x7F;

		while ( (temp >>= 7) )
		{
			buffer <<= 8;
			buffer |= ((temp & 0x7F) | 0x80);
		}

		while (TRUE)
		{
			tempByte[0] = buffer & 0xFF;
			fwrite(tempByte ,1 ,sizeof(tempByte) ,trackFile[tNum]); //writes the delta-time byte
			trkByteCnt[tNum] = trkByteCnt[tNum] + 1;

			if (buffer & 0x80) {
				buffer >>= 8;

			} else {
				break;
			}

		}

		//END CONVERT DELTA-TIME TO VLV

		//fill note event
		noteEvent[0] = 0x80;
		noteEvent[1] = noteNum;
		noteEvent[2] = veloc;

		//write noteOff event
		fwrite(noteEvent, 1, sizeof(noteEvent), trackFile[tNum]);
		trkByteCnt[tNum] = trkByteCnt[tNum] + 3;
	}
}

/***************************************************************\
* Name: writeChordOff(unsigned int, unsigned int)				*
* Parameters: unsigned int chordNum - note number to be written *
* unsigned int cVeloc - velocity value to be written			*
* Description: This function is used to write the note off of a	*
* chord with 0 delta time. This way all the notes of a chord	*
* end at exactly the same time.								*
\***************************************************************/
void writeChordOff(unsigned int chordNum, unsigned int cVeloc) {
    //fill note event
    noteEvent[0] = 0x80;
    noteEvent[1] = chordNum;
    noteEvent[2] = cVeloc;

    //delta-time = 0
    delta[0] = 0x00;

    //write noteOn event
    fwrite(delta, 1, 1, ourFile);
    fwrite(noteEvent, 1, sizeof(noteEvent), ourFile);
    byteCount = byteCount + 4;
}

/***************************************************************\
* Name: writePitchBend(unsigned int)							*
* Parameters: unsigned int pBend - pitch bend value to be		*
* written.														*
* Description: If the user plays a note while the recording		*
* flag is active, this function will be called for the pitch	*
* bend event. It is passed the pitch bend value of the event.	*
* The delta time value of a pitch bend event is always 0. The	*
* pitch bend value is then broken up into MSB and LSB like the	*
* MIDI file expects, and all the data is written to the file.	*				
\***************************************************************/
void writePitchBend(unsigned int pBend, int tNum) {
	recMe = getWindowPointer();
    unsigned int pitchBendMSB, pitchBendLSB;

    //values to write to midi file.
    pitchBendMSB = (pBend & 0xFF00) >> 7;  //based off value = MSB * 128 + LSB
    pitchBendLSB = pBend & 0xFF;

    //delta-time = 0
    delta[0] = 0x00;

    //fill noteevent
    noteEvent[0] = 0xE0;
    noteEvent[1] = pitchBendLSB; //pitch bend lsb
    noteEvent[2] = pitchBendMSB; //msb

	//write delta-time and the pitchbend event
	if (recMe->isConcertMode() == false) { //Single Track
		fwrite(delta, 1, 1, ourFile);
		fwrite(noteEvent, 1, sizeof(noteEvent), ourFile);
		byteCount = byteCount + 4;
	} else { //Multi Track
		fwrite(delta, 1, 1, trackFile[tNum]);
		fwrite(noteEvent, 1, sizeof(noteEvent), trackFile[tNum]);
		trkByteCnt[tNum] = trkByteCnt[tNum] + 4;
	}
}

/***************************************************************\
* Name: writeProgramChange(unsigned int)						*
* Parameters: unsigned int pChange - program value				*
* Description: When the user selects a new program (instrument) *
* from the sound bank while recording, this function is passed  *
* the program number. It will write the program change value    *
* into the open midi file, and when played back, the instrument *
* will change                                                   *
\***************************************************************/
void writeProgramChange(unsigned int pChange, int tNum) {
	recMe = getWindowPointer();

    programEvent[0] = 0x00;
    programEvent[1] = 0xC0;
    programEvent[2] = pChange;

	if (recMe->isConcertMode() == false) {
		fwrite(programEvent, 1, sizeof(programEvent), ourFile);
		byteCount = byteCount + 3;
	} else {
		fwrite(programEvent, 1, sizeof(programEvent), trackFile[tNum]);
		trkByteCnt[tNum] = trkByteCnt[tNum] + 3;
	}
}

/***************************************************************\
* Name: writeSustainState(bool)         						*
* Parameters: bool sustainState - value of sustain				*
* Description: At the start of recording and everytime the      *
* sustain is toggled when recording is active, this function    *
* will be called. It generates the sustain message based on the *
* bool variable, and writes it to the file.                     *
\***************************************************************/
void writeSustainEvent(bool sustainState, int tNum){
	recMe = getWindowPointer();

    if (sustainState == false){
        sustainEvent[0] = 0x00;
        sustainEvent[1] = 0xB0;
        sustainEvent[2] = 0x40;
        sustainEvent[3] = 0x00;
    } else {
        sustainEvent[0] = 0x00;
        sustainEvent[1] = 0xB0;
        sustainEvent[2] = 0x40;
        sustainEvent[3] = 0x64;
    }

	if (recMe->isConcertMode() == false) {
		fwrite(sustainEvent, 1, sizeof(sustainEvent), ourFile);
		byteCount = byteCount + 4;
	} else {
		fwrite(sustainEvent, 1, sizeof(sustainEvent), trackFile[tNum]);
		trkByteCnt[tNum] = trkByteCnt[tNum] + 4;
	}
}

void createMidiFile(){

}

/****************************************************************************************\
* Recording Playback Functions				     									     *
\****************************************************************************************/
/***************************************************************\
* Name: startRecordSynth()										*
* Parameters: N/A												*
* Description: This function is called to start a FluidSynth	*
* synthesizer instance to be used in the playback of recorded	*
* files. This allows an independant volume and soundfont.		*
\***************************************************************/
void MainWindowImpl::startRecordSynth(){
    if (recordSynthFlag == false) {
        recSynth = new_fluid_synth(settings);
        recDriver = new_fluid_audio_driver(settings, recSynth);
		

#ifdef virtualEtar
    recVir = getVirtualPointer();

    //load whatever soundfont you need
	#ifdef windows
			recVir->virPlaySfontId = fluid_synth_sfload(recSynth, ".//soundfonts//TimGM6mb.sf2", 1);
	#elif defined ubuntu_dev
			recVir->virPlaySfontId = fluid_synth_sfload(recSynth, "./soundfonts/TimGM6mb.sf2", 1);
	#elif defined ubuntu
		#ifdef freeVersion
				recVir->virPlaySfontId = fluid_synth_sfload(recSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
		#else
				recVir->virPlaySfontId = fluid_synth_sfload(recSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#elif defined macosx
		#ifdef freeVersion
				recVir->virPlaySfontId = fluid_synth_sfload(recSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#else
				recVir->virPlaySfontId = fluid_synth_sfload(recSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#else
			recVir->virPlaySfontId = fluid_synth_sfload(recSynth, "./soundfonts/TimGM6mb.sf2", 1);
	#endif

#else
	#ifdef windows
			play_sfont_id = fluid_synth_sfload(recSynth, ".//soundfonts//TimGM6mb.sf2", 1);
	#elif defined ubuntu_dev
			play_sfont_id = fluid_synth_sfload(recSynth, "./soundfonts/TimGM6mb.sf2", 1);
	#elif defined ubuntu
		#ifdef freeVersion
				play_sfont_id = fluid_synth_sfload(recSynth, "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
		#else
				play_sfont_id = fluid_synth_sfload(recSynth, "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#elif defined macosx
		#ifdef freeVersion
				play_sfont_id = fluid_synth_sfload(recSynth, "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
		#else
                play_sfont_id = fluid_synth_sfload(recSynth, "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
                //play_sfont_id = fluid_synth_sfload(recSynth, "../Resources/soundfonts/TimGM6mb.sf2", 1);
		#endif
	#else
                        play_sfont_id = fluid_synth_sfload(recSynth, "/home/balute/soundfonts/TimGM6mb.sf2", 1);
	#endif
#endif
		#ifdef debugMsg
			consoleWriteStatus("Record synthesizer successfully set up");
		#endif
        recordSynthFlag = true;
    }
}

/***************************************************************\
* Name: endRecordSynth()										*
* Parameters: N/A												*
* Description: This function is called to end the Recording		*
* Playback FluidSynth Synthesizer instance.						*
\***************************************************************/
void MainWindowImpl::endRecordSynth(){
	
    if (recordSynthFlag == true) {
        if (recordPlayback == true){
			#ifdef debugMsg
				consoleWriteStatus("Player active. Ending..");
			#endif
            delete_fluid_player(recordPlayer);
        }
        delete_fluid_audio_driver(recDriver);
        delete_fluid_synth(recSynth);

        recordSynthFlag = false;

		#ifdef debugMsg
			consoleWriteStatus("Playback synthesizer successfully ended");
		#endif
    }
}

/***************************************************************\
* Name: getPlaybackSynth()										*
* Parameters: N/A												*
* Return Type: fluid_synth_t* - pointer to Synth instance		*
* Description: This function returns a pointer to the recording	*
* playback synth instance.										*
\***************************************************************/
fluid_synth_t* getPlaybackSynth(){
    return recSynth;
}

/***************************************************************\
* Name: changePlaybackVolume(int)								*
* Parameters: int playGain - gain to set to						*
* Description: This function is called to change the volume of	*
* the recording playback synthesizer. It uses a gain scale of	*
* 1-10, then multiplies by 12.7 to get it on the MIDI scale of	*
* 1-127															*
\***************************************************************/
void changePlaybackVolume(int playGain){
    playGain = playGain * 12.7;
    for (int x = 0; x < 16; x++){
        fluid_synth_cc(recSynth, x, 0x07, playGain);
    }
}

/***************************************************************\
* Name: playRecordedMidi()									    *
* Parameters: N/A												*
* Description: When the user presses the Playback button on the	*
* Record screen, this function is called. If playback is not	*
* already active, it will get the main synthesizer and create a	*
* MIDI Player using it. The file path of what was just recorded	*
* is saved, and is used as the file to play with the MIDI		*
* Player. If it is a valid MIDI file, it will play what was just*
* recorded and set a flag indicating so.						*
\***************************************************************/
void MainWindowImpl::playRecordedMidi(){
	
    if (recordSynthFlag == true){
        if (recordPlayback == false){
            int isMidi;

            recordPlayer = new_fluid_player(recSynth);

            //check if valid midi file
            isMidi = fluid_is_midifile(saveFile);
            if (isMidi){
                //add .mid file then play
                fluid_player_add(recordPlayer, saveFile);
                fluid_player_play(recordPlayer);
                recordPlayback = true;
                recPlayStatus->setText("Playback: On");
				#ifdef debugMsg
					consoleWriteStatus("MIDI Player now playing");
				#endif
            } else {
                consoleWriteWarning("Not a suitable MIDI file");
            }
        } else {
            consoleWriteWarning("Already playing");
        }
    } else {
        consoleWriteWarning("Playback synth not active");
    }
}

/***************************************************************\
* Name: stopRecordedMidi()									    *
* Parameters: N/A												*
* Description: When the user presses the Stop Playback button	*
* on the Record screen, this function is called. It checks if	*
* playback is currently active, and if so deletes the FluidSynth*
* player being uses, effecively stopping the playback. The		*
* change is reflected in the GUI and the flag is appropriately	*
* set.															*
\***************************************************************/
void MainWindowImpl::stopRecordedMidi(){
	
    if(recordSynthFlag == true){
        if (recordPlayback == true) {
            delete_fluid_player(recordPlayer);
            recordPlayback = false;
            MainWindowImpl::recPlayStatus->setText("Playback: Off");
			#ifdef debugMsg
				consoleWriteStatus("MIDI Player stopped");
			#endif
        } else {
            consoleWriteWarning("Nothing to stop");
        }
    } else {
        consoleWriteWarning("Playback synth not active");
    }
}
/****************************************************************************************\
* Recording Misc Functions				     										     *
\****************************************************************************************/
/***************************************************************\
* Name: getKeyValue()											*
* Parameters: ---												*
* Description: This function will find the key signature value	*
* expected by a MIDI file based on the user selection in the	*
* GUI drop down menu. It takes the current index value of the	*
* drop down menu and relates it to a key signature value, then	*
* returns this value.											*
\***************************************************************/
int getKeyValue() {
    int recScaleSelect;

    recMe = getWindowPointer();
    recScaleSelect = recMe->recordTonic->currentIndex();

    if (recScaleSelect == 0) {
        return 7;	//C# / A#
    } else if (recScaleSelect == 1) {
        return 6;	//F# / D#
    } else if (recScaleSelect == 2) {
        return 5;	//B / G#
    } else if (recScaleSelect == 3) {
        return 4;	//E / C#
    } else if (recScaleSelect == 4) {
        return 3;	//A / F#
    } else if (recScaleSelect == 5) {
        return 2;	//D / B
    } else if (recScaleSelect == 6) {
        return 1;	//G / E
    } else if (recScaleSelect == 7) {
        return 0;	//C / A
    } else if (recScaleSelect == 8) {
        return -1;	//F / D
    } else if (recScaleSelect == 9) {
        return -2;	//Bb / G
    } else if (recScaleSelect == 10) {
        return -3;	//Eb / C
    } else if (recScaleSelect == 11) {
        return -4;	//Ab / F
    } else if (recScaleSelect == 12) {
        return -5;	//Db / Bb
    } else if (recScaleSelect == 13) {
        return -6;	//Gb / Eb
    } else if (recScaleSelect == 14) {
        return -7;	//Cb / Ab
    }
}

/***************************************************************\
* Name: recordingOn()										    *
* Parameters: N/A												*
* Description: This function will return the status of the		*
* Recording On flag. It is used by other functions to get the	*
* status of the recording feature.								*
\***************************************************************/
bool recordingOn(){
    if (recordFlag == true){
        return true;
    } else {
        return false;
    }
}

/***************************************************************\
* Name: recordingPlaybackOn()								    *
* Parameters: N/A												*
* Description: This function will return the status of the		*
* Recording Playback On flag. It is used by other functions to  *
* get the status of the recording playback feature.				*
\***************************************************************/
bool recPlaybackOn(){
    if (recordPlayback == true){
        return true;
    } else {
        return false;
    }
}

/***************************************************************\
* Name: setChordFlag(bool)									    *
* Parameters: bool tempCFlag - what to set flag to 				*
* Description: This function set the record flag to whatever	*
* is passed to it as a bool value.								*
\***************************************************************/
void setChordFlag(bool tempCFlag){
    recordChord = tempCFlag;
}

/****************************************************************************************\
* Vector Functions		     											     *
\****************************************************************************************/
/***************************************************************\
* Name:void newRecVectorElement								    *
* Parameters: N/A												*
* Description: This function will resize all vectors used in	*
* record.cpp to be 1 element larger. If the vector needs a		*
* default value, that value is passed to it though append().	*
\***************************************************************/
void newRecVectorElement(){
	trkByteCnt.append(13);
	startTime.resize(startTime.size() + 1);
	stopTime.resize(stopTime.size() + 1);
	dOne.resize(dOne.size() + 1);
	dTwo.resize(dTwo.size() + 1);
	dOnOff.resize(dOnOff.size() + 1);
	dOffOn.resize(dOffOn.size() + 1);
	trackPath.resize(trackPath.size() + 1);
	trackFile.resize(trackFile.size() + 1);
}

/***************************************************************\
* Name: void delRecVectorElement							    *
* Parameters: int vPos - vector position						*
* Description: This function will remove the element at position*
* vPos in all vectors used by record.cpp						*
\***************************************************************/
void delRecVectorElement(int vPos){
	trkByteCnt.remove(vPos);
	startTime.remove(vPos);
	stopTime.remove(vPos);
	dOne.remove(vPos);
	dTwo.remove(vPos);
	dOnOff.remove(vPos);
	dOffOn.remove(vPos);
	trackPath.remove(vPos);
	trackFile.remove(vPos);
}

/***************************************************************\
* Name:	void delRecVector									    *
* Parameters: N/A												*
* Description: This function will clear all vectors used in		*
* record.cpp and release all memory used by them.				*
\***************************************************************/
void delRecVector(){
	trkByteCnt.clear();
	startTime.clear();
	stopTime.clear();
	dOne.clear();
	dTwo.clear();
	dOnOff.clear();
	dOffOn.clear();
	trackPath.clear();
	trackFile.clear();
}
#endif
