#include "StdAfx.h"
#include "winmm.h"
#include "recording.h"
#include "conversion.h"
#include "freqtable.h"
#include "scale.h"
#include "vibrato.h"
#include "settings.h"

#ifdef winmm_lib
/*************************************************\
* WinMM Variables		                         *
\*************************************************/
//connection variables
char			buffer[80];
char			outBuffer[80];
unsigned char   SysXBuffer[256];
unsigned char   SysXFlag = 0;
unsigned char	outputBuffer[256];
unsigned long	err;
HMIDIIN			handle;
HMIDIOUT		outHandle;
MIDIHDR			midiHdr, midiOutHdr;
LPMIDIHDR		lpMIDIHeader, lpMIDIOutHeader;
bool midiInConnect = false;
bool midiOutConnect = false;
int midiInDeviceID = NULL;
int midiOutDeviceID = NULL;

//data processing variables
unsigned int winmm_noteNumberIn24, winmm_newNoteNumber, winmm_channel, winmm_noteNumber, winmm_velocity, \
	winmm_pitchBend;
unsigned int winmm_newPitchBend = 8192;
unsigned short winmm_vibratoBend;

double winmm_Delta_f, winmm_InputVoltage;
int winmm_vibValue;

bool usbEventNoteOn = false;
bool usbEventNoteOff = false;
bool isResonate = false;

//pointers
fluid_synth_t *winmm_synth;
MainWindowImpl *winmm_me;
//console *winmmCon;

unsigned char fByte1, fByte2, fByte3, fByte4;

typedef union _ratio {
	float f;
	unsigned char b[4];	
} myRatio;

myRatio q;
int numSteps = 0;

/*****************************************************************************************\
* WinMM Functions																		  *
\*****************************************************************************************/
/***************************************************************\
* Name: midiCallback(HMIDIIN, UINT, DWORD, DWORD, DWORd)	    *
* Parameters: HMIDIIN handle - handle to MIDI device		    *
* UINT uMsg - reason callback was invoked					    *
* DWORD dwInstance - NULL									    *
* DWORD dwParam1 - 16 bit data with entire MIDI event		    *
* DWORD dwParam2 - NULL										    *
* Description: This function acts at the callback function	    *
* for the WinMM library. Everytime the app receives data from   *
* the connected MIDI device, this function is passed all the    *
* data from that event.										    *
\***************************************************************/
void CALLBACK midiCallback(HMIDIIN handle, UINT uMsg, DWORD dwInstance, DWORD dwParam1, DWORD dwParam2)
{
	unsigned char *	ptr;
	unsigned char 	bytes;
	unsigned int   winStatus, winParam1, winParam2, winChannel, winMessage,winParam3;
	QString tmpNum, tmpNum2;
	winmm_synth = getActiveSynth();
	winmm_me = getWindowPointer();
	

	/* Determine why Windows called me */
	switch (uMsg)
	{
		/* Received some regular MIDI message */
	case MIM_DATA:
		{
			//midiTx on the pic side, sends 4 bytes: code, status , lsb , msb, but midiCallBack function, fills dwParam1 with three bytes: status, lsb , msb
			//actually dwparam1 is  |0x00|msbByte|lsbByte|statusByte|
			//so basically the first byet of midiTx on pic side apparently has another function because never reaches here
			winStatus = dwParam1 & 0x000000FF;			// midi status byte
			winParam1 = (dwParam1>>8) & 0x000000FF;		// midi param1 (noteNum)
			winParam2 = (dwParam1>>16) & 0x000000FF;	// midi param2 (velocity)




			winMessage = (winStatus>>4) & 0x0F;			// midi message type
			winChannel = winStatus & 0x0F;				// midi channel

			//0x82858483

			if (winMessage == 0x9) {//note on event
				
				winmm_noteNumber = winParam1;
				winmm_velocity = winParam2;
				if (winChannel == 2){
					isResonate = true;
				} else {
					isResonate = false;
				}

				usbEventNoteOn = true;
			} else if (winMessage == 0x8) { //note off event
				
				winmm_noteNumber = winParam1;
				winmm_velocity = winParam2;
				if (winChannel == 2){
					isResonate = true;
				} else {
					isResonate = false;
				}

				usbEventNoteOff = true;
			} else if(winMessage == 0xE)  { //pitch bend event

				QString currentFreqTable = winmm_me->freqTableSelect->currentText();
				if (usbEventNoteOn == true){ //PB after note on
					
					winmm_pitchBend = (winParam1 | winParam2 << 8);

					if (winChannel == 9){ //if it is percussion note, 

						winmm_channel = 9;
					}
					else{// no percussion note

						//if custom freq table is not selected, the received pitchbend will be used
						if( currentFreqTable != "Custom")
						{

							winmm_newNoteNumber =  winmm_noteNumber;
							winmm_newPitchBend = winmm_pitchBend; 

							//if pitchend is  around 0x4000 , it is tone or semitone . otherwise is a quarter tone
							if ( winmm_pitchBend >= (0x2000 - 0x400) && winmm_pitchBend < (0x2000 + 0x400) )
								winmm_channel = 0;
							else
								winmm_channel = 1;

						}
						else{ //otherwise, the pitch bend shuld be calculated from the freq table

							winmm_noteNumberIn24 = get24NoteNumber(winmm_noteNumber, winmm_pitchBend);
							if (scaleOn(0) == true) {
								winmm_noteNumberIn24 = quantizeToScale(winmm_noteNumberIn24, 0);
							}

							winmm_newPitchBend = getPitchBend(winmm_noteNumberIn24, 0); //changes pitch bend according to frequency table
							winmm_newNoteNumber = get12NoteNumber(winmm_noteNumberIn24);


						}
					}

					
					//record the note
					if (recordingOn() == true && isResonate == false) {
						writeNoteOn(winmm_newNoteNumber, winmm_velocity, 0);
						writePitchBend(winmm_newPitchBend, 0);
					}		

					fluid_synth_noteon(winmm_synth, winmm_channel, winmm_newNoteNumber, winmm_velocity);
					fluid_synth_pitch_bend(winmm_synth, winmm_channel, winmm_newPitchBend); 


					winmm_me->consoleNoteOnEvent(winmm_newNoteNumber, winmm_velocity, winmm_channel);
					winmm_me->consolePitchBendEvent(winmm_newNoteNumber, winmm_channel, winmm_newPitchBend);

					usbEventNoteOn = false;

				} else if (usbEventNoteOff == true){
					winmm_pitchBend = (winParam1 | winParam2 << 8);


					if (winChannel == 9){ //if it is percussion note, 

						winmm_channel = 9;
					}
					else{

						//if custom freq table is not selected, the received pitchbend will be used
						if( currentFreqTable != "Custom")
						{

							winmm_newNoteNumber =  winmm_noteNumber;
							winmm_newPitchBend = winmm_pitchBend; 

							//if pitchend is  around 0x4000 , it is tone or semitone . otherwise is a quarter tone
							if ( winmm_pitchBend >= (0x2000 - 0x400) && winmm_pitchBend < (0x2000 + 0x400) )
								winmm_channel = 0;
							else
								winmm_channel = 1;

						}
						else{ //otherwise, the pitch bend shuld be calculated from the freq table

							winmm_noteNumberIn24 = get24NoteNumber(winmm_noteNumber, winmm_pitchBend);
							if (scaleOn(0) == true) {
								winmm_noteNumberIn24 = quantizeToScale(winmm_noteNumberIn24, 0);
							}

							winmm_newPitchBend = getPitchBend(winmm_noteNumberIn24, 0); //changes pitch bend according to frequency table
							winmm_newNoteNumber = get12NoteNumber(winmm_noteNumberIn24);


						}
					}





					if (recordingOn() == true && isResonate == false) {
						writeNoteOff(winmm_newNoteNumber, winmm_velocity, 0);
					}

					fluid_synth_noteoff(winmm_synth, winmm_channel, winmm_newNoteNumber);
					winmm_me->consoleNoteOffEvent(winmm_newNoteNumber, winmm_channel);

					usbEventNoteOff = false;

				} else {//if it is neither after "note on" or "note off", it is vibrato   pitch bend

					winmm_vibratoBend = winParam1 | (winParam2 << 8); //unsigned short
					short temp = (short)winmm_vibratoBend; //signed number
					temp = 4*temp;  // 4 is just to make vibrato bigger

					//if pitchend is  around 0x2000 , it is tone or semitone . otherwise is a quarter tone				
					if (winmm_newPitchBend >= (0x2000 - 0x400) && winmm_newPitchBend < (0x2000 + 0x400)){ //since winmm_newPitchBend wont get overwritten without a new strum, we can used it as the last note pitchbend and add the vibrato pitchbend to it

						fluid_synth_pitch_bend(winmm_synth, 0, winmm_newPitchBend+temp);
						winmm_me->consolePitchBendEvent(winmm_newNoteNumber, 0,  winmm_newPitchBend+temp);
					}
					else 
					{
						fluid_synth_pitch_bend(winmm_synth, 1, winmm_newPitchBend+temp);
						winmm_me->consolePitchBendEvent(winmm_newNoteNumber, 1, winmm_newPitchBend+temp);
					}
				}



			} else if(winMessage == 0xB) {
				if (winParam1 == 0x40) { //sustained effect control change
					winmm_me->consoleWriteStatus("Control Message (Synth Pedal)");
					for (int x = 0; x < 4; x++){
						fluid_synth_cc(winmm_synth, x, winParam1, winParam2);
					}
				} else if (winParam1 == 0x78){
					winmm_me->consoleWriteStatus("Staccato");

					for (int x = 0; x < 16; x++){
						fluid_synth_cc(winmm_synth, x, winParam1, 0);
					}
				} /*else if (winParam1 == 0x07) {//since volume is sent through processCommand, this control message is not needed any more

					tmpNum.setNum(winParam2);
					winmm_me->consoleWriteStatus("Volume Changed to " + tmpNum);

					for (int x = 0; x < 4; x++){
						fluid_synth_cc(winmm_synth, x, winParam1, winParam2);
					}

					winmm_me->volumeSlider->setValue(winParam2 / 12);
				}*/
			}
			//0xE is defined for pitch bend events, so program never gets here???????????something wrong
			/*else if (winMessage == 0xE) {
			if (winStatus == 0xE0){
			q.b[0] = winParam1;
			q.b[1] = winParam2;
			} else if (winStatus == 0xE1) {
			q.b[2] = winParam1;
			q.b[3] = winParam2;
			float s1val = q.f;
			tmpNum.setNum(s1val);
			winmm_me->consoleWriteStatus("String 1 Max ADC: " + tmpNum);

			if (s1val >= 570 && s1val <= 590){
			winmm_me->fret1Box->setChecked(true);
			}
			} else if (winStatus == 0xE2){
			q.b[0] = winParam1;
			q.b[1] = winParam2;
			} else if (winStatus == 0xE3) {
			q.b[2] = winParam1;
			q.b[3] = winParam2;
			float s2val = q.f;
			tmpNum.setNum(s2val);
			winmm_me->consoleWriteStatus("String 2 Max ADC: " + tmpNum);

			if (s2val >= 570 && s2val <= 590){
			winmm_me->fret2Box->setChecked(true);
			}
			} else if (winStatus == 0xE4){
			q.b[0] = winParam1;
			q.b[1] = winParam2;
			} else if (winStatus == 0xE5) {
			q.b[2] = winParam1;
			q.b[3] = winParam2;
			float s3val = q.f;
			tmpNum.setNum(s3val);
			winmm_me->consoleWriteStatus("String 3 Max ADC: " + tmpNum);

			if (s3val >= 570 && s3val <= 590){
			winmm_me->fret3Box->setChecked(true);
			}
			} else if (winStatus == 0xE6){
			q.b[0] = winParam1;
			q.b[1] = winParam2;
			} else if (winStatus == 0xE7) {
			q.b[2] = winParam1;
			q.b[3] = winParam2;
			float s4val = q.f;
			tmpNum.setNum(s4val);
			winmm_me->consoleWriteStatus("String 4 Max ADC: " + tmpNum);

			if (s4val >= 570 && s4val <= 590){
			winmm_me->fret4Box->setChecked(true);
			}
			} else if (winStatus == 0xE8){
			q.b[0] = winParam1;
			q.b[1] = winParam2;
			} else if (winStatus == 0xE9) {
			q.b[2] = winParam1;
			q.b[3] = winParam2;
			float st1val = q.f;
			tmpNum.setNum(st1val);
			winmm_me->consoleWriteStatus("Strum 1 Rest ADC: " + tmpNum);

			if (st1val >= 470 && st1val <= 520){
			winmm_me->strum1Box->setChecked(true);
			}
			} else if (winStatus == 0xEA){
			q.b[0] = winParam1;
			q.b[1] = winParam2;
			} else if (winStatus == 0xEB) {
			q.b[2] = winParam1;
			q.b[3] = winParam2;
			float st2val = q.f;
			tmpNum.setNum(st2val);
			winmm_me->consoleWriteStatus("Strum 2 Rest ADC: " + tmpNum);
			if (st2val >= 470 && st2val <= 520){
			winmm_me->strum2Box->setChecked(true);
			}
			} else if (winStatus == 0xEC){
			q.b[0] = winParam1;
			q.b[1] = winParam2;
			} else if (winStatus == 0xED) {
			q.b[2] = winParam1;
			q.b[3] = winParam2;
			float st3val = q.f;
			tmpNum.setNum(st3val);
			winmm_me->consoleWriteStatus("Strum 3 Rest ADC: " + tmpNum);
			if (st3val >= 470 && st3val <= 520){
			winmm_me->strum3Box->setChecked(true);
			}
			} else if (winStatus == 0xEE){
			q.b[0] = winParam1;
			q.b[1] = winParam2;
			} else if (winStatus == 0xEF) {
			q.b[2] = winParam1;
			q.b[3] = winParam2;
			float st4val = q.f;
			tmpNum.setNum(st4val);
			winmm_me->consoleWriteStatus("Strum 4 Rest ADC: " + tmpNum);
			if (st4val >= 470 && st4val <= 520){
			winmm_me->strum4Box->setChecked(true);
			}
			}
			}*/ 
			else if (winMessage == 0xF) {
				if (winStatus == 0xF1) {
					tmpNum.setNum(winParam1);

					if (winParam2 == 0){
						winmm_me->consoleWriteStatus("Start Thresh: " + tmpNum);
						winmm_me->startThreshSpinBox->setValue(winParam1);
					} else if (winParam2 == 1){
						winmm_me->consoleWriteStatus("Return Thresh: " + tmpNum);
						winmm_me->returnThreshSpinBox->setValue(winParam1);
					} else if (winParam2 == 2){
						winmm_me->consoleWriteStatus("Time Between Strums: " + tmpNum);
						winmm_me->strumTimingSpinBox->setValue(winParam1);
					} else if (winParam2 == 3){
						winmm_me->consoleWriteStatus("Fret Noise Margin: " + tmpNum);
						winmm_me->fretNoiseMarginSpinBox->setValue(winParam1);
					} else if (winParam2 == 4){
						winmm_me->consoleWriteStatus("Auto-Cal Interval: " + tmpNum);
						winmm_me->autoCalibSpinBox->setValue(winParam1);
					} else if (winParam2 == 5){
						winmm_me->consoleWriteStatus("Tapping Volume: " + tmpNum);
						winmm_me->tappingVolumeSpinBox->setValue(winParam1);
					} else if (winParam2 == 6){
						winmm_me->consoleWriteStatus("Tapping Debounce #: " + tmpNum);
						winmm_me->tappingDebounceNumSpinBox->setValue(winParam1);
					} else if (winParam2 == 7){
						winmm_me->consoleWriteStatus("Vibrato Sample Interval: " + tmpNum);
						winmm_me->vibSampleSpinBox->setValue(winParam1);
					} else {
						winmm_me->consoleWriteStatus("WTF");
					}
				} else if (winStatus == 0xF2) {
					winmm_me->consoleWriteStatus("No Settings in Flash");
				} else if (winStatus == 0xF3) { //to show on the console
					unsigned int accelVal = (winParam1 | winParam2 << 8);
					accelVal = accelVal / 2;
					tmpNum.setNum(accelVal);
					winmm_me->consoleWriteStatus("Accel ADC: " + tmpNum);

					winmm_me->vibBox->setChecked(true);
				}
				//vibrato is not done this way anymore. 
				/* else if (winStatus == 0xF4) { //for vibrato
				unsigned int winmm_accel_z = winParam1 | (winParam2 << 8);
				winmm_accel_z = winmm_accel_z / 2;

				winmm_vibValue = getVibratoValue();
				winmm_InputVoltage=((double)winmm_accel_z*3.3)/1024;
				winmm_Delta_f = DetectVibrato(winmm_InputVoltage);
				if (abs(winmm_Delta_f)>0){
				winmm_me->vibratoLbl->setText("Vibrato ON");
				fluid_synth_pitch_bend(winmm_synth, winmm_channel, winmm_newPitchBend+(winmm_Delta_f*(50*winmm_vibValue)));
				} else {
				winmm_me->vibratoLbl->setText("Vibrato OFF");
				}

				}*/

				else if (winStatus == 0xF5) {
					tmpNum.setNum(winParam1);
					winmm_me->consoleWriteStatus("Command Number: " + tmpNum);
					winmm_me->consoleWriteStatus("---Value State---");
				} else if (winStatus == 0xF6) {
					tmpNum.setNum(winParam1);
					winmm_me->consoleWriteStatus("Command Number: " + tmpNum);
					tmpNum.setNum(winParam2);
					winmm_me->consoleWriteStatus("Command Value: " + tmpNum);
					//based on command number and value from eTar, it will change the app settings,
					winmm_me->processCommandFromEtar(winParam1,winParam2, 0); //0 means current eTar connected to usb. 
				} else if (winStatus == 0xF7) {
					q.b[0] = winParam1;
					q.b[1] = winParam2;
				} else if (winStatus == 0xF8) {
					q.b[2] = winParam1;
					q.b[3] = winParam2;
					tmpNum.setNum(q.f);
					winmm_me->consoleWriteStatus("Received: " + tmpNum);
				} else if (winStatus == 0xF9) {
					unsigned int battVal = (winParam1 | winParam2 << 8); //see Ali's journal Oct 16, 2014

					double battValuePercentage = (double)((battVal-795)*100/(880-795)) ;

					if ( battValuePercentage > 100)
						battValuePercentage = 100;
					if ( battValuePercentage < 0)
						battValuePercentage = 0;

					tmpNum.setNum(battValuePercentage);
					winmm_me->consoleWriteStatus("Battery: " + tmpNum + "%");
					tmpNum.setNum(battVal);
					winmm_me->consoleWriteStatus("Battery: " + tmpNum + "V");
					winmm_me->battProgressBar->setValue((int)battValuePercentage);

					if (battValuePercentage >= 50){ //more than 50% charge
						winmm_me->vccBox->setChecked(true);
					}
				} else if (winStatus == 0xFA) {
					if (winParam1 == 0){
						winmm_me->consoleWriteStatus("---UI State---");
					} else if (winParam1 == 1){
						winmm_me->consoleWriteStatus("---Play State---");
					}
				} else if (winStatus == 0xFB){
					winmm_me->usbComBox->setChecked(true);
				} else if (winStatus == 0xFC) {
					cout << "String " << winParam1 << " DOWN." << endl;
				} else if (winStatus == 0xFD) {
					cout << "Fret Calibration Mode." << endl;
				} else if (winStatus == 0xFE) {
					q.b[0] = winParam1;
					q.b[1] = winParam2;
				} else if (winStatus == 0xFF) {
					q.b[2] = winParam1;
					q.b[3] = winParam2;
					tmpNum.setNum(q.f);
					winmm_me->consoleWriteStatus("Step Size: " + tmpNum);
				} 


				break;

			}
		}

		//	/* Received all or part of some System Exclusive message */
		//case MIM_LONGDATA:
		//	{
		//		/* If this application is ready to close down, then don't midiInAddBuffer() again */
		//		if (!(SysXFlag & 0x80))
		//		{
		//			/*	Assign address of MIDIHDR to a LPMIDIHDR variable. Makes it easier to access the
		//			field that contains the pointer to our block of MIDI events */
		//			lpMIDIHeader = (LPMIDIHDR)dwParam1;

		//			/* Get address of the MIDI event that caused this call */
		//			ptr = (unsigned char *)(lpMIDIHeader->lpData);

		//			/* Is this the first block of System Exclusive bytes? */
		//			if (!SysXFlag)
		//			{
		//				/* Print out a noticeable heading as well as the timestamp of the first block.
		//				(But note that other, subsequent blocks will have their own time stamps). */
		//				printf("*************** System Exclusive **************\r\n0x%08X ", dwParam2);

		//				/* Indicate we've begun handling a particular System Exclusive message */
		//				SysXFlag |= 0x01;
		//			}

		//			/* Is this the last block (ie, the end of System Exclusive byte is here in the buffer)? */
		//			if (*(ptr + (lpMIDIHeader->dwBytesRecorded - 1)) == 0xF7)
		//			{
		//				/* Indicate we're done handling this particular System Exclusive message */
		//				SysXFlag &= (~0x01);
		//			}

		//			/* Display the bytes -- 16 per line */
		//			bytes = 16;

		//			while((lpMIDIHeader->dwBytesRecorded--))
		//			{
		//				if (!(--bytes))
		//				{
		//					sprintf(&buffer[0], "0x%02X\r\n", *(ptr)++);
		//					bytes = 16;
		//				}
		//				else
		//					sprintf(&buffer[0], "0x%02X ", *(ptr)++);

		//				//_cputs(&buffer[0]);
		//			}

		//			/* Was this the last block of System Exclusive bytes? */
		//			if (!SysXFlag)
		//			{
		//				/* Print out a noticeable ending */
		//				//_cputs("\r\n******************************************\r\n");
		//			}

		//			/* Queue the MIDIHDR for more input */
		//			midiInAddBuffer(handle, lpMIDIHeader, sizeof(MIDIHDR));
		//		}

		//		break;
		//	}

		/* Process these messages if you desire */
		/*
		case MIM_OPEN:
		case MIM_CLOSE:
		case MIM_ERROR:
		case MIM_LONGERROR:
		case MIM_MOREDATA:

		break;
		*/
	}
}

/***************************************************************\
* Name: updateMidiDevList()									    *
* Parameters: N/A											    *
* Description: When this function is called it will scan the	*
* system for connected USB Audio devices and put them into		*
* a drop down menu for the user to select.						*
\***************************************************************/
void updateMidiDevList(){
	unsigned long    iNumDevs, i;
	MIDIINCAPS     mic;
	MIDIOUTCAPS   moc;
	QString devName, devID, devListName;

	winmm_me = getWindowPointer();

	//clear the combo box
	winmm_me->midiInList->clear();
	winmm_me->midiOutList->clear();

	/*******************************************************\
	* Input Device Enumeration							   *
	\*******************************************************/

	// Get the number of MIDI In devices in this computer
	iNumDevs = midiInGetNumDevs();

	// Go through all of those devices, displaying their names
	for (int i = 0; i < iNumDevs; i++)
	{
		// Get info about the next device
		if (!midiInGetDevCaps(i, &mic, sizeof(MIDIINCAPS)))
		{
			devName = QString::fromUtf16((ushort*)mic.szPname);
			devID = QString::number(i);

			devListName = devID;
			devListName.append(" - ");
			devListName.append(devName);

			winmm_me->midiInList->addItem(devListName);
		}
	}

	/*******************************************************\
	* Output Device Enumeration							   *
	\*******************************************************/

	// Get the number of MIDI In devices in this computer
	iNumDevs = midiOutGetNumDevs();

	// Go through all of those devices, displaying their names
	for (int i = 0; i < iNumDevs; i++)
	{
		// Get info about the next device
		if (!midiOutGetDevCaps(i, &moc, sizeof(MIDIOUTCAPS)))
		{
			devName = QString::fromUtf16((ushort*)moc.szPname);
			devID = QString::number(i);

			devListName = devID;
			devListName.append(" - ");
			devListName.append(devName);

			winmm_me->midiOutList->addItem(devListName);
		}
	}
}

/***************************************************************\
* Name: midiRefreshList()									    *
* Parameters: N/A											    *
* Description: This function allows updateMidiDevList() to be	*
* called from the GUI.											*
\***************************************************************/
void MainWindowImpl::midiRefreshList(){
	updateMidiDevList();
}

/***************************************************************\
* Name: midiInDevSelect(int)								    *
* Parameters: int device_ID - the ID of the device to connect   *
* Description: When the user selects an Audio input device from *
* the drop down menu, this function is called and is passed the	*
* index value from the drop down menu, which is the same as		*
* the device_ID in the system. It will attempt to connect using	*
* WinMM to the given device, and if successful, will set a flag *
* indicating connection status.									*
\***************************************************************/
///update:  now this fuction opens both input/output midi devices when device is selected in input list
///this simplifies usb connection with just one click on the midi device name
//the first part opens in device and the second part opens the out device
void MainWindowImpl::midiInDevSelect(int device_ID){
	if (midiInConnected() == true) {
		midiInConnect = false;

		SysXFlag |= 0x80;
		midiInReset(handle);
		midiInClose(handle);
		midiInUnprepareHeader(handle, &midiHdr, sizeof(MIDIHDR));

		MainWindowImpl::connectInLbl->setText("MIDI Input Disconnected");
		cout << "MIDI Input Device " << midiInDeviceID << " disconnected.\n";
	}


	if (midiInConnected() == false) {
		if (!(err = midiInOpen(&handle, device_ID, (DWORD)midiCallback, 0, CALLBACK_FUNCTION)))
		{
			cout << "MIDI Input Device " << device_ID << " Open..\n";
			/* Store pointer to our input buffer for System Exclusive messages in MIDIHDR */
			midiHdr.lpData = (LPSTR)&SysXBuffer[0];

			/* Store its size in the MIDIHDR */
			midiHdr.dwBufferLength = sizeof(SysXBuffer);

			/* Flags must be set to 0 */
			midiHdr.dwFlags = 0;

			/* Prepare the buffer and MIDIHDR */
			err = midiInPrepareHeader(handle, &midiHdr, sizeof(MIDIHDR));
			if (!err)
			{
				cout << "MIDI Input Header prepared..\n";
				/* Queue MIDI input buffer */
				err = midiInAddBuffer(handle, &midiHdr, sizeof(MIDIHDR));
				if (!err)
				{
					cout << "MIDI Input Buffer added..\n";
					/* Start recording Midi */
					err = midiInStart(handle);
					if (!err)
					{
						MainWindowImpl::connectInLbl->setText("MIDI Input Connected");
						midiInDeviceID = device_ID;
						midiInConnect = true;
						cout << "MIDI Input Device " << midiInDeviceID << " connected.\n";
						MainWindowImpl::btDevList->setEnabled(false);
						MainWindowImpl::btRefresh->setEnabled(false);
						MainWindowImpl::btDisconnect->setEnabled(false);
						MainWindowImpl::soloSwitchBtn->setEnabled(false);

						if (midiInConnect == true && midiOutConnect == true) {
							MainWindowImpl::profileLoad->setEnabled(true);
							MainWindowImpl::curConnectLbl->setText("Connected");
							//synchronizeWithEtar(0);
							//sendWinmmData(0xFF, 0xFF);
							cout << "DEVICE CONNECTED.\n";
							sendWinmmData(0xAE, 0x01); // set usbEnabled to 1 on the pic

						}
					} else {
						cout << "MIDI In Start failed.\n";
					}
				} else {
					cout << "MIDI In Add Buffer failed.\n";
				}
			} else {
				cout << "MIDI In Prepare Header failed.\n";
			}
		} else {
			cout << "MIDI In Open failed\n";
		}
	}

	/*
	///////////////open the output device too

	if (midiOutConnected() == true) {

	midiOutConnect = false;

	midiOutReset(outHandle);
	midiOutClose(outHandle);
	midiOutUnprepareHeader(outHandle, &midiOutHdr, sizeof(MIDIHDR));

	MainWindowImpl::connectOutLbl->setText("MIDI Output Disconnected");
	cout << "MIDI Output Device " << midiOutDeviceID << " disconnected.\n";
	}

	if (midiOutConnected() == false) {
	if (!(err = midiOutOpen(&outHandle, device_ID, NULL, 0, CALLBACK_NULL)))
	{
	// Store pointer to our input buffer for System Exclusive messages in MIDIHDR
	midiOutHdr.lpData = (LPSTR)&outputBuffer[0];

	// Store its size in the MIDIHDR
	midiOutHdr.dwBufferLength = sizeof(outputBuffer);

	// Flags must be set to 0
	midiOutHdr.dwFlags = 0;

	// Prepare the buffer and MIDIHDR
	err = midiOutPrepareHeader(outHandle, &midiOutHdr, sizeof(MIDIHDR));
	if (!err)
	{
	cout << "MIDI Output Header prepared..\n";
	MainWindowImpl::connectOutLbl->setText("MIDI Output Connected");
	midiOutConnect = true;
	midiOutDeviceID = device_ID;
	cout << "MIDI Output Device " << midiOutDeviceID << " connected.\n";
	MainWindowImpl::btRefresh->setEnabled(false);
	MainWindowImpl::btDisconnect->setEnabled(false);
	MainWindowImpl::btDevList->setEnabled(false);
	//MainWindowImpl::soloSwitchBtn->setEnabled(true);
	MainWindowImpl::concertBtn->setEnabled(false);
	if (midiInConnect == true && midiOutConnect == true) {
	MainWindowImpl::profileLoad->setEnabled(true);
	MainWindowImpl::curConnectLbl->setText("Connected");
	//synchronizeWithEtar(0);
	//sendWinmmData(0xFF, 0xFF);
	cout << "DEVICE CONNECTED.\n";
	}

	} else {
	cout << "MIDI Prepare Header failed.\n";
	}
	} else {
	cout << "MIDI Out Open failed.\n";
	cout << "error: " << err << "\n";
	}
	}

	//also send a message to eTar to know that usb is connected. this will be used to turn eTar speakers on
	//send messeage to make usbEnabled true . turn the speaker off because usb dconnected
	//if (midiInConnect == true && midiOutConnect == true) 
	//sendMessageToEtar(0xAE, 0 , 0x01 , 0); // usbCommand, btCommand  (bt is disconnected when sending this message) , dataByte, btDevNum
	sendWinmmData(0xAE, 1);
	*/

}

/***************************************************************\
* Name: midiOutDevSelect(int)								    *
* Parameters: int device_ID - the ID of the device to connect   *
* Description: When the user selects an Audio output device     *
* from the drop down menu, this function is called and is passed*
* the index value from the drop down menu, which is the same as	*
* the device_ID in the system. It will attempt to connect using	*
* WinMM to the given device, and if successful, will set a flag *
* indicating connection status.									*
\***************************************************************/
//update: this not used anymore
void MainWindowImpl::midiOutDevSelect(int device_ID){
	if (midiOutConnected() == true) {

		midiOutConnect = false;

		midiOutReset(outHandle);
		midiOutClose(outHandle);
		midiOutUnprepareHeader(outHandle, &midiOutHdr, sizeof(MIDIHDR));

		MainWindowImpl::connectOutLbl->setText("MIDI Output Disconnected");
		cout << "MIDI Output Device " << midiOutDeviceID << " disconnected.\n";
	}

	if (midiOutConnected() == false) {
		if (!(err = midiOutOpen(&outHandle, device_ID, NULL, 0, CALLBACK_NULL)))
		{
			// Store pointer to our input buffer for System Exclusive messages in MIDIHDR
			midiOutHdr.lpData = (LPSTR)&outputBuffer[0];

			// Store its size in the MIDIHDR
			midiOutHdr.dwBufferLength = sizeof(outputBuffer);

			// Flags must be set to 0
			midiOutHdr.dwFlags = 0;

			// Prepare the buffer and MIDIHDR
			err = midiOutPrepareHeader(outHandle, &midiOutHdr, sizeof(MIDIHDR));
			if (!err)
			{
				cout << "MIDI Output Header prepared..\n";
				MainWindowImpl::connectOutLbl->setText("MIDI Output Connected");
				midiOutConnect = true;
				midiOutDeviceID = device_ID;
				cout << "MIDI Output Device " << midiOutDeviceID << " connected.\n";
				MainWindowImpl::btRefresh->setEnabled(false);
				MainWindowImpl::btDisconnect->setEnabled(false);
				MainWindowImpl::btDevList->setEnabled(false);
				MainWindowImpl::soloSwitchBtn->setEnabled(false);
				if (midiInConnect == true && midiOutConnect == true) {
					MainWindowImpl::profileLoad->setEnabled(true);
					MainWindowImpl::curConnectLbl->setText("Connected");
					//synchronizeWithEtar(0);
					//sendWinmmData(0xFF, 0xFF);
					cout << "DEVICE CONNECTED.\n";
					sendWinmmData(0xAE, 0x01); // set usbEnabled to 1 on the pic
				}

			} else {
				cout << "MIDI Prepare Header failed.\n";
			}
		} else {
			cout << "MIDI Out Open failed.\n";
			cout << "error: " << err << "\n";
		}
	}

}

/***************************************************************\
* Name: midiDisconnect()									    *
* Parameters: N/A											    *
* Description: When this function is called it will check the	*
* status of the WinMM connection, and if there is a connected	*
* device it will shut down the connection and set the necessary *
* flags. It checks both the input device and the output device. *
\***************************************************************/
void MainWindowImpl::midiDisconnect() {


	//also send a message to eTar to know that usb is disconnected. this will be used to turn eTar speakers on
	//send messeage to make usbEnabled flase. turn the speaker on because usb disconnected
	//sendMessageToEtar(0xAE, 0 , 0x00 , 0); // usbCommand, unsigned char btCommand, unsigned char dataByte, int btDevNum
	sendWinmmData(0xAE, 0x00 ); //this should be done here before usb is disconnected



	if (midiInConnected() == true) {
		midiInConnect = false;

		SysXFlag |= 0x80;
		midiInReset(handle);
		midiInClose(handle);
		midiInUnprepareHeader(handle, &midiHdr, sizeof(MIDIHDR));

		MainWindowImpl::connectInLbl->setText("MIDI Input Disconnected");
		cout << "MIDI Input Device " << midiInDeviceID << " disconnected.\n";
		MainWindowImpl::btRefresh->setEnabled(true);
		MainWindowImpl::btDisconnect->setEnabled(true);
		MainWindowImpl::btDevList->setEnabled(true);

	}

	if (midiOutConnected() == true) {

		midiOutConnect = false;

		midiOutReset(outHandle);
		midiOutClose(outHandle);
		midiOutUnprepareHeader(outHandle, &midiOutHdr, sizeof(MIDIHDR));

		MainWindowImpl::connectOutLbl->setText("MIDI Output Disconnected");
		cout << "MIDI Output Device " << midiOutDeviceID << " disconnected.\n";
		MainWindowImpl::btRefresh->setEnabled(true);
		MainWindowImpl::btDisconnect->setEnabled(true);
		MainWindowImpl::btDevList->setEnabled(true);
		MainWindowImpl::concertBtn->setEnabled(true);
	}

	if (midiInConnect == false && midiOutConnect == false) {
		MainWindowImpl::profileLoad->setEnabled(false);
		MainWindowImpl::curConnectLbl->setText("Disconnected");
		MainWindowImpl::battProgressBar->setValue(0);//when disconnected, reset the battery progress bar to zero
	}



}



/***************************************************************\
* Name: sendWinmmData(unsigned char, unsigned char)				*
* Parameters: unsigned char tempVal1 - the first byte to send	*
* unsigned char tempVal2 - the second byte to send				*
* Description: This function is used to send data over the		*
* WinMM connection. It is passed two bytes which are to be		*
* transferred to the eTar. It has to be a MIDI message to use	*
* WinMM so it attaches a normally unused byte to the beginning	*
* as the status and an extra byte on the end to cause WinMM to	*
* recognize it as a MIDI message.								*
\***************************************************************/
void sendWinmmData(unsigned char tempVal1, unsigned char tempVal2){
	if (midiOutConnected() == true) {
		union {
			DWORD dwData;
			BYTE bData[4];
		} u;

		u.bData[0] = 0xe0;
		u.bData[1] = tempVal1;   //code--dataBuffer[2] at pic
		u.bData[2] = tempVal2;   //value---dataBuffer[3] at pic
		u.bData[3] = 0x00;

		err = midiOutShortMsg(outHandle, u.dwData);

		if (err == MMSYSERR_NOERROR) {
			//cout << "Transfer ok\n";
		} else if (err == MIDIERR_BADOPENMODE) {
			cout << "The application sent a message without a status byte to a stream handle.\n";
		} else if (err == MIDIERR_NOTREADY) {
			cout << "The hardware is busy with other data.\n";
		} else if (err == MMSYSERR_INVALHANDLE) {
			cout << "The specified device handle is invalid.";
		} else {
			cout << "Transfer failed #: " << err << "\n";
		}
	}
}

/***************************************************************\
* Name: closeWinmm()										    *
* Parameters: N/A											    *
* Description: When this function is called it will attempt to	*
* disconnect the USB connection using WinMM. It closes both the *
* input device and output device.								*
\***************************************************************/
void closeWinmm(){
	midiInReset(handle);
	midiInClose(handle);
	midiInUnprepareHeader(handle, &midiHdr, sizeof(MIDIHDR));

	midiOutReset(outHandle);
	midiOutClose(outHandle);
	midiOutUnprepareHeader(outHandle, &midiOutHdr, sizeof(MIDIHDR));
}

/***************************************************************\
* Name: midiInConnected()									    *
* Parameters: N/A											    *
* Description: This function will check the state of the		*
* midi input device connection and return its value.			*
\***************************************************************/
bool midiInConnected(){
	if (midiInConnect == true){
		return true;
	} else {
		return false;
	}
}

/***************************************************************\
* Name: midiOutConnected()									    *
* Parameters: N/A											    *
* Description: This function will check the state of the		*
* midi output device connection and return its value.			*
\***************************************************************/
bool midiOutConnected(){
	if (midiOutConnect == true){
		return true;
	} else {
		return false;
	}
}
#endif
