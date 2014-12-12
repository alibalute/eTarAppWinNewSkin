#include "StdAfx.h"
#include "virtual.h"
#include "mainwindowimpl.h"
#include "tuning.h"
/*****************************************************************************************\
 * Virtual Tuning Variables 														   	  *
\*****************************************************************************************/
bool isTuningOpen = false;
MainWindowImpl* virTuneMe;

/*****************************************************************************************\
 * Virtual Tuning Functions															   	  *
\*****************************************************************************************/
void Virtual::virPresetSelected(int presetIndex){
    virTuneMe = getWindowPointer();
    virTuneMe->tuningList->setCurrentIndex(presetIndex);
    virTuneMe->tuningSelected(presetIndex);
}

/***************************************************************\
* Name: void virTuningOpen()									*
* Parameters: N/A												*
* Description: This function will check if the tuning screen	*
* is open, and if it is not, it will open it. It sets a flag	*
* to indicate that it is open, changes the stacked widget to the*
* tuning page and opens the window.								*
\***************************************************************/
void Virtual::virTuningOpen(){
    if (isTuningOpen == false){
        isTuningOpen = true;
        virTuneMe = getWindowPointer();
        virTuneMe->stackedWidget->setCurrentIndex(2);
        virTuneMe->show();
    } else {
#ifdef withConsole
        cout << "Tuning already open.\n";
#endif
    }
}

/***************************************************************\
* Name: void virTuningClose()									*
* Parameters: N/A												*
* Description: This function will check if the tuning window is	*
* open, and if it is, it will close it. It sets the flag to		*
* indicate that is was closed and then closes it.				*
\***************************************************************/
void virTuningClose(){
    virTuneMe = getWindowPointer();
    if(isTuningOpen == true){
#ifdef withConsole
        cout << "Tuning closed.\n";
#endif
        isTuningOpen = false;
        virTuneMe->hide();
    }
}
