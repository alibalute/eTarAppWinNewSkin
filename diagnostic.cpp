#include "StdAfx.h"
#include "mainwindowimpl.h"
#include "winmm.h"
#include "bluetooth.h"

#ifdef windows
/****************************************************************************************\
* Diagnostic Functions									     							*
\****************************************************************************************/	
/***************************************************************\
* Name: openDiagnosticTool										*
* Parameters: N/A												*
* Description: Changes the index of the stacked widget to the	*
* diagnostic tool page											*
\***************************************************************/
void MainWindowImpl::openDiagnosticTool(){
	stackedWidget->setCurrentIndex(23);
}

/***************************************************************\
* Name: startDiagnosis					    					*
* Parameters: N/A												*
* Description: This will run the diagnostic test. First it		*
* resets the diagnosis GUI. Then it tests the USB connection.	*
* If a USB device is connected successfully it will run the rest*
* of the test over USB. If it cannot connect to USB it will try *
* to connect to the BlueTooth device selected in the drop-down	*
* menu. Once a connection is established the rest of the		*
* diagnosis is run. It checks the ADC values of both strings and*
* strum bars, the accelerometer ADC value, if VCC is acceptable	*
* and sends a series of notes to test the audio amps and synth	*
* chip.															*
\***************************************************************/
void MainWindowImpl::startDiagnosis(){
	QString btDev;

	//Reset GUI
	usbConBox->setChecked(false);
	usbComBox->setChecked(false);
	btConBox->setChecked(false);
	btComBox->setChecked(false);
	fret1Box->setChecked(false);
	fret2Box->setChecked(false);
	fret3Box->setChecked(false);
	fret4Box->setChecked(false);
	strum1Box->setChecked(false);
	strum2Box->setChecked(false);
	strum3Box->setChecked(false);
	strum4Box->setChecked(false);
	noteBox->setChecked(false);
	vibBox->setChecked(false);
	vccBox->setChecked(false);

	//USB Connection
	cout << "Testing USB Connection..." << endl;
	midiInDevSelect(0);

	if (midiInConnected() == true){
		midiOutDevSelect(0);

		if (midiOutConnected() == true){
			usbConBox->setChecked(true);
			cout << "OK." << endl;
			Sleep(100);

			//USB Communication
			cout << "Testing USB Communication...";
			for (int x = 0; x < 10; x ++){
				sendWinmmData(0xAD, 0x00);
				Sleep(100);

				if (usbComBox->isChecked() == true){
					cout << "OK." << endl;
					break;
				}
			}

			if (usbComBox->isChecked() == false){
				cout << "Failed." << endl;
			}
		} else {
			cout << "Failed." << endl;
		}
	} else {
		cout << "Failed." << endl;
	}

	Sleep(1000);

	//Bluetooth Connection
	cout << "Testing BlueTooth connection..." << endl;
	btDev = diagList->currentText();
	connectToBtDevice(btDev);

	if (btConnected(0) == true){
		btConBox->setChecked(true);
		cout << "OK." << endl;
		Sleep(100);
		
		//BlueTooth Communication
		cout << "Testing BlueTooth communication...";
		sendBtData(0x29, 0x00, 0);
		Sleep(500);

		if (btComBox->isChecked() == true){
			cout << "OK." << endl;
		} else {
			cout << "Failed." << endl;
		}
	} else {
		cout << "Failed." << endl;
	}

	//String 1 ADC Value
	cout << "Testing String 1 ADC Value..." << endl;
	sendMessageToEtar(0xA2, 0x1E, 0, 0);
	Sleep(500);
	if (fret1Box->isChecked() == true){
		cout << "OK." << endl;
	} else {
		cout << "Failed." << endl;
	}

	//String 2 ADC Value
	cout << "Testing String 2 ADC Value..." << endl;
	sendMessageToEtar(0xA3, 0x1F, 0, 0);
	Sleep(500);
	if (fret2Box->isChecked() == true){
		cout << "OK." << endl;
	} else {
		cout << "Failed." << endl;
	}

	//String 3 ADC Value
	cout << "Testing String 3 ADC Value..." << endl;
	sendMessageToEtar(0xA4, 0x20, 0, 0);
	Sleep(500);
	if (fret3Box->isChecked() == true){
		cout << "OK." << endl;
	} else {
		cout << "Failed." << endl;
	}

	//String 4 ADC Value
	cout << "Testing String 4 ADC Value..." << endl;
	sendMessageToEtar(0xA5, 0x21, 0, 0);
	Sleep(500);
	if (fret4Box->isChecked() == true){
		cout << "OK." << endl;
	} else {
		cout << "Failed." << endl;
	}

	//Strum 1 ADC Value
	cout << "Testing Strum 1ADC Value..." << endl;
	sendMessageToEtar(0xA6, 0x22, 0, 0);
	Sleep(500);
	if (strum1Box->isChecked() == true){
		cout << "OK." << endl;
	} else {
		cout << "Failed." << endl;
	}

	//Strum 2 ADC Value
	cout << "Testing Strum 2 ADC Value..." << endl;
	sendMessageToEtar(0xA7, 0x23, 0, 0);
	Sleep(500);
	if (strum2Box->isChecked() == true){
		cout << "OK." << endl;
	} else {
		cout << "Failed." << endl;
	}

	//Strum 3 ADC Value
	cout << "Testing Strum 3 ADC Value..." << endl;
	sendMessageToEtar(0xA8, 0x24, 0, 0);
	Sleep(500);
	if (strum3Box->isChecked() == true){
		cout << "OK." << endl;
	} else {
		cout << "Failed." << endl;
	}

	//Strum 4 ADC Value
	cout << "Testing Strum 4 ADC Value..." << endl;
	sendMessageToEtar(0xA9, 0x25, 0, 0);
	Sleep(500);
	if (strum4Box->isChecked() == true){
		cout << "OK." << endl;
	} else {
		cout << "Failed." << endl;
	}

	//Accel ADC Value
	cout << "Testing Vibrato ADC Value.." << endl;
	sendMessageToEtar(0xAA, 0x26, 0, 0);
	Sleep(500);
	if (vibBox->isChecked() == true){
		cout << "OK." << endl;
	} else {
		cout << "Failed." << endl;
	}

	//VCC Test
	cout << "Testing VCC Value.." << endl;
	sendMessageToEtar(0xAB, 0x27, 0, 0);
	Sleep(500);

	//Note Test
	cout << "Starting Note Test..." << endl;
	sendMessageToEtar(0xAC, 0x28, 0, 0);
	Sleep(500);
	noteBox->setChecked(true);
	Sleep(3000);

	cout << "Diagnosis Complete" << endl;

	if (btConnected(0) == true){
		disconnectBt();
		cout << "BlueTooth Disconnected" << endl;
	} else if (midiInConnected() == true || midiOutConnected() == true){
		midiDisconnect();
		cout << "USB Disconnected" << endl;
    }
}
#endif
