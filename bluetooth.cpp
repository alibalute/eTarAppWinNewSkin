#include "StdAfx.h"
#include "bluetooth.h"
#include "recording.h"
#include "conversion.h"
#include "freqtable.h"
#include "scale.h"
#include "vibrato.h"
#include "settings.h"
#include "sustain.h"
#include "percussion.h"


#ifdef bt_mac
#include "mac_bluetooth.h"
#endif

#include <fstream>

/*************************************************\
*  Global Variables                 	         *
\*************************************************/
bool lastEventNoteOn = false;
bool lastEventNoteOff = false;

//sustain vars
const int on = 0;
const int off = 1;

QString tmpNum;

typedef union _bRatio {
	float f;
	unsigned char b[4];
} btRatio;

btRatio q;

#ifndef mini6410
//processing variables
double btDelta_f, btInputVoltage;
int btVibValue;
QVector<unsigned int> btNewNoteNumber(1);
QVector<unsigned int> btChannel(1);
QVector<unsigned int> btNoteNumber(1);
QVector<unsigned int> btVelocity(1);
QVector<unsigned int> btNewPitchBend(1, 8192);
QVector<unsigned int> btNoteNumberIn24(1);
QVector<unsigned int> btLastStrummedNote(1);
QVector<unsigned int> btPitchBend(1);

//pointers
QVector<fluid_synth_t*> bt_synth(1);
QVector<fluid_audio_driver_t*> btDriver(1);
MainWindowImpl *bt_me;

//flags
QVector<bool> btConnect(1, false);
QVector<bool> bRemoteDeviceFound(1, false);
QVector<bool> isResonate(1, false);
#endif

#ifdef bt_en
#ifdef bt_win
/*****************************************************************************************\
* Windows Bluetooth                                                                     *
\*****************************************************************************************/
/*************************************************\
*  Windows Bluetooth Variables		             *
\*************************************************/
//connection variables
QVector<SOCKET> btSocket(1);
ULONGLONG remoteAddress;
WSADATA		WSAData = {0};
SOCKADDR_BTH	SockAddrBthServer = {0};
char recvbuf[1];
int recvbuflen = 1;
int iResult, btRet;
int tmpBtCnt = 0;
int tmpBtCnt2 = 0;

typedef ULONGLONG bt_addr, *pbt_addr, BT_ADDR, *PBT_ADDR;

DEFINE_GUID(g_guidServiceClass, 0xb62c4e8d, 0x62cc, 0x404b, 0xbb, 0xbf, 0xbf, 0x3e, 0x3b, 0xbb, 0x13, 0x74);

//thread variables
QVector<START_STOP> ss2(1);
QVector<pthread_t> bt_thread(1);

//flags
bool winsockActivated = false;

int newSocket = 0;  //position in socket array to make new socket

//unions
union {
	// Storage for returned struct
	CHAR buf[5000];
	// properly align buffer to BT_ADDR requirements
	SOCKADDR_BTH _Unused_;
} butuh;

/*************************************************\
*  Windows Bluetooth Functions		             *
\*************************************************/
/***************************************************************\
* Name: start_winsock()										    *
* Parameters: N/A											    *
* Description: This function will attempt to begin the Winsock	*
* service and will set a flag accordingly.						*
\***************************************************************/
void start_winsock(){
	bt_me = getWindowPointer();
	ULONG 		ulRetCode = 0;
	//start Winsock 2
	ulRetCode = WSAStartup(MAKEWORD(2, 2), &WSAData);
	if ( ulRetCode != 0) {
		bt_me->consoleWriteError("Unable to initialize Winsock version 2.2");
		winsockActivated = false;
	} else if (ulRetCode == 0) {  // "zero" per SDK
		bt_me->consoleWriteStatus("Winsock v2.2 Initialized");
		winsockActivated = true;
	}
}

/***************************************************************\
* Name: *bt_check_thread(void *)							    *
* Parameters: void * ptr - Pointer to Start/Stop structure	    *
* Description: This runs in the background and					*
* constantly scans for recevied data over the Bluetooth			*
* connection using recv(). If a byte is received and recognized *
* as a MIDI message, it will pass the data to the processing	*
* function.														*
\***************************************************************/
void *bt_check_thread(void * ptr)
{
	//stores the status byte temporarily
	unsigned int bt_temp, bt_status, bt_param1, bt_param2, devID;
	START_STOP tmpSS;

	devID = ((START_STOP*)ptr)->socketNum;

	tmpSS = getSSElement(devID);

	bt_me = getWindowPointer();
	QString tmpNum;

	while(tmpSS.end == false){
		if (btConnected(tmpSS.socketNum) == true) {
			//receive 1 byte
			iResult = recv(tmpSS.mySocket, recvbuf, recvbuflen, 0);
			if (iResult == 1) {
				bt_status = (unsigned int)(recvbuf[0] & 0x000000FF);
				bt_temp = (bt_status>>4) & 0x0F;

				//if the status byte is a recognized message, obtain
				//the next 2 bytes and process the data
				if (bt_temp == 0x9 || 0xE || 0xF || 0x8 || 0xB || 0xD || 0x1 || 0x2 || 0x3) {
					recv(tmpSS.mySocket, recvbuf, recvbuflen, 0);
					//bt_param1 = (unsigned int)recvbuf[0];
					bt_param1 = recvbuf[0]  &  0x000000FF;
					recv(tmpSS.mySocket, recvbuf, recvbuflen, 0);
					bt_param2 = recvbuf[0]  &  0x000000FF;
					process_bt_data(bt_status, bt_param1, bt_param2, devID);
				}
			} else if ( iResult == 0 ) {
				//if recv returns 0 bytes the connection has been closed - from SDK
				//bt_me->consoleWriteStatus("Connection closed");
			} else {
				//tmpNum.setNum(WSAGetLastError());
				//bt_me->consoleWriteError("recv failed: " + tmpNum);
			}
		}
		tmpSS = getSSElement(devID);
	}
	return NULL;
}

/***************************************************************\
* Name:															*
* process_bt_data(unsigned int, unsigned int, unsigned int)		*
* Parameters: unsigned int btStatus - contains MIDI Status Byte *
* unsigned int btParam1 - the first parameter of MIDI Message	*
* unsigned int btParam2 - the second parameter of MIDI Message  * 
* Description: When the scanning thread receives data, it is	*
* passed to this function. This function will process the MIDI	*
* data and take the appropriate action.							*
\***************************************************************/
void process_bt_data(unsigned int btStatus, unsigned int btParam1, unsigned int btParam2, int sPos){
	unsigned int btVibrato;
	unsigned int bt_message = (btStatus>>4) & 0x0F;
	unsigned int bt_channel = btStatus & 0x0F;
	unsigned int bt_pitchBend;
	static unsigned int latestPitchbend = 0x4000;

	bt_me = getWindowPointer();
	//bt_me = getWindowPointer();
	QString tmpNum, tmpNum2;

	if (sPos == 0){
		bt_synth[sPos] = getActiveSynth();
	} else {
		bt_synth[sPos] = getConcertSynth(sPos);
	}

	if (bt_message == 0x9) { //0x9 = Note On
		btChannel[sPos] = bt_channel;
		btNoteNumber[sPos] = btParam1;
		btVelocity[sPos] = btParam2;




		if (bt_channel == 2){
			isResonate[sPos] = TRUE;
		} else {
			isResonate[sPos] = FALSE;
		}
		lastEventNoteOn = true;
	} else if (bt_message == 0x8) { //0x8 = Note Off
		btNoteNumber[sPos] = btParam1;
		btVelocity[sPos] = btParam2;
		if (bt_channel == 2){
			isResonate[sPos] = TRUE;
		} else {
			isResonate[sPos] = FALSE;
		}

		lastEventNoteOff = true;
	} else if(bt_message == 0xE) { //0xE = Pitch Bend

		QString currentFreqTable = bt_me->freqTableSelect->currentText();
		bt_pitchBend = (btParam1 | btParam2 << 8); 
		if (lastEventNoteOn == true){
			//Bluetooth uses NRPN Values for PitchBend to be compatible with synth chip.

			if (btChannel[sPos] == 9){ //if it is percussion note, 

				btNewPitchBend[sPos] = 0x2000; //no pitch pend
				btNewNoteNumber[sPos] =  btNoteNumber[sPos];//do not change note number
			}
			else{ //not a percussion note



				//if custom freq table is not selected, the received pitchbend will be used
				if( currentFreqTable != "Custom")
				{

					
					btNewNoteNumber[sPos] =  btNoteNumber[sPos];
					btNewPitchBend[sPos] = bt_pitchBend / 2; //pitch bend sent by uart is twice what it should be because of the onboard synth setting

					//if pitchend is  around 0x4000 , it is tone or semitone . otherwise is a quarter tone
					if ( bt_pitchBend >= (0x4000 - 0x800) && bt_pitchBend < (0x4000 + 0x800) )
						btChannel[sPos] = 0;
					else
						btChannel[sPos] = 1;


				}
				else{ //for cusom freq table, the pitch bend shuld be calculated from the freq table

					
					//for custom freq table, eTar is set on EDO-24 so sends either x4000 or x5000 for pitchbend 
					if (bt_pitchBend == 0x4000) {
						btPitchBend[sPos] = 0x2000;
						btChannel[sPos] = 0;
					} else if (btParam2 == 0x5000) {
						btPitchBend[sPos] = 0x2800;
						btChannel[sPos] = 1;
					}

					btNoteNumberIn24[sPos] = get24NoteNumber(btNoteNumber[sPos], btPitchBend[sPos]);
					if (scaleOn(sPos) == true) {
						btNoteNumberIn24[sPos] = quantizeToScale(btNoteNumberIn24[sPos], sPos);
					}

					btNewPitchBend[sPos] = getPitchBend(btNoteNumberIn24[sPos], sPos); //changes pitch bend according to frequency table
					btNewNoteNumber[sPos] = get12NoteNumber(btNoteNumberIn24[sPos]);


				}

			}
			if (recordingOn() == true && isResonate[sPos] == false) {
				writeNoteOn(btNewNoteNumber[sPos], btVelocity[sPos], sPos);
				writePitchBend(btNewPitchBend[sPos],sPos);
			}


			//0x2800 is the code for quarter tones coming from the pic
			//send quartertones to the channel one and other tones to channel 0
			fluid_synth_noteon(bt_synth[sPos], btChannel[sPos], btNewNoteNumber[sPos], btVelocity[sPos]);
			fluid_synth_pitch_bend(bt_synth[sPos], btChannel[sPos], btNewPitchBend[sPos]); //////btNewPitchBend

			bt_me->consoleNoteOnEvent(btNewNoteNumber[sPos], btVelocity[sPos], btChannel[sPos]);//////btNewNoteNumber
			bt_me->consolePitchBendEvent(btNewNoteNumber[sPos], btChannel[sPos], btNewPitchBend[sPos]);//////btNewNoteNumber,btNewPitchBend



			lastEventNoteOn = false;
		} else if (lastEventNoteOff == true){


			if (btChannel[sPos] == 9){ //if it is percussion note, 

				btNewPitchBend[sPos] = 0x2000; //no pitch pend
				btNewNoteNumber[sPos] =  btNoteNumber[sPos];//do not change note number
			}
			else{



				//if custom freq table is not selected, the received pitchbend will be used
				if( currentFreqTable != "Custom")
				{

					
					btNewNoteNumber[sPos] =  btNoteNumber[sPos];
					btNewPitchBend[sPos] = bt_pitchBend / 2; //pitch bend sent by uart is twice what it should be because of the onboard synth setting

					//if pitchend is  around 0x4000 , it is tone or semitone . otherwise is a quarter tone
					if ( bt_pitchBend >= (0x4000 - 0x800) && bt_pitchBend < (0x4000 + 0x800) )
						btChannel[sPos] = 0;
					else
						btChannel[sPos] = 1;


				}
				else{ //otherwise, the pitch bend shuld be calculated from the freq table

					

					if (bt_pitchBend == 0x4000) {
						btPitchBend[sPos] = 0x2000;
						btChannel[sPos] = 0;
					} else if (btParam2 == 0x5000) {
						btPitchBend[sPos] = 0x2800;
						btChannel[sPos] = 1;
					}


					btNoteNumberIn24[sPos] = get24NoteNumber(btNoteNumber[sPos], btPitchBend[sPos]);
					if (scaleOn(sPos) == true) {
						btNoteNumberIn24[sPos] = quantizeToScale(btNoteNumberIn24[sPos], sPos);
					}

					btNewPitchBend[sPos] = getPitchBend(btNoteNumberIn24[sPos], sPos); //changes pitch bend according to frequency table
					btNewNoteNumber[sPos] = get12NoteNumber(btNoteNumberIn24[sPos]);

				}
				
			}
			if (recordingOn() == true && isResonate[sPos] == false) {
				writeNoteOff(btNewNoteNumber[sPos], btVelocity[sPos], sPos);
			}

			

			fluid_synth_noteoff(bt_synth[sPos], btChannel[sPos], btNoteNumber[sPos]); ///////////btNewNoteNumber
			bt_me->consoleNoteOffEvent(btNoteNumber[sPos], btChannel[sPos]);//////btNewNoteNumber

			lastEventNoteOff = false;
		} else  //if it is not after note on or note off event, then it is vibrato pitch bend


		{
			btVibrato = btParam1 | (btParam2 << 8); //unsigned number
			short temp = (short)btVibrato; //signed number, accel deflection value
			temp = 4*temp;  // 4 is just to make vibrato bigger

			//if pitchend is  around 0x4000 , it is tone or semitone . otherwise is a quarter tone
			if ( btNewPitchBend[sPos] >= (0x2000 - 0x400) && btNewPitchBend[sPos] < (0x2000 + 0x400) ){ //since  btNewPitchBend[sPos] wont get overwritten without a new strum, we can used it as the last note pitchbend and add the vibrato pitchbend to it
				fluid_synth_pitch_bend(bt_synth[sPos], 0, btNewPitchBend[sPos]+temp);
				//fluid_synth_channel_pressure(bt_synth[sPos] , 0 ,abs(temp/8)); //tested channel pressure, it acts like modulation effect
				bt_me->consolePitchBendEvent(btNewNoteNumber[sPos], 0,  btNewPitchBend[sPos]+temp);
			} else {

				fluid_synth_pitch_bend(bt_synth[sPos], 1,  btNewPitchBend[sPos]+temp);
				bt_me->consolePitchBendEvent(btNewNoteNumber[sPos], 1,  btNewPitchBend[sPos]+temp);
			}



		}



	} else if(bt_message == 0xB) { //0xB = Control Change
		//0x40 = Synth Pedal
		if (btParam1 == 0x40) {
			bt_me->consoleWriteStatus("Control Message (Synth Pedal)");
			fluid_synth_cc(bt_synth[sPos], bt_channel, btParam1, btParam2);
		} else if (btParam1 == 0x78){
			tmpNum.setNum(bt_channel);
			if (bt_channel == 0){
				bt_me->consoleWriteStatus("Staccato");
			}
			fluid_synth_cc(bt_synth[sPos], bt_channel, btParam1, 0);
		} /*else if (btParam1 == 0x07 && bt_channel == 0x04) { //since volume is sent through processCommand, this control message is not needed any more
			tmpNum.setNum(btParam2);
			bt_me->consoleWriteStatus("Volume Changed to " + tmpNum);

			for (int x = 0; x < 4; x++){
				fluid_synth_cc(bt_synth[sPos], x, btParam1, btParam2);
			}
			bt_me->volumeSlider->setValue(btParam2 / 12);
		}*/
	} else if (bt_message == 0xF) {
		//Vibrato Message
		if (btStatus == 0xF0) {
			unsigned short accel_z = (btParam1 | btParam2 << 8);





			/*
			accel_z = accel_z / 2;
			btVibValue = getVibratoValue();
			btInputVoltage=((double)accel_z*3.3)/1024;
			btDelta_f = DetectVibrato(btInputVoltage);

			unsigned int vibratoPitch = btNewPitchBend[sPos]+(btDelta_f*(50*btVibValue));
			if (vibratoPitch > 16383){
			vibratoPitch = 16383;
			} else if (vibratoPitch < 0){
			vibratoPitch = 0;
			}

			if (abs(btDelta_f)>0){
			bt_me->vibratoLbl->setText("Vibrato ON");
			bt_me->consolePitchBendEvent(btNewNoteNumber[sPos], btChannel[sPos], vibratoPitch);
			fluid_synth_pitch_bend(bt_synth[sPos], btChannel[sPos], vibratoPitch);
			} else {
			bt_me->vibratoLbl->setText("Vibrato OFF");
			}
			*/
		} else if (btStatus == 0xF1) {
			cout << "Command Number: " << btParam1 << "\n\n-----VALUE STATE-----\n\n";
		} else if (btStatus == 0xF2) {
			cout << "Command Value: " << btParam1 << "\n";
			bt_me->processCommandFromEtar(btParam1,btParam2, sPos); //when eTar changes the setting in its command mode, it shuould be reflected on the App if connected
		} else if (btStatus == 0xF3) {
			if (btParam1 == 0){
				cout << "\n\n-----UI STATE-----\n\n";
			} else if (btParam1 == 1){
				cout << "\n\n-----PLAY STATE-----\n\n";
			}
		} else if (btStatus == 0xF4){
			bt_me->btComBox->setChecked(true);
		} else if (btStatus == 0xF5) {
			tmpNum.setNum(btParam1);
		}
		else if (btStatus == 0xF9) {
			unsigned short battVal = (btParam1 | btParam2 << 8);  //battVal  =  1024*voltage/5
			//here is the mapping in terms of voltage : v’ = (v - 2.4)*100/(4.05 - 2.4) 
			//and in terms of adc reading, where 5V is 1177:
			// V’ = (V - 564)*100/(953-564)


			double battValuePercentage = (double)((battVal-795)*100/(880-795)); //when batt voltage reaches 840, etar turns off

			if ( battValuePercentage > 100)
				battValuePercentage = 100;
			if ( battValuePercentage < 0)
				battValuePercentage = 0;

			tmpNum.setNum(battValuePercentage);
			bt_me->consoleWriteStatus("Battery: " + tmpNum + "%");
			tmpNum.setNum(battVal);
			bt_me->consoleWriteStatus("Battery: " + tmpNum + "V");
			bt_me->battProgressBar->setValue((int)battValuePercentage);
		}
	} else if (bt_message == 0x3) {
		if (btStatus == 0x30){
			q.b[0] = btParam1;
			q.b[1] = btParam2;
		} else if (btStatus == 0x31) {
			q.b[2] = btParam1;
			q.b[3] = btParam2;
			float s1val = q.f;
			tmpNum.setNum(s1val);
			bt_me->consoleWriteStatus("String 1 Max ADC: " + tmpNum);

			if (s1val >= 570 && s1val <= 590){
				bt_me->fret1Box->setChecked(true);
			}
		} else if (btStatus == 0x32){
			q.b[0] = btParam1;
			q.b[1] = btParam2;
		} else if (btStatus == 0x33) {
			q.b[2] = btParam1;
			q.b[3] = btParam2;
			float s2val = q.f;
			tmpNum.setNum(s2val);
			bt_me->consoleWriteStatus("String 2 Max ADC: " + tmpNum);

			if (s2val >= 570 && s2val <= 590){
				bt_me->fret2Box->setChecked(true);
			}
		} else if (btStatus == 0x34){
			q.b[0] = btParam1;
			q.b[1] = btParam2;
		} else if (btStatus == 0x35) {
			q.b[2] = btParam1;
			q.b[3] = btParam2;
			float s3val = q.f;
			tmpNum.setNum(s3val);
			bt_me->consoleWriteStatus("String 3 Max ADC: " + tmpNum);

			if (s3val >= 570 && s3val <= 590){
				bt_me->fret3Box->setChecked(true);
			}
		} else if (btStatus == 0x36){
			q.b[0] = btParam1;
			q.b[1] = btParam2;
		} else if (btStatus == 0x37) {
			q.b[2] = btParam1;
			q.b[3] = btParam2;
			float s4val = q.f;
			tmpNum.setNum(s4val);
			bt_me->consoleWriteStatus("String 4 Max ADC: " + tmpNum);

			if (s4val >= 570 && s4val <= 590){
				bt_me->fret4Box->setChecked(true);
			}
		} else if (btStatus == 0x38){
			q.b[0] = btParam1;
			q.b[1] = btParam2;
		} else if (btStatus == 0x39) {
			q.b[2] = btParam1;
			q.b[3] = btParam2;
			float st1val = q.f;
			tmpNum.setNum(st1val);
			bt_me->consoleWriteStatus("Strum 1 Rest ADC: " + tmpNum);

			if (st1val >= 470 && st1val <= 520){
				bt_me->strum1Box->setChecked(true);
			}
		} else if (btStatus == 0x3A){
			q.b[0] = btParam1;
			q.b[1] = btParam2;
		} else if (btStatus == 0x3B) {
			q.b[2] = btParam1;
			q.b[3] = btParam2;
			float st2val = q.f;
			tmpNum.setNum(st2val);
			bt_me->consoleWriteStatus("Strum 2 Rest ADC: " + tmpNum);
			if (st2val >= 470 && st2val <= 520){
				bt_me->strum2Box->setChecked(true);
			}
		} else if (btStatus == 0x3C){
			q.b[0] = btParam1;
			q.b[1] = btParam2;
		} else if (btStatus == 0x3D) {
			q.b[2] = btParam1;
			q.b[3] = btParam2;
			float st3val = q.f;
			tmpNum.setNum(st3val);
			bt_me->consoleWriteStatus("Strum 3 Rest ADC: " + tmpNum);
			if (st3val >= 470 && st3val <= 520){
				bt_me->strum3Box->setChecked(true);
			}
		} else if (btStatus == 0x3E){
			q.b[0] = btParam1;
			q.b[1] = btParam2;
		} else if (btStatus == 0x3F) {
			q.b[2] = btParam1;
			q.b[3] = btParam2;
			float st4val = q.f;
			tmpNum.setNum(st4val);
			bt_me->consoleWriteStatus("Strum 4 Rest ADC: " + tmpNum);
			if (st4val >= 470 && st4val <= 520){
				bt_me->strum4Box->setChecked(true);
			}
		}
	}
}

/***************************************************************\
* Name: findBtDevices()										    *
* Parameters: N/A											    *
* Description: This function will find all Bluetooth devices	*
* in range of the PC running the application and place each		*
* device name in a drop down menu on the GUI. The user can		*
* then select one of these devices to connect to.				*
\***************************************************************/
void MainWindowImpl::findBtDevices(){
	if (winsockActive() == true){
		WSAQUERYSET wsaq;
		HANDLE hLookup;
		LPWSAQUERYSET pwsaResults;
		DWORD dwSize;
		QString btName, tmpNum;

		//BLOB devInq;
		//BTH_QUERY_DEVICE myDevInq;

		//clear drop down menu
#ifdef winmm_lib
		btDevList->clear();
		availEtarList->clear();
		btConfigList->clear();
		diagList->clear();
#else
		MainWindowImpl::btDevList2->clear();
		MainWindowImpl::availEtarList->clear();
#endif

		//allocate buffer for results
		pwsaResults = (LPWSAQUERYSET) butuh.buf;
		dwSize  = sizeof(butuh.buf);

		//myDevInq.LAP = 0x9E8B33;
		//myDevInq.length = 30;

		//devInq.cbSize = sizeof(myDevInq);
		//devInq.pBlobData = (BYTE*) &myDevInq;

		//configure WSAQUERYSET for bluetooth
		ZeroMemory(&wsaq, sizeof(wsaq));
		wsaq.dwSize = sizeof(wsaq);
		wsaq.dwNameSpace = NS_BTH; // namespace MUST be NS_BTH for bluetooth queries
		wsaq.lpcsaBuffer = NULL;
		//wsaq.lpBlob = &devInq;

		//cout << "Attempting to find devices in range" << endl;

		//initialize searching procedure
		if (WSALookupServiceBegin(&wsaq, LUP_CONTAINERS, &hLookup) == SOCKET_ERROR) {
			if (WSAGetLastError() == 10108) {
				consoleWriteWarning("No Bluetooth devices in range");
			} else {
				tmpNum.setNum(WSAGetLastError());
				consoleWriteError("WSALookupServiceBegin() failed: " + tmpNum);
			}
		} else {
			ZeroMemory(pwsaResults, sizeof(WSAQUERYSET));
			pwsaResults->dwSize = sizeof(WSAQUERYSET);
			pwsaResults->dwNameSpace = NS_BTH;
			pwsaResults->lpBlob = NULL;

			//iterate through all found devices, returning name
			while (WSALookupServiceNext(hLookup, LUP_RETURN_NAME, &dwSize, pwsaResults) == 0 )
			{
				//cout << "1" << endl;
				//converts returned name into QString and adds to drop-down
				wstring myString(pwsaResults->lpszServiceInstanceName);
				btName = QString::fromStdWString(myString);
				//consoleWriteStatus(btName);
				//cout << "2" << endl;
				//wcout << myString << endl;
#ifdef winmm_lib
				btConfigList->addItem(btName);
				btDevList->addItem(btName);
				availEtarList->addItem(btName);
				diagList->addItem(btName);
#else
				MainWindowImpl::btDevList2->addItem(btName);
				MainWindowImpl::availEtarList->addItem(btName);
#endif
				//cout << "3" << endl;
			}

			//cout << "End Loop" << endl;
			if(WSALookupServiceEnd(hLookup) != 0) {
				tmpNum.setNum(WSAGetLastError());
				consoleWriteError("WSALookupServiceEnd(hLookup) failed with error code " + tmpNum);
			}
		}
	}
}

/***************************************************************\
* Name: btNameToAddr(const char*, BTH_ADDR *)				    *
* Parameters: const char* pszRemoteName - name of BT Device	    *
* BTH_ADDR * - Bluetooth Address pointer to fill up				*
* Description: This function takes a device name, such as		*
* "eTar-BT", obtains its related device address and places it	*
* into pRemoteBtAddr.											*
\***************************************************************/
void btNameToAddr(IN const char * pszRemoteName, OUT BTH_ADDR * pRemoteBtAddr) {
	INT				iResult = 0;
	BOOL			bContinueLookup = FALSE;
	ULONG			ulFlags = 0, ulPQSSize = sizeof(WSAQUERYSET);
	HANDLE			hLookup = 0;
	PWSAQUERYSET	pWSAQuerySet = NULL;
	const char * deviceName;
	QString tempString, tmpNum;

	bt_me = getWindowPointer();

	//allocate memory for returned structure
	pWSAQuerySet = (PWSAQUERYSET) HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, ulPQSSize);

	if (pWSAQuerySet != NULL) {
		//set flag for device inquiry, return device name and device address
		ulFlags = LUP_CONTAINERS | LUP_RETURN_NAME | LUP_RETURN_ADDR;

		//setup for looking up devices
		iResult = 0;
		hLookup = 0;
		bContinueLookup = FALSE;
		ZeroMemory(pWSAQuerySet, ulPQSSize);
		pWSAQuerySet->dwNameSpace = NS_BTH;
		pWSAQuerySet->dwSize = sizeof(WSAQUERYSET);
		iResult = WSALookupServiceBegin(pWSAQuerySet, ulFlags, &hLookup);

		//check if WSALookupServiceBegin() called successfully
		if ( (NO_ERROR == iResult) && (NULL != hLookup) ) {
			bContinueLookup = TRUE;
		} else if ( iResult != NO_ERROR ) {
			if (WSAGetLastError() == 10108) {
				//error code 10108 means no Bluetooth devices are in range.
				bt_me->consoleWriteWarning("No devices in range");
			} else {
				tmpNum.setNum(WSAGetLastError());
				bt_me->consoleWriteError("WSALookupServiceBegin() failed: " + tmpNum);
			}
			bContinueLookup = FALSE;
		}

		while ( bContinueLookup ) {
			// Get information about next bluetooth device

			if (NO_ERROR == WSALookupServiceNext(hLookup, ulFlags, &ulPQSSize, pWSAQuerySet)) {
				if (pWSAQuerySet->lpszServiceInstanceName != NULL) {
					//convert LPWSTR to const char* using QString functions
					wstring myNameString(pWSAQuerySet->lpszServiceInstanceName);
					tempString = QString::fromStdWString(myNameString);
					QByteArray btNameArray = tempString.toLocal8Bit();
					deviceName = btNameArray.data();

					//if the names match then device has been found, and get address
					if (0==_stricmp(deviceName, pszRemoteName)) {
						CopyMemory(pRemoteBtAddr,
							&((PSOCKADDR_BTH) pWSAQuerySet->lpcsaBuffer->RemoteAddr.lpSockaddr)->btAddr,
							sizeof(*pRemoteBtAddr));
						bRemoteDeviceFound[newSocket] = true;
						bContinueLookup = false;
					}
				}
			} else {
				if ( WSA_E_NO_MORE == ( iResult = WSAGetLastError() ) ) { //No more data
					bContinueLookup = FALSE; // No more devices found.  Exit the lookup.
				} else if ( WSAEFAULT == iResult ) {
					// The buffer for QUERYSET was insufficient.
					// In such case 3rd parameter "ulPQSSize" of function "WSALookupServiceNext()" receives
					// the required size.  So we can use this parameter to reallocate memory for QUERYSET.
					HeapFree(GetProcessHeap(), 0, pWSAQuerySet);
					pWSAQuerySet = (PWSAQUERYSET) HeapAlloc(GetProcessHeap(), HEAP_ZERO_MEMORY, ulPQSSize);
					if ( NULL == pWSAQuerySet ) {
						bt_me->consoleWriteError("Unable to allocate memory for WSAQERYSET");
						bContinueLookup = FALSE;
					}
				} else {
					tmpNum.setNum(iResult);
					bt_me->consoleWriteError("WSALookupServiceNext() failed with error code " + tmpNum);
					bContinueLookup = FALSE;
				}
			}
		}
		// End the lookup service
		WSALookupServiceEnd(hLookup);

	} else {
		bt_me->consoleWriteError("Unable to allocate memory for WSAQUERYSET");
	}

	if ( NULL != pWSAQuerySet ) {
		HeapFree(GetProcessHeap(), 0, pWSAQuerySet);
		pWSAQuerySet = NULL;
	}
}

/***************************************************************\
* Name: connectToBtDevice(QString)							    *
* Parameters: QString devName - the device name in a string		*
* Description: After a list of Bluetooth devices has been put	*
* into the drop down menu the user is able to select one. When  *
* they do this function is called and passed the name in a		*
* QString variable. It then passes it to a function that gets	*
* the corresponding address to that name, and attempts to		*
* connect to the device.										*
\***************************************************************/
void MainWindowImpl::connectToBtDevice(QString devName) {
	QString tmpString;
	//If not connected, or in concert mode, accept new connection.
	//Winsock must be active and no more than 5 eTar's connected.
	if ((btConnected(newSocket) == false || isConcertMode() == true) && winsockActive() == true) {
		ULONGLONG 	ululRemoteBthAddr = 0; //address variable

		//convert devName to const char*
		QByteArray btByteArray = devName.toLocal8Bit();
		const char * btDevName = btByteArray.data();

		//get address based on device name
		btNameToAddr(btDevName, (BTH_ADDR *) &ululRemoteBthAddr);
		tmpString = btDevName;

		//if the device was found, attempt to connect
		if (bRemoteDeviceFound[newSocket] == true) {
			consoleWriteStatus("Connecting to " + tmpString);
			ss2[newSocket].deviceName = btDevName;
			connect_to_bt(ululRemoteBthAddr);
		} else if (bRemoteDeviceFound[newSocket] == false) {
			consoleWriteWarning("Device " + tmpString + " not found");
		}
	} else {
		consoleWriteWarning("Bluetooth already connected");
	}
}

/***************************************************************\
* Name: connect_to_bt(ULONGLONG)							    *
* Parameters: ULONGLONG remoteAddress - The address of device	*
* Description: This function accepts the address of a device	*
* and attempts to open a socket to the device, then connect		*
* to the device. If the connection was successful, it will send	*
* a message to the device to confirm connectivity.				*
\***************************************************************/
void connect_to_bt(ULONGLONG remoteAddress) {
	QString tmpNum;
	if (winsockActive() == true) {
		bt_me = getWindowPointer();

		//configure socket for Bluetooth
		SockAddrBthServer.addressFamily = AF_BTH;
		SockAddrBthServer.btAddr = (BTH_ADDR) remoteAddress;
		SockAddrBthServer.serviceClassId = g_guidServiceClass;
		SockAddrBthServer.port = 1; //eTar-BT has uses port 1

		bt_me->consoleWriteStatus("Attempting to create socket...");

		//create socket
		btSocket[newSocket] = socket(AF_BTH, SOCK_STREAM, BTHPROTO_RFCOMM);
		if ( btSocket[newSocket] == INVALID_SOCKET ) {
			tmpNum.setNum(WSAGetLastError());
			bt_me->consoleWriteError("socket() call failed. WSAGetLastError = " + tmpNum);
			btConnect[newSocket] = false;
			bRemoteDeviceFound[newSocket] = false;
		} else {
			bt_me->consoleWriteStatus("Socket creation succeeded.");
			bt_me->consoleWriteStatus("Connecting...");

			//connect to specified device over create socket
			if ( SOCKET_ERROR == connect(btSocket[newSocket], (struct sockaddr *) &SockAddrBthServer, sizeof(SOCKADDR_BTH)) ) {
				tmpNum.setNum(WSAGetLastError());
				bt_me->consoleWriteError("connect() call failed. WSAGetLastError = " + tmpNum);
				btConnect[newSocket] = false;
				bRemoteDeviceFound[newSocket] = false;

#ifdef winmm_lib
				bt_me->btStatus->setText("Bluetooth Status: Disconnected");
#else
				bt_me->btStatus2->setText("Bluetooth Status: Disconnected");
#endif
			} else {
				bt_me->consoleWriteStatus("Connection successful");
				bt_me->consoleWriteStatus("Attempting to create thread...");

				//sets the end flag, socket and ID in the struct
				ss2[newSocket].end = false;
				ss2[newSocket].mySocket = btSocket[newSocket];
				ss2[newSocket].socketNum = newSocket;

				// Create independent thread that will receive Bluetooth data
				btRet = pthread_create(&bt_thread[newSocket], NULL, bt_check_thread, (void*)&ss2[newSocket]);

				if (btRet != 0){
					btConnect[newSocket] = false;
					bRemoteDeviceFound[newSocket] = false;
					if (btRet == EINVAL){
						bt_me->consoleWriteError("The value specified for the argument is not correct");
					} else if (btRet == EAGAIN) {
						bt_me->consoleWriteError("The system didn't have enough resources to create another thread\nor the maximum number of threads for this job has been reached.");
					} else if (btRet == EBUSY) {
						bt_me->consoleWriteError("The system cannot allow thread creation in this process at this time.");
					} else {
						tmpNum.setNum(btRet);
						bt_me->consoleWriteError("pthread_create() not successful - Error #: " + tmpNum);
					}
				} else if (btRet == 0 ) {
					btConnect[newSocket] = true;

					tmpNum.setNum(newSocket);
					bt_me->consoleWriteStatus("Thread creation successful");
					bt_me->consoleWriteStatus("Opening Bluetooth Channel " + tmpNum);

					//if not the 1st device, create new synth instance
					if (newSocket > 0){
						bt_me->consoleWriteStatus("Starting Concert Synth " + tmpNum);
						bt_me->startConcertSynth(newSocket);
					}

					//Increase the size of all vectors by 1 and initialize
					newVectorElement();


					//Sync all settings
					//synchronizeWithEtar(newSocket);
					//Sleep(2000);
					bt_me->readPicSettings(newSocket);
					//Sleep(1000);

#ifdef winmm_lib
					bt_me->btStatus->setText("Bluetooth Status: Connected");
					bt_me->curConnectLbl->setText("Connected");
					bt_me->profileLoad->setEnabled(true);
					bt_me->midiInList->setEnabled(false);
					bt_me->midiUpdateList->setEnabled(false);
					bt_me->midiOutList->setEnabled(false);
					bt_me->midiDisconnectBtn->setEnabled(false);
					bt_me->concertBtn->setEnabled(false);
					bt_me->soloSwitchBtn->setEnabled(false);

					bt_me->startThreshDial->setEnabled(true);
					bt_me->startThreshSpinBox->setEnabled(true);
					bt_me->returnThreshDial->setEnabled(true);
					bt_me->returnThreshSpinBox->setEnabled(true);
					bt_me->strumTimingDial->setEnabled(true);
					bt_me->strumTimingSpinBox->setEnabled(true);
					bt_me->fretNoiseMarginDial->setEnabled(true);
					bt_me->fretNoiseMarginSpinBox->setEnabled(true);
					bt_me->autoCalibDial->setEnabled(true);
					bt_me->autoCalibSpinBox->setEnabled(true);
					bt_me->tappingVolumeDial->setEnabled(true);
					bt_me->tappingVolumeSpinBox->setEnabled(true);
					bt_me->tappingDebounceNumDial->setEnabled(true);
					bt_me->tappingDebounceNumSpinBox->setEnabled(true);
					bt_me->vibSampleDial->setEnabled(true);
					bt_me->vibSampleSpinBox->setEnabled(true);
					bt_me->vibratoDial->setEnabled(true);
					//bt_me->vibValueSpinBox->setEnabled(true);
#else
					bt_me->btStatus2->setText("Bluetooth Status: Connected");
					bt_me->curConnectLbl->setText("Connected");
					bt_me->profileLoad->setEnabled(true);
					bt_me->libusbConnect->setEnabled(false);
					bt_me->libusbDisconnect->setEnabled(false);
					bt_me->libusbReconnect->setEnabled(false);
#endif

					//If concert mode, increase the device counter
					if (bt_me->isConcertMode() == true){
						newSocket++;
					}

					bt_me->consoleWriteStatus("Success - Begin accepting strums");
					// send BT connect message to etar to turn the speaker off
					sendBtData(0x31,0x31, 0);
				}
			}
		}
	}
}

/***************************************************************\
* Name: disconnectBt()										    *
* Parameters: N/A												*
* Description: This function will be called when the user 		*
* the disconnect button in the Bluetooth menu. It will first	*
* send a message to the device to let it know the connection	*
* is closing, and then it will close the socket that the		*
* Bluetooth device was on and end the background receiving		*
* thread. The USB menu will then become enabled.				*
\***************************************************************/
void MainWindowImpl::disconnectBt() {
	if (btConnected(0) == true) {
		// send BT disconnect message to etar to turn the speaker on
		sendBtData(0x30,0x30, 0);

		//Sleep(1000);
		//close the socket
		closesocket(btSocket[0]);

		//end the background thread
		ss2[0].end = true;
		pthread_join(bt_thread[0], NULL);

		//set Bluetooth flags false
		bRemoteDeviceFound[0] = false;
		btConnect[0] = false;

		//enable USB menu and change Bluetooth status
#ifdef winmm_lib
		MainWindowImpl::btStatus->setText("Bluetooth Status: Disconnected");
		MainWindowImpl::curConnectLbl->setText("Disconnected");
		MainWindowImpl::profileLoad->setEnabled(false);
		MainWindowImpl::midiDisconnectBtn->setEnabled(true);
		MainWindowImpl::midiInList->setEnabled(true);
		MainWindowImpl::midiUpdateList->setEnabled(true);
		MainWindowImpl::midiOutList->setEnabled(true);
		MainWindowImpl::concertBtn->setEnabled(true);
		MainWindowImpl::soloSwitchBtn->setEnabled(true);

		bt_me->startThreshDial->setEnabled(false);
		bt_me->startThreshSpinBox->setEnabled(false);
		bt_me->returnThreshDial->setEnabled(false);
		bt_me->returnThreshSpinBox->setEnabled(false);
		bt_me->strumTimingDial->setEnabled(false);
		bt_me->strumTimingSpinBox->setEnabled(false);
		bt_me->fretNoiseMarginDial->setEnabled(false);
		bt_me->fretNoiseMarginSpinBox->setEnabled(false);
		bt_me->autoCalibDial->setEnabled(false);
		bt_me->autoCalibSpinBox->setEnabled(false);
		bt_me->tappingVolumeDial->setEnabled(false);
		bt_me->tappingVolumeSpinBox->setEnabled(false);
		bt_me->tappingDebounceNumDial->setEnabled(false);
		bt_me->tappingDebounceNumSpinBox->setEnabled(false);
		bt_me->vibSampleDial->setEnabled(false);
		bt_me->vibSampleSpinBox->setEnabled(false);
		//bt_me->vibratoDial->setEnabled(false);
		//bt_me->vibValueSpinBox->setEnabled(false);
#else
		bt_me->btStatus2->setText("Bluetooth Status: Disconnected");
		bt_me->curConnectLbl->setText("Disconnected");
		bt_me->profileLoad->setEnabled(false);
		bt_me->libusbConnect->setEnabled(true);
		bt_me->libusbDisconnect->setEnabled(true);
		bt_me->libusbReconnect->setEnabled(true);
#endif
		bt_me->battProgressBar->setValue(0); //when disconnected, reset the battery progress bar to zero
		consoleWriteStatus("Bluetooth Disconnected");

	} else {
		consoleWriteWarning("Bluetooth not connected");
	}
}

/***************************************************************\
* Name: sendBtData(char, char)								    *
* Parameters: char tempData1 - The first byte to transfer	    *
* tempData2 - The second byte to transfer						*
* Description: This function will accept 2 bytes and then		*
* send it over the Bluetooth connection.						*
\***************************************************************/
void sendBtData(unsigned char tempData1, unsigned char tempData2, int devNum) {
	char btSendData[2];
	int tmpRet;
	QString tmpErr;
	bt_me = getWindowPointer();

	btSendData[0] = (char)tempData1; //btData[0]
	btSendData[1] = (char)tempData2; //btData[1]

	tmpRet = send(btSocket[devNum], &btSendData[0], 1, 0);
	if (tmpRet == SOCKET_ERROR){
		tmpErr.setNum(WSAGetLastError());
		bt_me->consoleWriteError("send() error = " + tmpErr);
	}

	//Sleep(100);
	tmpRet = send(btSocket[devNum], &btSendData[1], 1, 0);
	if (tmpRet == SOCKET_ERROR){
		tmpErr.setNum(WSAGetLastError());
		bt_me->consoleWriteError("send() error = " + tmpErr);
	}
}

/***************************************************************\
* Name: closeBt()											    *
* Parameters: N/A												*
* Description: This function will attempt to close the socket	*
* that the Bluetooth connection is using and then end the		*
* Bluetooth background thread.									*
\***************************************************************/
void closeBt(){
	sendBtData(0x30,0x30, 0);

	//Close All Open Sockets and Threads
	for (int q = 0; q <= newSocket; q++){
		//close the socket
		closesocket(btSocket[q]);

		//end the background thread
		ss2[q].end = true;
		pthread_join(bt_thread[q], NULL);
	}
}

/***************************************************************\
* Name: btConnected()										    *
* Parameters: N/A												*
* Description: This function will return the status of the		*
* Bluetooth connected flag. It is used to check the Bluetooth	*
* status in other functions.									*
\***************************************************************/
bool btConnected(int btNum){
	if (btConnect[btNum] == true){
		return true;
	} else {
		return false;
	}
}

/***************************************************************\
* Name: winsockActive()										    *
* Parameters: N/A												*
* Description: This function will return the status of the		*
* Winsock activated flag. It is used by other functions to		*
* check if Winsock has been started.							*
\***************************************************************/
bool winsockActive(){
	if (winsockActivated == true) {
		return true;
	} else {
		return false;
	}
}

/*************************************************\
*  Windows Concert Mode Connection Functions    *
\*************************************************/
/***************************************************************\
* Name: void connectBtMult()								    *
* Parameters: N/A												*
* Description: This function is called when the application is	*
* in Concert Mode and the connect button is pressed. It gets the*
* selected device name from the list. The name is then passed to* 
* the connect function. The connect function will start a new	*
* synth instance if need be, and use all the proper vector		*
* positions. After the connect function runs, it gets the device*
* number. It checks if the connect flag has been successfully	*
* set and makes any appropriate GUI changes.					*
\***************************************************************/
void MainWindowImpl::connectBtMulti(){
	if (availEtarList->currentItem() != NULL){
		QListWidgetItem *btItem = availEtarList->currentItem();
		QString btStr = btItem->text();
		connectToBtDevice(btStr);

		int eNum = getEtarNum(btStr);

		if (btConnect[eNum] == true){

			//send messeage to etar to turn the speaker off because BT connected
			sendMessageToEtar(0x31, 0x31, 0 , eNum);


			availEtarList->takeItem(bt_me->availEtarList->currentRow());
			connEtarList->addItem(btItem);

			instDevSelect->addItem(btStr);
			tuneDevSelect->addItem(btStr);
			setDevSelect->addItem(btStr);
			effDevSelect->addItem(btStr);
			tranDevSelect->addItem(btStr);
			volDevSelect->addItem(btStr);
			freqDevSelect->addItem(btStr);
			scalDevSelect->addItem(btStr);
			profDevSelect->addItem(btStr);
		}
	} else {
		consoleWriteWarning("No Bluetooth Device Selected");
	}
}

/***************************************************************\
* Name: void disconnectBtMulti()							    *
* Parameters:N/A												*
* Description: This function will close the Bluetooth connection*
* to the device selected in the list. The socket, background    *
* thread and synth instance are all closed. The appropriate GUI *
* changes are made and the vector sizes are decreased.			*
\***************************************************************/
void MainWindowImpl::disconnectBtMulti(){
	int aPos, tmpPos;
	QString tmpNum;

	if (connEtarList->currentItem() != NULL){

		//gets name of selected device
		QListWidgetItem *btItem = MainWindowImpl::connEtarList->currentItem();
		QString btStr = btItem->text();

		//gets device ID from name
		aPos = getEtarNum(btStr);
		//send messeage to etar to turn the speaker on because BT disconnecte
		sendMessageToEtar(0x30, 0x30, 0 , aPos);


		//close socket
		closesocket(btSocket[aPos]);





		//end the background thread
		ss2[aPos].end = true;
		pthread_join(bt_thread[aPos], NULL);

		//end synth if it was a concert synth
		if (aPos > 0) {
			endConcertSynth(aPos);
		}

		tmpNum.setNum(aPos);
		consoleWriteStatus("Closing Bluetooth Channel " + tmpNum);

		//Move Item from Connected to Available
		MainWindowImpl::connEtarList->takeItem(bt_me->connEtarList->currentRow());
		MainWindowImpl::availEtarList->addItem(btItem);

		//Remove from device selection lists
		tmpPos = MainWindowImpl::instDevSelect->findText(btStr);
		MainWindowImpl::instDevSelect->removeItem(tmpPos);

		tmpPos = MainWindowImpl::tuneDevSelect->findText(btStr);
		MainWindowImpl::tuneDevSelect->removeItem(tmpPos);

		tmpPos = MainWindowImpl::setDevSelect->findText(btStr);
		MainWindowImpl::setDevSelect->removeItem(tmpPos);

		tmpPos = MainWindowImpl::effDevSelect->findText(btStr);
		MainWindowImpl::effDevSelect->removeItem(tmpPos);

		tmpPos = MainWindowImpl::tranDevSelect->findText(btStr);
		MainWindowImpl::tranDevSelect->removeItem(tmpPos);

		tmpPos = MainWindowImpl::volDevSelect->findText(btStr);
		MainWindowImpl::volDevSelect->removeItem(tmpPos);

		tmpPos = MainWindowImpl::freqDevSelect->findText(btStr);
		MainWindowImpl::freqDevSelect->removeItem(tmpPos);

		tmpPos = MainWindowImpl::scalDevSelect->findText(btStr);
		MainWindowImpl::scalDevSelect->removeItem(tmpPos);

		tmpPos = MainWindowImpl::profDevSelect->findText(btStr);
		MainWindowImpl::profDevSelect->removeItem(tmpPos);

		//if last etar disconnected
		if (MainWindowImpl::connEtarList->count() == 0){
			//set connection flags
			bRemoteDeviceFound[aPos] = false;
			btConnect[aPos] = false;
			//enable buttons
			MainWindowImpl::btStatus->setText("Bluetooth Status: Disconnected");
			MainWindowImpl::curConnectLbl->setText("Disconnected");
			MainWindowImpl::profileLoad->setEnabled(false);
			MainWindowImpl::midiDisconnectBtn->setEnabled(true);
			MainWindowImpl::midiInList->setEnabled(true);
			MainWindowImpl::midiUpdateList->setEnabled(true);
			MainWindowImpl::midiOutList->setEnabled(true); //this shouldn't get active
			MainWindowImpl::concertBtn->setEnabled(true);
			MainWindowImpl::soloSwitchBtn->setEnabled(true);

			bt_me->startThreshDial->setEnabled(false);
			bt_me->startThreshSpinBox->setEnabled(false);
			bt_me->returnThreshDial->setEnabled(false);
			bt_me->returnThreshSpinBox->setEnabled(false);
			bt_me->strumTimingDial->setEnabled(false);
			bt_me->strumTimingSpinBox->setEnabled(false);
			bt_me->fretNoiseMarginDial->setEnabled(false);
			bt_me->fretNoiseMarginSpinBox->setEnabled(false);
			bt_me->autoCalibDial->setEnabled(false);
			bt_me->autoCalibSpinBox->setEnabled(false);
			bt_me->tappingVolumeDial->setEnabled(false);
			bt_me->tappingVolumeSpinBox->setEnabled(false);
			bt_me->tappingDebounceNumDial->setEnabled(false);
			bt_me->tappingDebounceNumSpinBox->setEnabled(false);
			bt_me->vibSampleDial->setEnabled(false);
			bt_me->vibSampleSpinBox->setEnabled(false);
			bt_me->vibratoDial->setEnabled(false);
			//bt_me->vibValueSpinBox->setEnabled(false);
		} else {
			//delete vector element at position aPos
			delVectorElement(aPos);
		}

		newSocket--;
	} else {
		consoleWriteWarning("No Bluetooth Device Selected");
	}
}

/***************************************************************\
* Name:	START_STOP getSSElement								    *
* Parameters: int vPos - vector position						*
* Description: returns a copy of the START_STOP struct at		*
* position vPos.												*
\***************************************************************/
START_STOP getSSElement(int vPos){
	return ss2.at(vPos);
}

SOCKET getConfigSocket(int vPos){
	return btSocket[vPos];
}

#elif defined bt_linux
/*****************************************************************************************\
* Linux Bluetooth                                                                        *
\*****************************************************************************************/
/*************************************************\
* Linux Variables                               *
\*************************************************/
//communication / thread variables
int s, status, bytes_read;
START_STOP ss3;
pthread_t btLinux_thread;
int btRet2;
unsigned long buf;
char deviceAddr[19] = { 0 };

//processing variables
double btDelta_f, btInputVoltage;
int btVibValue;
unsigned int btNoteNumberIn24, btNewNoteNumber, btChannel, btNoteNumber, btVelocity, \
	btPitchBend, bt_status , bt_message, bt_channel, bt_param1, bt_param2;
unsigned int btNewPitchBend = 8192;

//pointers
fluid_synth_t *bt_synth;
MainWindowImpl *bt_me;
fluid_audio_driver_t* btDriver;

//flag
bool btLinuxConnect = false;
bool isResonate = false;

/*************************************************\
* Linux Functions                               *
\*************************************************/
/***************************************************************\
* Name: connectToLinuxBt()              			*
* Parameters: N/A                                       	*
* Description: This function connects to the hard coded         *
* Bluetooth Device address using sockets. Sets a flag on        *
* successful connect.                                           *
\***************************************************************/
void connectToLinuxBt(char* devAddress){
	struct sockaddr_rc addr = { 0 };

	char dest[18];

	strcpy(dest, devAddress);

	bt_me = getWindowPointer();

	cout << "Connecting to " << dest << "...\n";

	// allocate a socket
	s = socket(AF_BLUETOOTH, SOCK_STREAM, BTPROTO_RFCOMM);

	if (s >= 0){
		cout << "socket() success.\n";

		// set the connection parameters (who to connect to)
		addr.rc_family = AF_BLUETOOTH;
		addr.rc_channel = (uint8_t) 1;
		str2ba( dest, &addr.rc_bdaddr );

		//fcntl(s, F_SETFL, O_NONBLOCK);

		// connect to server
		status = connect(s, (struct sockaddr *)&addr, sizeof(addr));

		if (status == 0){
			cout << "connect() success.\n";

			ss3.end = false;

			// Create independent thread that will receive Bluetooth data
			btRet2 = pthread_create(&btLinux_thread, NULL, btLinux_check_thread, (void*) &ss3);

			if (btRet2 == 0){
				cout << "pthread_create() successful.\nBegin accepting strums..\n";

				btLinuxConnect = true;

				bt_me->btStatus->setText("Connected");
				bt_me->midiUpdateList->setEnabled(false);
#ifndef mini6410
				bt_me->curConnectLbl->setText("Connected");
				bt_me->midiInList->setEnabled(false);
				bt_me->midiOutList->setEnabled(false);
				bt_me->midiDisconnectBtn->setEnabled(false);
#endif
			} else if (btRet2 != 0 ) {
				if (btRet2 == EINVAL){
					cout << "The value specified for the argument is not correct.\n";
				} else if (btRet2 == EAGAIN) {
					cout << "The system didn't have enough resources to create another thread\nor the maximum number of threads for this job has been reached.\n";
				} else if (btRet2 == EBUSY) {
					cout << "The system cannot allow thread creation in this process at this time.\n";
				} else {
					cout << "pthread_create() not successful.\nError #: " << btRet2 << "\n";
				}
			}
		} else {
			cout << "Error with connect() call.\n";

			cout << errno << "\n";

		}
	} else {
		cout << "Error with socket() call.\n";
	}
}

/***************************************************************\
* Name: disconnectBt()   			        *
* Parameters: N/A                                               *
* Description: This function allows the user to disconnect      *
* from the GUI. It calls disconnectFromLinuxBt().               *
\***************************************************************/
void MainWindowImpl::disconnectBt(){
	disconnectFromLinuxBt();
}

/***************************************************************\
* Name: disconnectFromLinuxBt()   			        *
* Parameters: N/A                                               *
* Description: This function will attempt to close the socket	*
* that the Bluetooth connection is using and then end the       *
* Bluetooth background thread.					*
\***************************************************************/
void disconnectFromLinuxBt(){
	int closeRet;
#ifndef bt_mini
	bt_me = getWindowPointer();
#endif

	closeRet = close(s);
	if (closeRet == 0) {
		cout << "Socket Closed.\n";
	} else {
		cout << "close() error.\n";
	}

	ss3.end = true;

	cout << "pthread_join\n";

	closeRet = pthread_join(btLinux_thread, NULL);
	if (closeRet == 0) {
		cout << "Thread Ended.\n";

		//enable USB menu and change Bluetooth status
		bt_me->btStatus->setText("Disconnected");
		/*
		bt_me->midiDisconnectBtn->setEnabled(true);
		bt_me->midiInList->setEnabled(true);
		bt_me->midiUpdateList->setEnabled(true);
		bt_me->midiOutList->setEnabled(true);
		*/


	} else {
		cout << "pthread_join() error.\n";
	}
}

/****************************************************************\
* Name: sendBtLinuxData(unsigned char, unsigned char)		 *
* Parameters: unsigned char tempVal1 - The first byte to transfer*
* unsigned char tempData2 - The second byte to transfer		 *
* Description: This function will accept 2 bytes and then	 *
* send it over the Bluetooth connection.			 *
\****************************************************************/
void sendBtLinuxData(unsigned char tempVal1, unsigned char tempVal2) {
	int sendRtn;

	sendRtn = write(s, &tempVal1, 1);
	if (sendRtn > 0) {
		sendRtn = write(s, &tempVal2, 1);
		if (sendRtn <= 0) {
			cout << "write() error!\n";
		}
	} else {
		cout << "write() error!\n";
	}

}


/***************************************************************\
* Name: bool btLinuxConnected()                                 *
* Parameters: N/A						*
* Description: This function will return the status of the	*
* Bluetooth connected flag. It is used to check the Bluetooth	*
* status in other functions.					*
\***************************************************************/
bool btLinuxConnected(){
	if (btLinuxConnect == true) {
		return true;
	} else {
		return false;
	}
}

/***************************************************************\
* Name: *btLinux_check_thread(void *)			        *
* Parameters: void * ptr - Pointer to Start/Stop structure      *
* Description: This runs in the background and		        *
* constantly scans for recevied data over the Bluetooth	        *
* connection using recv(). If a byte is received and recognized *
* as a MIDI message, it will pass the data to the processing    *
* function.                                                     *
\***************************************************************/
void *btLinux_check_thread(void * ptr)
{
	//stores the status byte temporarily
	unsigned int bt_temp;

	while(((START_STOP*)ptr)->end == false){
		bytes_read = read(s, &buf, 1);
		//bytes_read = recv(s, &buf, 1, MSG_DONTWAIT);
		if (bytes_read == 1 && ((START_STOP*)ptr)->end == false) {
			bt_status = buf;
			// cout << "\n\n" << hex << buf << "\n";
			bytes_read = read(s, &buf, 1);
			//bytes_read = recv(s, &buf, 1, MSG_DONTWAIT);
			if (bytes_read == 1 && ((START_STOP*)ptr)->end == false) {
				bt_param1 = buf;
				//cout << hex << buf << "\n";
				bytes_read = read(s, &buf, 1);
				//bytes_read = recv(s, &buf, 1, MSG_DONTWAIT);
				if (bytes_read == 1 && ((START_STOP*)ptr)->end == false) {
					bt_param2 = buf;
					bt_temp = (bt_status>>4) & 0x0F;
					//cout << "bt_temp: 0x" << hex << bt_temp << "\n";
					//if the status byte is a recognized message, obtain
					//the next 2 bytes and process the data
					if (bt_temp == 0x9 || 0xE || 0x8 || 0xB || 0x1 || 0x2) {

						process_btLinux_data(bt_status, bt_param1, bt_param2);
					}
				}
			}
		}
		usleep(1000);
	}
	cout << "ended\n";
	return NULL;
}

/***************************************************************\
* Name:								*
* process_btLinux_data(unsigned int, unsigned int, unsigned int)*
* Parameters: unsigned int btStatus - contains MIDI Status Byte *
* unsigned int btParam1 - the first parameter of MIDI Message	*
* unsigned int btParam2 - the second parameter of MIDI Message  *
* Description: When the scanning thread receives data, it is	*
* passed to this function. This function will process the MIDI	*
* data and take the appropriate action.                         *
\***************************************************************/
void process_btLinux_data(unsigned int btStatus, unsigned int btParam1, unsigned int btParam2){
	unsigned int btVibrato;
	bt_message = (btStatus>>4) & 0x0F;
	bt_channel = btStatus & 0x0F;

	bt_synth = getActiveSynth();
	bt_me = getWindowPointer();

	if (bt_message == 0x9) { //0x9 = Note On
		btNoteNumber = btParam1;
		btVelocity = btParam2;
		if (bt_channel == 2){
			isResonate = TRUE;
		} else {
			isResonate = FALSE;
		}
		lastEventNoteOn = true;
	} else if (bt_message == 0x8) { //0x8 = Note Off
		btNoteNumber = btParam1;
		btVelocity = btParam2;
		if (bt_channel == 2){
			isResonate = TRUE;
		} else {
			isResonate = FALSE;
		}

		lastEventNoteOff = true;
	} else if(bt_message == 0xE) { //0xE = Pitch Bend
		if (lastEventNoteOn == true){
			//Bluetooth uses NRPN Values for PitchBend to be compatible with synth chip.
			if (btParam2 == 0x40) {
				btPitchBend = 0x2000;
				btChannel = 0;
			} else if (btParam2 == 0x50) {
				btPitchBend = 0x2800;
				btChannel = 1;
			}

			btNoteNumberIn24 = get24NoteNumber(btNoteNumber, btPitchBend);
			if (scaleOn(0) == true) {
				btNoteNumberIn24 = quantizeToScale(btNoteNumberIn24, 0);
			}

			btNewPitchBend = getPitchBend(btNoteNumberIn24, 0); //changes pitch bend according to frequency table
			btNewNoteNumber = get12NoteNumber(btNoteNumberIn24);

#ifndef mini6410
			if (recordingOn() == true && isResonate == false) {
				writeNoteOn(btNewNoteNumber, btVelocity, 0);
				writePitchBend(btNewPitchBend,0);
			}
#endif

			//0x2800 is the code for quarter tones coming from the pic
			//send quartertones to the channel one and other tones to channel 0
			fluid_synth_noteon(bt_synth, btChannel, btNewNoteNumber, btVelocity);
			fluid_synth_pitch_bend(bt_synth, btChannel, btNewPitchBend);

			bt_me->consoleNoteOnEvent(btNewNoteNumber, btVelocity, btChannel);
			bt_me->consolePitchBendEvent(btNewNoteNumber, btChannel, btNewPitchBend);

			lastEventNoteOn = false;
		} else if (lastEventNoteOff == true){
			if (btParam2 == 0x40) {
				btPitchBend = 0x2000;
				btChannel = 0;
			} else if (btParam2 == 0x50) {
				btPitchBend = 0x2800;
				btChannel = 1;
			}

			btNoteNumberIn24 = get24NoteNumber(btNoteNumber, btPitchBend);
			if (scaleOn(0) == true) {
				btNoteNumberIn24 = quantizeToScale(btNoteNumberIn24, 0);
			}

			btNewPitchBend = getPitchBend(btNoteNumberIn24, 0); //changes pitch bend according to frequency table
			btNewNoteNumber = get12NoteNumber(btNoteNumberIn24);

#ifndef mini6410
			if (recordingOn() == true && isResonate == false) {
				writeNoteOff(btNewNoteNumber, btVelocity, 0);
			}
#endif
			fluid_synth_noteoff(bt_synth, btChannel, btNewNoteNumber);
			bt_me->consoleNoteOffEvent(btNewNoteNumber, btChannel);

			lastEventNoteOff = false;
		} else  { //if 0xE message is neither after note on nor after note off, it is a vibrato pitchbend
			btVibrato = btParam1 | (btParam2 << 8);
			btVibrato = btVibrato / 2;

			if (btPitchBend == 0x2000){
				//fluid_synth_pitch_bend(bt_synth, 0, btVibrato);
				fluid_synth_channel_pressure(bt_synth , 0 , btVibrato);
				bt_me->consolePitchBendEvent(btNewNoteNumber, 0, btVibrato);
			} else if (btPitchBend == 0x2800){
				btVibrato += 0x800;
				fluid_synth_pitch_bend(bt_synth, 1, btVibrato);
				bt_me->consolePitchBendEvent(btNewNoteNumber, 1, btVibrato);
			}
		}
	} else if(bt_message == 0xB) { //0xB = Control Change
		//0x40 = Synth Pedal
		if (btParam1 == 0x40) {
			bt_me->consoleWriteStatus("Control Message (Synth Pedal)");
			fluid_synth_cc(bt_synth, bt_channel, btParam1, btParam2);
		} else if (btParam1 == 0x78){
			tmpNum.setNum(bt_channel);
			if (bt_channel == 0){
				bt_me->consoleWriteStatus("Staccato");
			}
			fluid_synth_cc(bt_synth, bt_channel, btParam1, 0);
		} else if (btParam1 == 0x07 && bt_channel == 0x04) {
			tmpNum.setNum(btParam2);
			bt_me->consoleWriteStatus("Volume Changed to " + tmpNum);

			for (int x = 0; x < 4; x++){
				fluid_synth_cc(bt_synth, x, btParam1, btParam2);
			}
			bt_me->volumeSlider->setValue(btParam2 / 12);
		}
	}//vibrato is not done this way any more
	/* else if (bt_message == 0xF) {
	//Vibrato Message
	if (btStatus == 0xF0) {
	unsigned int accel_z = (btParam1 | btParam2 << 8);
	accel_z = accel_z / 2;
	btVibValue = getVibratoValue();
	btInputVoltage=((double)accel_z*3.3)/1024;
	btDelta_f = DetectVibrato(btInputVoltage);

	unsigned int vibratoPitch = btNewPitchBend+(btDelta_f*(50*btVibValue));
	if (vibratoPitch > 16383){
	vibratoPitch = 16383;
	} else if (vibratoPitch < 0){
	vibratoPitch = 0;
	}

	if (abs(btDelta_f)>0){
	#ifndef mini6410
	bt_me->vibratoLbl->setText("Vibrato ON");
	#endif
	bt_me->consolePitchBendEvent(btNewNoteNumber, btChannel, vibratoPitch);
	fluid_synth_pitch_bend(bt_synth, btChannel, vibratoPitch);
	} else {
	#ifndef mini6410
	bt_me->vibratoLbl->setText("Vibrato OFF");
	#endif
	}
	} */else if (btStatus == 0xF1) {
		cout << "Command Number: " << btParam1 << "\n\n-----VALUE STATE-----\n\n";
	} else if (btStatus == 0xF2) {
		cout << "Command Value: " << btParam1 << "\n";
	} else if (btStatus == 0xF3) {
		if (btParam1 == 0){
			cout << "\n\n-----UI STATE-----\n\n";
		} else if (btParam1 == 1){
			cout << "\n\n-----PLAY STATE-----\n\n";
		}
	} else if (btStatus == 0xF4){
#ifndef mini6410
		bt_me->btComBox->setChecked(true);
#endif
	} else if (btStatus == 0xF5) {
		tmpNum.setNum(btParam1);

		if (btParam2 == 0){
			bt_me->consoleWriteStatus("Start Thresh: " + tmpNum);
			bt_me->startThreshSpinBox->setValue(btParam1);
		} else if (btParam2 == 1){
			bt_me->consoleWriteStatus("Return Thresh: " + tmpNum);
			bt_me->returnThreshSpinBox->setValue(btParam1);
		} else if (btParam2 == 2){
			bt_me->consoleWriteStatus("Time Between Strums: " + tmpNum);
			bt_me->strumTimingSpinBox->setValue(btParam1);
		} else if (btParam2 == 3){
			bt_me->consoleWriteStatus("Fret Noise Margin: " + tmpNum);
			bt_me->fretNoiseMarginSpinBox->setValue(btParam1);
		} else if (btParam2 == 4){
			bt_me->consoleWriteStatus("Auto-Cal Interval: " + tmpNum);
			bt_me->autoCalibSpinBox->setValue(btParam1);
		} else if (btParam2 == 5){
			bt_me->consoleWriteStatus("Tapping Volume: " + tmpNum);
			bt_me->tappingVolumeSpinBox->setValue(btParam1);
		} else if (btParam2 == 6){
			bt_me->consoleWriteStatus("Tapping Debounce #: " + tmpNum);
			bt_me->tappingDebounceNumSpinBox->setValue(btParam1);
		} else if (btParam2 == 7){
			bt_me->consoleWriteStatus("Vibrato Sample Interval: " + tmpNum);
			bt_me->vibSampleSpinBox->setValue(btParam1);
		} else {
			bt_me->consoleWriteStatus("WTF");
		}
	} else if (btStatus == 0xF6){
		bt_me->consoleWriteStatus("No Settings Saved");
	}
}
}

/***************************************************************\
* Name: findBtDevices()                                         *
* Parameters: N/A						*
* Description: This function will call the function that        *
* enumerates Bluetooth devices and places their name in a       *
* drop down menu. This allows it to be called from the GUI.     *
\***************************************************************/
void MainWindowImpl::findBtDevices(){
	findBtLinuxDevices();
}

/***************************************************************\
* Name: findBtLinuxes()                                         *
* Parameters: N/A						*
* Description: This function will loop through all Bluetooth    *
* devices in range of the PC and place their name in a drop     *
* down menu for later use.                                      *
\***************************************************************/
void findBtLinuxDevices(){

	inquiry_info *ii = NULL;
	int max_rsp, num_rsp;
	int dev_id, sock, len, flags;
	int i;
	char addr[19] = { 0 };
	char name[248] = { 0 };
	QString btLinString;

	bt_me = getWindowPointer();

	bt_me->btDevList->clear();

	dev_id = hci_get_route(NULL);
	sock = hci_open_dev( dev_id );
	if (dev_id < 0 || sock < 0) {
		perror("opening socket");
		exit(1);
	}

	len  = 8;
	max_rsp = 255;
	flags = IREQ_CACHE_FLUSH;
	ii = (inquiry_info*)malloc(max_rsp * sizeof(inquiry_info));

	num_rsp = hci_inquiry(dev_id, len, max_rsp, NULL, &ii, flags);

	if( num_rsp < 0 ) perror("hci_inquiry");

	for (i = 0; i < num_rsp; i++) {
		ba2str(&(ii+i)->bdaddr, addr);
		memset(name, 0, sizeof(name));
		if (hci_read_remote_name(sock, &(ii+i)->bdaddr, sizeof(name),name, 0) < 0){
			strcpy(name, "[unknown]");
		}
		btLinString = QString::fromAscii(name, strlen(name));
		bt_me->btDevList->addItem(btLinString);
	}

	free( ii );
	close( sock );
}

/***************************************************************\
* Name: btLinuxNameToAddr(QString)                              *
* Parameters: QString btDevName - device name to find address of*
* Description: This function accepts the name of a device in a  *
* QString. It loops through each device, and gets the name and  *
* address of each one. It them compares the device names, and if*
* there is a match, the address is saved.                       *
\***************************************************************/
int btLinuxNameToAddr(QString btDevName){
	inquiry_info *ii = NULL;
	int max_rsp, num_rsp;
	int dev_id, sock, len, flags;
	int i;
	char addr[19] = { 0 };
	char name[248] = { 0 };
	QString btLinString;
	int compRet;
	bool deviceFound = false;

	bt_me = getWindowPointer();

	dev_id = hci_get_route(NULL);
	sock = hci_open_dev( dev_id );
	if (dev_id < 0 || sock < 0) {
		perror("opening socket");
		exit(1);
	}

	len  = 8;
	max_rsp = 255;
	flags = IREQ_CACHE_FLUSH;
	ii = (inquiry_info*)malloc(max_rsp * sizeof(inquiry_info));

	num_rsp = hci_inquiry(dev_id, len, max_rsp, NULL, &ii, flags);

	if( num_rsp < 0 ) perror("hci_inquiry");

	for (i = 0; i < num_rsp; i++) {
		ba2str(&(ii+i)->bdaddr, addr);
		memset(name, 0, sizeof(name));
		if (hci_read_remote_name(sock, &(ii+i)->bdaddr, sizeof(name),name, 0) < 0){
			strcpy(name, "[unknown]");
		}
		btLinString = QString::fromAscii(name, strlen(name));
		compRet = QString::compare(btLinString, btDevName);
		if (compRet == 0){
			cout << "Device found!\n";
			strcpy(deviceAddr, addr);
			deviceFound = true;
			break;
		}

	}

	free( ii );
	close( sock );

	if (deviceFound == true){
		return 1;
	} else {
		return 0;
	}
}

#ifdef bt_mini
void MainWindowImpl::connectToLinBt(){
	QString tmpDevName = btDevList->currentText();
	int retVal;

	retVal = btLinuxNameToAddr(tmpDevName);
	if (retVal == 1){
		cout << "Address: " << deviceAddr << "\n";
		sleep(1);
		connectToLinuxBt(deviceAddr);
	} else {
		cout << "Device not found.\n";
	}
}
#else
/***************************************************************\
* Name: connectToBtDevice(QString)							    *
* Parameters: QString devName - the device name in a string		*
* Description: After a list of Bluetooth devices has been put	*
* into the drop down menu the user is able to select one. When  *
* they do this function is called and passed the name in a		*
* QString variable. It then passes it to a function that gets	*
* the corresponding address to that name, and attempts to		*
* connect to the device.										*
\***************************************************************/
void MainWindowImpl::connectToBtDevice(QString devName) {
	int retVal;

	retVal = btLinuxNameToAddr(devName);
	if (retVal == 1){
		cout << "Address: " << deviceAddr << "\n";
		sleep(1);
		connectToLinuxBt(deviceAddr);
	} else {
		cout << "Device not found.\n";
	}
}
#endif

#elif defined bt_mac

fluid_synth_t* macSynth;

void MainWindowImpl::disconnectBt(){
	QString devName = macBtDevList->currentText();
	//obj-c function
	mac_disconnectFromBtDevice(devName);
}

void MainWindowImpl::findBtDevices(){
	//obj-c function
	mac_findBtDevices();
}

void MainWindowImpl::connectToBtDevice(QString myDevice){
	//obj-c function
	mac_connectToBtDevice(myDevice);
}

void processMacBt(unsigned char macBtStatus, unsigned char macBtParam1, unsigned char macBtParam2, int sPos){
	unsigned char macMessage = (macBtStatus>>4) & 0x0F;
	unsigned char macChannel = macBtStatus & 0x0F;

	bt_me = getWindowPointer();

	if (bt_me->isConcertMode() == true){
		macSynth = getConcertSynth(sPos);
	} else {
		macSynth = getActiveSynth();
	}

	if (macMessage == 0x9) { //0x9 = Note On
		btNoteNumber[sPos] = macBtParam1;
		btVelocity[sPos] = macBtParam2;
		if (macChannel == 2){
			isResonate[sPos] = TRUE;
		} else {
			isResonate[sPos] = FALSE;
		}
		lastEventNoteOn = true;
	} else if (macMessage == 0x8) { //0x8 = Note Off
		btNoteNumber[sPos] = macBtParam1;
		btVelocity[sPos] = macBtParam2;
		if (macChannel == 2){
			isResonate[sPos] = TRUE;
		} else {
			isResonate[sPos] = FALSE;
		}

		lastEventNoteOff = true;
	} else if(macMessage == 0xE) { //0xE = Pitch Bend
		if (lastEventNoteOn == true){
			//Bluetooth uses NRPN Values for PitchBend to be compatible with synth chip.
			if (macBtParam2 == 0x40) {
				btPitchBend[sPos] = 0x2000;
				btChannel[sPos] = 0;
			} else if (macBtParam2 == 0x50) {
				btPitchBend[sPos] = 0x2800;
				btChannel[sPos] = 1;
			}

			btNoteNumberIn24[sPos] = get24NoteNumber(btNoteNumber[sPos], btPitchBend[sPos]);
			if (scaleOn(sPos) == true) {
				btNoteNumberIn24[sPos] = quantizeToScale(btNoteNumberIn24[sPos], sPos);
			}

			btNewPitchBend[sPos] = getPitchBend(btNoteNumberIn24[sPos], sPos); //changes pitch bend according to frequency table
			btNewNoteNumber[sPos] = get12NoteNumber(btNoteNumberIn24[sPos]);

			if (recordingOn() == true && isResonate[sPos] == false) {
				writeNoteOn(btNewNoteNumber[sPos], btVelocity[sPos], sPos);
				writePitchBend(btNewPitchBend[sPos],sPos);
			}

			//0x2800 is the code for quarter tones coming from the pic
			//send quartertones to the channel one and other tones to channel 0
			fluid_synth_noteon(macSynth, btChannel[sPos], btNewNoteNumber[sPos], btVelocity[sPos]);
			fluid_synth_pitch_bend(macSynth, btChannel[sPos], btNewPitchBend[sPos]);

			bt_me->consoleNoteOnEvent(btNewNoteNumber[sPos], btVelocity[sPos], btChannel[sPos]);
			bt_me->consolePitchBendEvent(btNewNoteNumber[sPos], btChannel[sPos], btNewPitchBend[sPos]);

			lastEventNoteOn = false;
		} else if (lastEventNoteOff == true){
			if (macBtParam2 == 0x40) {
				btPitchBend[sPos] = 0x2000;
				btChannel[sPos] = 0;
			} else if (macBtParam2 == 0x50) {
				btPitchBend[sPos] = 0x2800;
				btChannel[sPos] = 1;
			}

			btNoteNumberIn24[sPos] = get24NoteNumber(btNoteNumber[sPos], btPitchBend[sPos]);
			if (scaleOn(sPos) == true) {
				btNoteNumberIn24[sPos] = quantizeToScale(btNoteNumberIn24[sPos], sPos);
			}

			btNewPitchBend[sPos] = getPitchBend(btNoteNumberIn24[sPos], sPos); //changes pitch bend according to frequency table
			btNewNoteNumber[sPos] = get12NoteNumber(btNoteNumberIn24[sPos]);

			if (recordingOn() == true && isResonate[sPos] == false) {
				writeNoteOff(btNewNoteNumber[sPos], btVelocity[sPos], sPos);
			}

			fluid_synth_noteoff(macSynth, btChannel[sPos], btNewNoteNumber[sPos]);
			bt_me->consoleNoteOffEvent(btNewNoteNumber[sPos], btChannel[sPos]);

			lastEventNoteOff = false;
		} else  {
			unsigned int macBtVibrato = macBtParam1 | (macBtParam2 << 8);
			macBtVibrato = macBtVibrato / 2;

			if (btPitchBend[sPos] == 0x2000){
				fluid_synth_pitch_bend(macSynth, 0, macBtVibrato);
				bt_me->consolePitchBendEvent(btNewNoteNumber[sPos], 0, macBtVibrato);
			} else if (btPitchBend[sPos] == 0x2800){
				macBtVibrato += 0x800;
				fluid_synth_pitch_bend(macSynth, 1, macBtVibrato);
				bt_me->consolePitchBendEvent(btNewNoteNumber[sPos], 1, macBtVibrato);
			}
		}
	} else if(macMessage == 0xB) { //0xB = Control Change
		//0x40 = Synth Pedal
		if (macBtParam1 == 0x40) {
			bt_me->consoleWriteStatus("Control Message (Synth Pedal)");
			fluid_synth_cc(macSynth, macChannel, macBtParam1, macBtParam2);
		} else if (macBtParam1 == 0x78){
			tmpNum.setNum(macChannel);
			if (macChannel == 0){
				bt_me->consoleWriteStatus("Staccato");
			}
			fluid_synth_cc(macSynth, macChannel, macBtParam1, 0);
		} else if (macBtParam1 == 0x07 && macChannel == 0x04) {
			tmpNum.setNum(macBtParam2);
			bt_me->consoleWriteStatus("Volume Changed to " + tmpNum);

			for (int x = 0; x < 4; x++){
				fluid_synth_cc(macSynth, x, macBtParam1, macBtParam2);
			}
			bt_me->volumeSlider->setValue(macBtParam2 / 12);
		}
	} else {
		cout << "Unknown Message Received" << endl;
		cout << "0x" << hex << macBtStatus << endl;
		cout << "0x" << hex << macBtParam1 << endl;
		cout << "0x" << hex << macBtParam2 << endl;
	}
}

void MainWindowImpl::macConnectConcertDev(){
	QListWidgetItem *macBtItem = macConcertAvailable->currentItem();
	QString macBtStr = macBtItem->text();

	//obj-c function
	mac_connectToBtDevice(macBtStr);

	int macEtarNum = mac_getEtarNum(macBtStr);

	if (btMacConnected(macEtarNum) == true){
		macConcertAvailable->takeItem(macConcertAvailable->currentRow());
		macConcertConnected->addItem(macBtItem);

		instDevSelect->addItem(macBtStr);
		tuneDevSelect->addItem(macBtStr);
		setDevSelect->addItem(macBtStr);
		effDevSelect->addItem(macBtStr);
		tranDevSelect->addItem(macBtStr);
		volDevSelect->addItem(macBtStr);
		freqDevSelect->addItem(macBtStr);
		scalDevSelect->addItem(macBtStr);
		profDevSelect->addItem(macBtStr);
	}
}

void MainWindowImpl::macDisconnectConcertDev(){
	int tmpPos;
	QListWidgetItem *macBtItem = macConcertConnected->currentItem();
	QString macBtStr = macBtItem->text();

	int macEtarNum = mac_getEtarNum(macBtStr);

	//obj-c function
	mac_disconnectFromBtDevice(macBtStr);

	if (btMacConnected(macEtarNum) == false){
		macConcertConnected->takeItem(macConcertConnected->currentRow());
		macConcertAvailable->addItem(macBtItem);

		//Remove from device selection lists
		tmpPos = instDevSelect->findText(macBtStr);
		instDevSelect->removeItem(tmpPos);

		tmpPos = tuneDevSelect->findText(macBtStr);
		tuneDevSelect->removeItem(tmpPos);

		tmpPos = setDevSelect->findText(macBtStr);
		setDevSelect->removeItem(tmpPos);

		tmpPos = effDevSelect->findText(macBtStr);
		effDevSelect->removeItem(tmpPos);

		tmpPos = tranDevSelect->findText(macBtStr);
		tranDevSelect->removeItem(tmpPos);

		tmpPos = volDevSelect->findText(macBtStr);
		volDevSelect->removeItem(tmpPos);

		tmpPos = freqDevSelect->findText(macBtStr);
		freqDevSelect->removeItem(tmpPos);

		tmpPos = scalDevSelect->findText(macBtStr);
		scalDevSelect->removeItem(tmpPos);

		tmpPos = profDevSelect->findText(macBtStr);
		profDevSelect->removeItem(tmpPos);

		if (macConcertConnected->count() != 0){
			delVectorElement(macEtarNum);
		}
	}
}

#endif //bt_mac

#endif //bt_en

#ifndef bt_linux
/*****************************************************************************************\
* Global Functions																	   	  *
\*****************************************************************************************/
int numOfDevices(){
#ifdef windows
	return newSocket;
#elif defined macosx
	return mac_numOfDevices();
#endif
}

/***************************************************************\
* Name: int getEtarNum										    *
* Parameters: QString etarName									*
* Description: This function accepts the name of a Bluetooth	*
* device, and compares it to all known connected devices. If	*
* the names match, it returns its corresponding ID.				*
\***************************************************************/
int getEtarNum(QString etarName){
	int sCount = 0;

#ifdef bt_win
	for (sCount = 0; sCount <= newSocket; sCount++){
		if (etarName.compare(ss2[sCount].deviceName) == 0){
			break;
		}
	}
#elif defined bt_mac
	sCount = mac_getEtarNum(etarName);
#endif

	return sCount;
}

/***************************************************************\
* Name: void startConcertSynth								    *
* Parameters: int aNum - array position for synth				*
* Description: This function will create a new FluidSynth		*
* synthesizer instance to use in concert mode. A pointer to this*
* synthesizer is then placed in a fluid_synth_t* vector at the	*
* position defined by the parameter.							*
\***************************************************************/
void MainWindowImpl::startConcertSynth(int aNum){
	//set up dedicated synth and audio driver for concert mode
	bt_me = getWindowPointer();
#ifdef mini6410
	bt_synth = new_fluid_synth(settings);
	btDriver = new_fluid_audio_driver(settings, bt_synth);
#else
	bt_synth[aNum] = new_fluid_synth(settings);
	btDriver[aNum] = new_fluid_audio_driver(settings, bt_synth[aNum]);
#endif

	//load whatever soundfont you need
#ifdef windows

	fluid_synth_sfload(bt_synth[aNum], ".//soundfonts//TimGM6mb.sf2", 1);
#elif defined ubuntu_dev
	fluid_synth_sfload(bt_synth[aNum], "./soundfonts/TimGM6mb.sf2", 1);
#elif defined ubuntu
#ifdef freeVersion
	fluid_synth_sfload(bt_synth[aNum], "/usr/share/vTar Lite/Data/soundfonts/TimGM6mb.sf2", 1);
#else
	fluid_synth_sfload(bt_synth[aNum], "/usr/share/vTar/Data/soundfonts/TimGM6mb.sf2", 1);
#endif
#elif defined macosx
#ifdef freeVersion
	fluid_synth_sfload(bt_synth[aNum], "vTar Lite.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
#else
	fluid_synth_sfload(bt_synth[aNum], "eTarApp.app/Contents/Resources/soundfonts/TimGM6mb.sf2", 1);
	//fluid_synth_sfload(bt_synth[aNum], "../Resources/soundfonts/TimGM6mb.sf2", 1);
#endif
#else
	fluid_synth_sfload(bt_synth, "/home/balute/soundfonts/TimGM6mb.sf2", 1);
#endif

	//Sustain OFF
	sustain(on, aNum);
	sustain(on, aNum);

	tmpNum.setNum(aNum);
	consoleWriteStatus("Concert synthesizer " + tmpNum + " successfully set up");
}

/***************************************************************\
* Name: void endConcertSynth								    *
* Parameters: int aNum - array position							*
* Description: This function will end the FluidSynth synthesizer*
* instance pointed to by the fluid_synth_t* vector at position  *
* aNum.															*
\***************************************************************/
void MainWindowImpl::endConcertSynth(int aNum){
	bt_me = getWindowPointer();
#ifdef mini6410
	delete_fluid_audio_driver(btDriver);
	delete_fluid_synth(bt_synth);
#else
	delete_fluid_audio_driver(btDriver[aNum]);
	delete_fluid_synth(bt_synth[aNum]);
#endif
	tmpNum.setNum(aNum);
	consoleWriteStatus("Concert synthesizer " + tmpNum + " successfully closed");
}

/***************************************************************\
* Name: fluid_synth_t* getConcertSynth						    *
* Parameters: int etarNum - device number to get synth for		*
* Description: This function will return a pointer to the fluid	*
* synth instance pointed to by the vector at position etarNum	*
\***************************************************************/
fluid_synth_t* getConcertSynth(int etarNum){
	if (etarNum == 0){
		return getActiveSynth();
	} else {
#ifdef mini6410
		return bt_synth;
#else
		return bt_synth[etarNum];
#endif
	}
}


/*****************************************************************************************\
* Vector Functions																	   	  *
\*****************************************************************************************/
/***************************************************************\
* Name:void newBtVectorElement								    *
* Parameters: N/A												*
* Description: This function will resize all vectors used in	*
* bluetooth.cpp to be 1 element larger. If the vector needs a	*
* default value, that value is passed to it though append().	*
\***************************************************************/
void newBtVectorElement(){
	bt_synth.resize(bt_synth.size() + 1);
	btDriver.resize(btDriver.size() + 1);

	btNewNoteNumber.resize(btNewNoteNumber.size() + 1);
	btChannel.resize(btChannel.size() + 1);
	btNoteNumber.resize(btNoteNumber.size() + 1);
	btVelocity.resize(btVelocity.size() + 1);
	btNewPitchBend.append(8192);
	btNoteNumberIn24.resize(btNoteNumberIn24.size() + 1);
	btLastStrummedNote.resize(btLastStrummedNote.size() + 1);
	btPitchBend.resize(btPitchBend.size() + 1);

	btConnect.append(false);
	bRemoteDeviceFound.append(false);
	isResonate.append(false);

#ifdef bt_win
	ss2.resize(ss2.size() + 1);
	bt_thread.resize(bt_thread.size() + 1);
	btSocket.resize(btSocket.size() + 1);
#endif
}

/***************************************************************\
* Name: void delBtVectorElement								    *
* Parameters: int vPos - vector position						*
* Description: This function will remove the element at position*
* vPos in all vectors used by bluetooth.cpp						*
\***************************************************************/
void delBtVectorElement(int vPos){
	bt_synth.remove(vPos);
	btDriver.remove(vPos);

	btNewNoteNumber.remove(vPos);
	btChannel.remove(vPos);
	btNoteNumber.remove(vPos);
	btVelocity.remove(vPos);
	btNewPitchBend.remove(vPos);
	btNoteNumberIn24.remove(vPos);
	btLastStrummedNote.remove(vPos);
	btPitchBend.remove(vPos);

	btConnect.remove(vPos);
	bRemoteDeviceFound.remove(vPos);
	isResonate.remove(vPos);
#ifdef bt_win
	bt_thread.remove(vPos);
	ss2.remove(vPos);
	btSocket.remove(vPos);
#endif
}

/***************************************************************\
* Name:	void delBtVector									    *
* Parameters: N/A												*
* Description: This function will clear all vectors used in		*
* bluetooth.cpp and release all memory used by them.			*
\***************************************************************/

void delBtVector(){
	bt_synth.clear();
	btDriver.clear();

	btNewNoteNumber.clear();
	btChannel.clear();
	btNoteNumber.clear();
	btVelocity.clear();
	btNewPitchBend.clear();
	btNoteNumberIn24.clear();
	btLastStrummedNote.clear();
	btPitchBend.clear();

	btConnect.clear();
	bRemoteDeviceFound.clear();
	isResonate.clear();
#ifdef bt_win
	bt_thread.clear();
	ss2.clear();
	btSocket.clear();
#endif
}
#endif





