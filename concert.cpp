#include "StdAfx.h"
#include "mainwindowimpl.h"

#ifndef mini6410
bool concertModeFlag = false;

/***************************************************************\
* Name: void concertSoloSwitch()								*
* Parameters: N/A											    *
* Description: 													*
\***************************************************************/
void MainWindowImpl::concertSoloSwitch(){
    concertModeFlag = !concertModeFlag;

    if (concertModeFlag == true){
#ifdef windows
        stackedWidget->setCurrentIndex(14);
#elif defined macosx
        stackedWidget->setCurrentIndex(15);
#endif

        instDevLbl->setVisible(true);
        instDevSelect->setVisible(true);
        tuneDevLbl->setVisible(true);
        tuneDevSelect->setVisible(true);
        setDevLbl->setVisible(true);
        setDevSelect->setVisible(true);
        effDevLbl->setVisible(true);
        effDevSelect->setVisible(true);
        tranDevLbl->setVisible(true);
        tranDevSelect->setVisible(true);
        volDevLbl->setVisible(true);
        volDevSelect->setVisible(true);
        freqDevLbl->setVisible(true);
        freqDevSelect->setVisible(true);
        profDevLbl->setVisible(true);
        profDevSelect->setVisible(true);
		scalDevLbl->setVisible(true);
		scalDevSelect->setVisible(true);
    } else if (concertModeFlag == false) {
#ifdef windows
        stackedWidget->setCurrentIndex(12);
#elif defined macosx
        stackedWidget->setCurrentIndex(13);
#endif

        instDevLbl->setVisible(false);
        instDevSelect->setVisible(false);
        tuneDevLbl->setVisible(false);
        tuneDevSelect->setVisible(false);
        setDevLbl->setVisible(false);
        setDevSelect->setVisible(false);
        effDevLbl->setVisible(false);
        effDevSelect->setVisible(false);
        tranDevLbl->setVisible(false);
        tranDevSelect->setVisible(false);
        volDevLbl->setVisible(false);
        volDevSelect->setVisible(false);
        freqDevLbl->setVisible(false);
        freqDevSelect->setVisible(false);
        profDevLbl->setVisible(false);
        profDevSelect->setVisible(false);
		scalDevLbl->setVisible(false);
		scalDevSelect->setVisible(false);
    }
}
#endif //ifndef mini6410

/***************************************************************\
* Name: bool isConcertMode()									*
* Parameters: N/A											    *
* Description: 													*
\***************************************************************/
bool MainWindowImpl::isConcertMode(){
#ifndef mini6410
    return concertModeFlag;
#else
    return false;
#endif
}
