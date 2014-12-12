#include "StdAfx.h"
#include "mainwindowimpl.h"
#include "bluetooth.h"

/****************************************************************************************\
* 	Debug Variables		  																*
\****************************************************************************************/		
bool tmpBtFlag = false;
int tmpBtCount = 0;

/****************************************************************************************\
* 	Debug Functions										     							*
\****************************************************************************************/	
//Requests Ratio Table From PIC Flash Memory
void MainWindowImpl::ratioFromMemory(){
	writeStatus("Ratio Table from Flash Memory");
	sendMessageToEtar(0x00, 0x22, 0, 0);
}

//Requests Ratio Table from PIC Array
void MainWindowImpl::ratioFromArray(){
	writeStatus("Ratio Table in current array");
	sendMessageToEtar(0x00, 0x23, 0, 0);
}

//Enters Fret Calibration Mode
void MainWindowImpl::enterCalibMode(){
	writeStatus("Entering Calibration Mode");
	sendMessageToEtar(0x00, 0x20, 0, 0);
}

//Enters Playing Mode
void MainWindowImpl::enterPlayMode(){
	writeStatus("Entering Play Mode");
	sendMessageToEtar(0x00, 0x21, 0, 0);
}

//Requests the current max ADC values
void MainWindowImpl::writeToFlash(){
	writeStatus("Stored Max Vals");
	sendMessageToEtar(0x00, 0x25, 0, 0);
}

//Requests a direct read of ADC values
void MainWindowImpl::readFlash(){
	writeStatus("Direct readADC Vals");
	sendMessageToEtar(0x00, 0x2A, 0, 0);
}

//Instructs PIC to write all current settings to flash
void MainWindowImpl::writePicSettings(){
	writeStatus("Writing Current Settings to Flash..");
	sendMessageToEtar(0xA0, 0x1C, 0, 0);
}	

//Requests the PIC to report all values saved in flash
void MainWindowImpl::readPicSettings(int eNum){
	writeStatus("Reading Settings in Flash..");
	sendMessageToEtar(0xA1, 0x1D, 0, eNum);
}	

/***************************************************************\
* Name: startBtTest()					    					*
* Parameters: N/A												*
* Description: This function actually configures a BlueTooth	*
* RN-42 Chip used on the PIC. It must be paired with the PC but *
* not connected to the app when called. It will look in the		*
* relevant drop down menu for the chosen device, establish a	*
* bluetooth connection to that device and send a series of		*
* commands to configure the name, service, page/inquiry windows	*
* and baud rate of the chip.									*
\***************************************************************/
void MainWindowImpl::startBtTest(){
#ifdef windows
	char configMode[3] = { '$', '$', '$' };
	char servClass[8] = { 'S', 'C', ',', '1', '1', '0', '1', '\n' };
	char pageWindow[8] = { 'S', 'J', ',', '0', '8', '0', '0', '\n' };
	char inquiryWindow[8] = { 'S', 'I', ',', '0', '8', '0', '0', '\n' };
	char baudRate[7] = { 'S', 'Z', ',', '1', '2', '8', '\n' };
	char devName[8] = { 'S', '-', ',', 'e', 'T', 'a', 'r', '\n' };
	char reset[4] = { 'R', ',', '1', '\n' };

	char recvMessage[6];
	int tmpRet;
	QString tmpErr;
	SOCKET configSocket;

	cout << "Beginning Bluetooth Config\n" << endl;

	QString configName = btConfigList->currentText();
	connectToBtDevice(configName);

	if (btConnected(0) == true){
		configSocket = getConfigSocket(0);

		//Enter Config Mode
		Sleep(10);
		tmpRet = send(configSocket, configMode, 3, 0);
		if (tmpRet == SOCKET_ERROR){
			tmpErr.setNum(WSAGetLastError());
			writeError("send() error = " + tmpErr);
		} else {
			writeStatus("Sent Config Mode");
		}

		tmpRet = recv(configSocket, recvMessage, 6, 0);
		if (tmpRet == SOCKET_ERROR){
			tmpErr.setNum(WSAGetLastError());
			writeError("recv() error = " + tmpErr);
		} else  {
			cout << recvMessage << endl;

			//Service Class SPP - "SC,1101"
			Sleep(10);
			tmpRet = send(configSocket, servClass, 8, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				writeError("send() error = " + tmpErr);
			} else {
				writeStatus("Sent Service Class Config");
			}

			tmpRet = recv(configSocket, recvMessage, 6, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				writeError("recv() error = " + tmpErr);
			} else {
				cout << recvMessage << endl;
			}

			//Page Window - "SJ,0800"
			Sleep(10);
			tmpRet = send(configSocket, pageWindow, 8, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				writeError("send() error = " + tmpErr);
			} else {
				writeStatus("Sent Page Window Config");
			}

			tmpRet = recv(configSocket, recvMessage, 6, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				writeError("recv() error = " + tmpErr);
			} else {
				cout << recvMessage << endl;
			}

			//Inquiry Window - "SI,0800"
			Sleep(10);
			tmpRet = send(configSocket, inquiryWindow, 8, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				writeError("send() error = " + tmpErr);
			} else {
				writeStatus("Sent Inquiry Window Config");
			}

			tmpRet = recv(configSocket, recvMessage, 6, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				writeError("recv() error = " + tmpErr);
			} else {
				cout << recvMessage << endl;
			}

			//Baud Rate - "SZ,128"
			Sleep(10);
			tmpRet = send(configSocket, baudRate, 7, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				writeError("send() error = " + tmpErr);
			} else {
				writeStatus("Sent Baud Rate Config");
			}

			tmpRet = recv(configSocket, recvMessage, 6, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				writeError("recv() error = " + tmpErr);
			} else {
				cout << recvMessage << endl;
			}

			//Device Name - "S-,eTar"
			Sleep(10);
			tmpRet = send(configSocket, devName, 8, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				writeError("send() error = " + tmpErr);
			} else {
				writeStatus("Sent Device Name Config");
			}

			tmpRet = recv(configSocket, recvMessage, 6, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				writeError("recv() error = " + tmpErr);
			} else {
				cout << recvMessage << endl;
			}

			//Reset - "R,1"
			Sleep(10);
			tmpRet = send(configSocket, reset, 4, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				writeError("send() error = " + tmpErr);
			} else {
				writeStatus("Reset Device Sent");
			}

			tmpRet = recv(configSocket, recvMessage, 6, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				writeError("recv() error = " + tmpErr);
			} else {
				cout << recvMessage << endl;
			}

			Sleep(10);
			disconnectBt();
		}
	}
#endif
}
