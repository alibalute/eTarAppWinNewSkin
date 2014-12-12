#include "StdAfx.h"
#include "mainwindowimpl.h"
#ifdef virtualEtar
    #include "virtual.h"
#endif

MainWindowImpl *virMe;
/****************************************************************************************\
* Icon Functions																	     *
\****************************************************************************************/
/***************************************************************\
* Name: returnToMain()										    *
* Parameters: ---											    *
* Description: When the user presses a return button on the	    *
* GUI this function is called. It changes the current index of  *
* the stacked widget to the main screen.					    *
\***************************************************************/
void MainWindowImpl::returnToMain()
{
    MainWindowImpl::stackedWidget->setCurrentIndex(0);
}

/***************************************************************\
* Name: nextPageIconPressed()								    *
* Parameters: ---											    *
* Description: When the user presses the next page button on	*
* the main menu this function is called. It changes the current *
* index of the stacked widget to the next screen.			    *
\***************************************************************/
void MainWindowImpl::nextPageIconPressed(){
    MainWindowImpl::stackedWidget->setCurrentIndex(1);
}

/***************************************************************\
* Name: instrumentIconPressed()								    *
* Parameters: ---											    *
* Description: When the user presses the instrument button on   *
* the main menu this function is called. It changes the current *
* index of the stacked widget to the instrument screen.		    *
\***************************************************************/
void MainWindowImpl::instrumentIconPressed()
{
    MainWindowImpl::stackedWidget->setCurrentIndex(2);
}

/***************************************************************\
* Name: tuneIconPressed()								        *
* Parameters: ---											    *
* Description: When the user presses the tune button on			*
* the main menu this function is called. It changes the current *
* index of the stacked widget to the tuning screen.		        *
\***************************************************************/
void MainWindowImpl::tuneIconPressed()
{
    MainWindowImpl::stackedWidget->setCurrentIndex(3);
}

/***************************************************************\
* Name: scaleIconPressed()									    *
* Parameters: ---											    *
* Description: When the user presses the scale button on	    *
* the main menu this function is called. It changes the current *
* index of the stacked widget to the scale screen.   		    *
\***************************************************************/
void MainWindowImpl::scaleIconPressed()
{
    MainWindowImpl::stackedWidget->setCurrentIndex(4);
}

/***************************************************************\
* Name: transposeIconPressed()								    *
* Parameters: ---											    *
* Description: When the user presses the transpose button on    *
* the main menu this function is called. It changes the current *
* index of the stacked widget to the transpose screen.	        *
\***************************************************************/
void MainWindowImpl::transposeIconPressed()
{
    MainWindowImpl::stackedWidget->setCurrentIndex(5);
}

/***************************************************************\
* Name: freqIconPressed()								        *
* Parameters: ---											    *
* Description: When the user presses the frequency table button *
* on the main menu this function is called. It changes the      *
* current index of the stacked widget to the freq table screen.	*
\***************************************************************/
void MainWindowImpl::freqIconPressed()
{
    MainWindowImpl::stackedWidget->setCurrentIndex(6);
}

/***************************************************************\
* Name: toolsIconPressed()							    *
* Parameters: ---											    *
* Description: When the user presses the tools button on    *
* the main menu this function is called. It changes the current *
* index of the stacked widget to the tools screen.		    *
\***************************************************************/
void MainWindowImpl::toolsIconPressed()
{
#ifndef mini6410
    MainWindowImpl::stackedWidget->setCurrentIndex(7);
#else
    MainWindowImpl::stackedWidget->setCurrentIndex(15);
#endif
}

/***************************************************************\
* Name: returnToTools()											*
* Parameters: ---											    *
* Description: When the user presses the tools button on		*
* the Metronome/Player/Parser pages this function is called.	*
* It changes the current index of the stacked widget to the		*
* tools screen.													*
\***************************************************************/
void MainWindowImpl::returnToTools(){
#ifdef virtualEtar
    virMetroClose();
    virPlayerClose();
#elif defined mini6410
    MainWindowImpl::stackedWidget->setCurrentIndex(15);
#else
    MainWindowImpl::stackedWidget->setCurrentIndex(7);
#endif
}

/***************************************************************\
* Name: metronomeIconPressed()							        *
* Parameters: ---											    *
* Description: When the user presses the metronome button		*
* on the tools menu this function is called. It changes the     *
* current index of the stacked widget to the metronome screen.	*
\***************************************************************/
void MainWindowImpl::metronomeIconPressed(){
#ifndef mini6410
    MainWindowImpl::stackedWidget->setCurrentIndex(8);
#else
    MainWindowImpl::stackedWidget->setCurrentIndex(16);
#endif
}

/***************************************************************\
* Name: playerIconPressed()									    *
* Parameters: ---											    *
* Description: When the user presses the player button			*
* on the tools menu this function is called. It changes the     *
* current index of the stacked widget to the player screen.		*
\***************************************************************/
void MainWindowImpl::playerIconPressed(){
#ifndef mini6410
    MainWindowImpl::stackedWidget->setCurrentIndex(9);
#else
    MainWindowImpl::stackedWidget->setCurrentIndex(17);
#endif
}

/***************************************************************\
* Name: patternIconPressed()								    *
* Parameters: ---											    *
* Description: When the user presses the rhythm button on		*
* the tools menu this function is called. It changes the current*
* index of the stacked widget to the rhythm player screen.	    *
\***************************************************************/
void MainWindowImpl::patternIconPressed(){
    MainWindowImpl::stackedWidget->setCurrentIndex(10);
}

/***************************************************************\
* Name: recordIconPressed()								        *
* Parameters: ---											    *
* Description: When the user presses the record button on       *
* the main menu this function is called. It changes the current *
* index of the stacked widget to the record screen.		        *
\***************************************************************/
void MainWindowImpl::recordIconPressed()
{
    MainWindowImpl::stackedWidget->setCurrentIndex(11);
}

/***************************************************************\
* Name: connectIconPressed()								    *
* Parameters: ---											    *
* Description: When the user presses the connect button on      *
* the main menu this function is called. It changes the current *
* index of the stacked widget to the connect screen. Depending	*
* on if it is compiled with WinMM or LibUSB, a different connect*
* screen is used.
\***************************************************************/
void MainWindowImpl::connectIconPressed()
{
#ifndef mini6410
#ifdef windows
    if (isConcertMode() == false){
#ifdef winmm_lib
        MainWindowImpl::stackedWidget->setCurrentIndex(12);
#else
        MainWindowImpl::stackedWidget->setCurrentIndex(13);
#endif
    } else {
        MainWindowImpl::stackedWidget->setCurrentIndex(14);
    }
#else
    if (isConcertMode() == false){
        MainWindowImpl::stackedWidget->setCurrentIndex(12);
    } else {
        MainWindowImpl::stackedWidget->setCurrentIndex(14);
    }
#endif
#else
    MainWindowImpl::stackedWidget->setCurrentIndex(7);
#endif
}

#ifdef mini6410
void MainWindowImpl::usbConnectPage()
{
    MainWindowImpl::stackedWidget->setCurrentIndex(8);
}

void MainWindowImpl::btConnectPage()
{
    MainWindowImpl::stackedWidget->setCurrentIndex(9);
}
#endif

/***************************************************************\
* Name: settingsIconPressed()								    *
* Parameters: ---											    *
* Description: When the user presses the settings button on     *
* the main menu this function is called. It changes the current *
* index of the stacked widget to the settings screen.		    *
\***************************************************************/
void MainWindowImpl::settingsIconPressed()
{
#ifndef mini6410
    MainWindowImpl::stackedWidget->setCurrentIndex(16);
#else
    MainWindowImpl::stackedWidget->setCurrentIndex(10);
#endif
}

/***************************************************************\
* Name: returnToSettings()									    *
* Parameters: ---											    *
* Description:												    *
\***************************************************************/
void MainWindowImpl::returnToSettings(){
#ifndef mini6410
    MainWindowImpl::stackedWidget->setCurrentIndex(16);
#else
    MainWindowImpl::stackedWidget->setCurrentIndex(10);
#endif
}

/***************************************************************\
* Name: nextSettingsPage()									    *
* Parameters: ---											    *
* Description:												    *
\***************************************************************/
void MainWindowImpl::nextSettingsPage(){
#ifndef mini6410
    MainWindowImpl::stackedWidget->setCurrentIndex(17);
#else
    MainWindowImpl::stackedWidget->setCurrentIndex(11);
#endif
}

/***************************************************************\
* Name: profileIconPressed()								    *
* Parameters: ---											    *
* Description: When the user presses the profile button on		*
* the main menu this function is called. It changes the current *
* index of the stacked widget to the profile screen.	        *
\***************************************************************/
void MainWindowImpl::profileIconPressed(){
#ifndef mini6410
    MainWindowImpl::stackedWidget->setCurrentIndex(18);
#else
    MainWindowImpl::stackedWidget->setCurrentIndex(12);
#endif
}

/***************************************************************\
* Name: effectsIconPressed()								    *
* Parameters: ---											    *
* Description: When the user presses the effects button on      *
* the main menu this function is called. It changes the current *
* index of the stacked widget to the effects screen.		    *
\***************************************************************/
void MainWindowImpl::effectsIconPressed()
{
#ifndef mini6410
    MainWindowImpl::stackedWidget->setCurrentIndex(19);
#else
    MainWindowImpl::stackedWidget->setCurrentIndex(13);
#endif
}

/***************************************************************\
* Name: volumeIconPressed()								        *
* Parameters: ---											    *
* Description: When the user presses the volume button on       *
* the main menu this function is called. It changes the current *
* index of the stacked widget to the volume screen.		        *
\***************************************************************/
void MainWindowImpl::volumeIconPressed()
{
#ifndef mini6410
    MainWindowImpl::stackedWidget->setCurrentIndex(20);
#else
    MainWindowImpl::stackedWidget->setCurrentIndex(14);
#endif
}

/***************************************************************\
* Name: sharingIconPressed()								    *
* Parameters: ---											    *
* Description: When the user presses the next page button on	*
* the main menu this function is called. It changes the current *
* index of the stacked widget to the sharing screen.		    *
\***************************************************************/
void MainWindowImpl::sharingIconPressed(){
    MainWindowImpl::stackedWidget->setCurrentIndex(21);
}

/***************************************************************\
* Name: calibIconPressed()									    *
* Parameters: ---											    *
* Description: When the user presses the next page button on	*
* the main menu this function is called. It changes the current *
* index of the stacked widget to the calibration screen.	    *
\***************************************************************/
void MainWindowImpl::calibIconPressed(){
    MainWindowImpl::stackedWidget->setCurrentIndex(22);
}

/***************************************************************\
* Name: closeTuneWindow()									    *
* Parameters: ---											    *
* Description: When the user presses the close button on the    *
* tuning screen, this function is called and closes the screen. *
\***************************************************************/
void MainWindowImpl::closeTuneWindow(){
#ifdef virtualEtar
    virTuningClose();
#endif
}
