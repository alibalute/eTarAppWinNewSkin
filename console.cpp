#include "StdAfx.h"
#include "mainwindowimpl.h"

/****************************************************************************************\
* Console Variables										     							*
\****************************************************************************************/	
bool consoleOpen = false;

/****************************************************************************************\
* Console Functions										     							*
\****************************************************************************************/	
/***************************************************************\
* Name: consoleIconPressed				    					*
* Parameters: N/A												*
* Description: This function will open or close the windows		*
* console window. It toggles open and closed. When the console	*
* isnt open, messages are not written to it.					*
\***************************************************************/
void MainWindowImpl::consoleIconPressed(){
	consoleOpen = !consoleOpen;
#ifdef windows
	if (consoleOpen == true){
		ShowWindow( GetConsoleWindow(), SW_RESTORE);
		consoleBtn->setText("Close Console");
	} else {
		ShowWindow( GetConsoleWindow(), SW_HIDE);
		consoleBtn->setText("Open Console");
	}
#endif
}

//Note On Event - Accepts a note number, velocity and channel and formats a message for the console
void MainWindowImpl::consoleNoteOnEvent(unsigned int eNoteNum, unsigned int eVelocity, unsigned int eChannel){
        if (consoleOpen == true){
            cout << dec << "[Note On][" << ":" << ":" << "]: Channel " << eChannel << " | Note Number " << eNoteNum << " | Velocity " << eVelocity << endl;
	}
}

//Note Off Event - Accepts a note number and channel and formats a message for the console
void MainWindowImpl::consoleNoteOffEvent(unsigned int eNoteNum, unsigned int eChannel){
	if (consoleOpen == true){
        cout << dec <<  "[Note Off]: Channel " << eChannel << " | Note Number " << eNoteNum << endl;
	}
}

//Pitch Bend Event - Accepts a note number, channel and pitch bend value and formats a message for the console
void MainWindowImpl::consolePitchBendEvent(unsigned int eNoteNum, unsigned int eChannel, unsigned int ePitchBend){
	if (consoleOpen == true){
        cout << dec <<  "[P. Bend]:  Channel " << eChannel << " | Note Number " << eNoteNum << " | Pitch Bend " << ePitchBend << endl;
	}
}

//Write Status - Status is just a normal message informing the user of something
void MainWindowImpl::consoleWriteStatus(QString statusStr){
	if (consoleOpen == true){
		QByteArray tmpStr = statusStr.toLocal8Bit();
		char *tmpChar = tmpStr.data();
		cout << "[Status]: " << tmpChar << endl;
	}
}

//Write Warning - A warning is used when something isnt quite working right but not impacting performance
void MainWindowImpl::consoleWriteWarning(QString warnStr){
	if (consoleOpen == true){
		QByteArray tmpStr = warnStr.toLocal8Bit();
		char *tmpChar = tmpStr.data();
		cout << "[Warning]: " << tmpChar << endl;
	}
}

//Write Warning - An error is used when something is preventing the instrument from playing
void MainWindowImpl::consoleWriteError(QString errorStr){
	if (consoleOpen == true){
		QByteArray tmpStr = errorStr.toLocal8Bit();
		char *tmpChar = tmpStr.data();
		cout << "[Error]: " << tmpChar << endl;
	}
}
