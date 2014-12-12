#include "StdAfx.h"
#include "mainwindowimpl.h"
#include "bluetooth.h"

bool tmpBtFlag = false;
int tmpBtCount = 0;

void MainWindowImpl::ratioFromMemory(){
	consoleWriteStatus("Ratio Table from Flash Memory");
	sendMessageToEtar(0x00, 0x22, 0, 0);
}

void MainWindowImpl::ratioFromArray(){
	consoleWriteStatus("Ratio Table in current array");
	sendMessageToEtar(0x00, 0x23, 0, 0);
}

void MainWindowImpl::enterCalibMode(){
	consoleWriteStatus("Entering Calibration Mode");
	sendMessageToEtar(0x00, 0x20, 0, 0);
}

void MainWindowImpl::enterPlayMode(){
	consoleWriteStatus("Entering Play Mode");
	sendMessageToEtar(0x00, 0x21, 0, 0);
}

void MainWindowImpl::writeToFlash(){
	consoleWriteStatus("Stored Max Vals");
	sendMessageToEtar(0x00, 0x25, 0, 0);
}

void MainWindowImpl::readFlash(){
	consoleWriteStatus("Direct readADC Vals");
	sendMessageToEtar(0x00, 0x2A, 0, 0);
}

void MainWindowImpl::writePicSettings(){
	consoleWriteStatus("Writing Current Settings to Flash..");
	sendMessageToEtar(0xA0, 0x1C, 0, 0);
}	

void MainWindowImpl::readPicSettings(int eNum){
	consoleWriteStatus("Reading Settings in Flash..");
	sendMessageToEtar(0xA1, 0x1D, 0, eNum);
}	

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
			consoleWriteError("send() error = " + tmpErr);
		} else {
			consoleWriteStatus("Sent Config Mode");
		}

		tmpRet = recv(configSocket, recvMessage, 6, 0);
		if (tmpRet == SOCKET_ERROR){
			tmpErr.setNum(WSAGetLastError());
			consoleWriteError("recv() error = " + tmpErr);
		} else  {
			cout << recvMessage << endl;

			//Service Class SPP - "SC,1101"
			Sleep(10);
			tmpRet = send(configSocket, servClass, 8, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				consoleWriteError("send() error = " + tmpErr);
			} else {
				consoleWriteStatus("Sent Service Class Config");
			}

			tmpRet = recv(configSocket, recvMessage, 6, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				consoleWriteError("recv() error = " + tmpErr);
			} else {
				cout << recvMessage << endl;
			}

			//Page Window - "SJ,0800"
			Sleep(10);
			tmpRet = send(configSocket, pageWindow, 8, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				consoleWriteError("send() error = " + tmpErr);
			} else {
				consoleWriteStatus("Sent Page Window Config");
			}

			tmpRet = recv(configSocket, recvMessage, 6, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				consoleWriteError("recv() error = " + tmpErr);
			} else {
				cout << recvMessage << endl;
			}

			//Inquiry Window - "SI,0800"
			Sleep(10);
			tmpRet = send(configSocket, inquiryWindow, 8, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				consoleWriteError("send() error = " + tmpErr);
			} else {
				consoleWriteStatus("Sent Inquiry Window Config");
			}

			tmpRet = recv(configSocket, recvMessage, 6, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				consoleWriteError("recv() error = " + tmpErr);
			} else {
				cout << recvMessage << endl;
			}

			//Baud Rate - "SZ,128"
			Sleep(10);
			tmpRet = send(configSocket, baudRate, 7, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				consoleWriteError("send() error = " + tmpErr);
			} else {
				consoleWriteStatus("Sent Baud Rate Config");
			}

			tmpRet = recv(configSocket, recvMessage, 6, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				consoleWriteError("recv() error = " + tmpErr);
			} else {
				cout << recvMessage << endl;
			}

			//Device Name - "S-,eTar"
			Sleep(10);
			tmpRet = send(configSocket, devName, 8, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				consoleWriteError("send() error = " + tmpErr);
			} else {
				consoleWriteStatus("Sent Device Name Config");
			}

			tmpRet = recv(configSocket, recvMessage, 6, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				consoleWriteError("recv() error = " + tmpErr);
			} else {
				cout << recvMessage << endl;
			}

			//Reset - "R,1"
			Sleep(10);
			tmpRet = send(configSocket, reset, 4, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				consoleWriteError("send() error = " + tmpErr);
			} else {
				consoleWriteStatus("Reset Device Sent");
			}

			tmpRet = recv(configSocket, recvMessage, 6, 0);
			if (tmpRet == SOCKET_ERROR){
				tmpErr.setNum(WSAGetLastError());
				consoleWriteError("recv() error = " + tmpErr);
			} else {
				cout << recvMessage << endl;
			}

			Sleep(10);
			disconnectBt();
		}
	}
#endif
}
