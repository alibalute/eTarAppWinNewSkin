#include "StdAfx.h"
#include "virtual.h"
#include "mainwindowimpl.h"
#include "metronome.h"

/****************************************************************************************\
* Virtual Metronome Variables			  												 *
\****************************************************************************************/
bool isMetroOpen = false;
bool virMetroOn = false;
MainWindowImpl *virMetroMe;

/****************************************************************************************\
* Virtual Metronome Functions			  												 *
\****************************************************************************************/
/***************************************************************\
* Name: void setMetroFlag(bool)									*
* Parameters: bool mFlag - indicating metronome status			*
* Description: This function is used to set the status of the	*
* metronome. True for on and false for off.						*
\***************************************************************/
void setMetroFlag(bool mFlag){
    virMetroOn = mFlag;
}

/***************************************************************\
* Name: void virMetronomeOpen()									*
* Parameters: N/A												*
* Description: When the user presses the "More.." button for the*
* metronome, this function is called. It opens the window		*
* instance of MainWindowImpl with the stacked widget set to the	*
* metronome page.												*
\***************************************************************/
void Virtual::virMetronomeOpen(){
    if (isMetroOpen == false){
        isMetroOpen = true;
        virMetroMe = getWindowPointer();
        virMetroMe->stackedWidget->setCurrentIndex(6);
        virMetroMe->metroMainRtn->setVisible(false);
        virMetroMe->returnBtn->setText("Close");
        virMetroMe->show();
    } else {
#ifdef withConsole
        cout << "Metronome already open.\n";
#endif
    }
}

/***************************************************************\
* Name: void virMetroClose()									*
* Parameters: N/A												*
* Description: This function is called to hide the metronome	*
* "More.." window. It checks if it is open, and hides it if so. *
\***************************************************************/
void virMetroClose(){
    virMetroMe = getWindowPointer();
    if (isMetroOpen == true){
#ifdef withConsole
        cout << "Metro closed.\n";
#endif
        isMetroOpen = false;
        virMetroMe->hide();
    }
}

/***************************************************************\
* Name: void virMetroToggle()									*
* Parameters: N/A												*
* Description: When the user presses the toggle button for the	*
* metronome, this function is called. It toggles the metronome	*
* flag, then depending on if its true or false, calls either	*
* "startMetroPressed()" or "stopMetroPressed()" and reflects	*
* this on the GUI.												*
\***************************************************************/
void Virtual::virMetroToggle(){
    virMetroOn = !virMetroOn;
    virMetroMe = getWindowPointer();

    if (virMetroOn == true){
#ifdef withConsole
        cout << "Metronome on.\n";
#endif
        virMetroMe->startMetroPressed();
        Virtual::virMetroToggleBtn->setText("Off");
    } else {
#ifdef withConsole
        cout << "Metronome off.\n";
#endif
        virMetroMe->stopMetroPressed();
        Virtual::virMetroToggleBtn->setText("On");
    }
}

/***************************************************************\
* Name: void virMetroTempo(int)									*
* Parameters: int virTempo - tempo value						*
* Description: When the user changes the tempo from the Virtual	*
* GUI, this function is called. It passes the value to the tempo*
* spinbox on the other window so they are synced, then passes	*
* the tempo value to the function that actually changes the		*
* metronome tempo.												*
\***************************************************************/
void Virtual::virMetroTempo(int virTempo){
    virMetroMe = getWindowPointer();
    virMetroMe->tempoBox->setValue(virTempo);
    virMetroMe->tempoChanged(virTempo);
}

/***************************************************************\
* Name: void virMetroBeats(int)									*
* Parameters: int virBeats - beats value						*
* Description: When the user changes the beats from the Virtual	*
* GUI, this function is called. It passes the value to the beats*
* spinbox on the other window so they are synced, then passes	*
* the beats value to the function that actually changes the		*
* metronome beats value.										*
\***************************************************************/
void Virtual::virMetroBeats(int virBeats){
    virMetroMe = getWindowPointer();
    virMetroMe->beatsBox->setValue(virBeats);
    virMetroMe->beatChanged(virBeats);
}
