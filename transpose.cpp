#include "StdAfx.h"
#include "transpose.h"
//#include "libusb2.h"
#include "bluetooth.h"
#include "winmm.h"


MainWindowImpl *transMe;
int curTrans = 0;

QVector<int> currentTranspose(1, 12);

/****************************************************************************************\
* Transpose Functions																     *
\****************************************************************************************/
void MainWindowImpl::transposeUp(){
    QString transText, transValue;
    int tmpTrans;

    tmpTrans = curTrans ;
    tmpTrans += 1;

    transValue.setNum(tmpTrans);

    if (tmpTrans > 0){
        transText = "+";
        transText.append(transValue);
    } else if (tmpTrans < 0){
        transText.setNum(tmpTrans);
    } else if (tmpTrans == 0) {
        transText = "0";
    }

    transLbl->setText(transText);

    curTrans = tmpTrans ;

    //USB Command, BT Command, Data
    sendMessageToEtar(0x9E, 0x19, (unsigned char)curTrans+12, 0);
}

void MainWindowImpl::transposeDown(){
    QString transText, transValue;
    int tmpTrans;

    tmpTrans = curTrans ;
    tmpTrans -= 1;

    transValue.setNum(tmpTrans);

    if (tmpTrans > 0){
        transText = "+";
        transText.append(transValue);
    } else if (tmpTrans < 0){
        transText.setNum(tmpTrans);
    } else if (tmpTrans == 0) {
        transText = "0";
    }

    transLbl->setText(transText);

    curTrans = tmpTrans;

    //USB Command, BT Command, Data
    sendMessageToEtar(0x9E, 0x19, (unsigned char)curTrans, 0);
}

/***************************************************************\
* Name: transposeSelected(int)								    *
* Parameters: int transposeValue - the selected transpose value *
* Description: When the user selects a transpose value from the *
* GUI, this function is called and is passed the selected	    *
* value. This value can be +/- 12. It will change any played	*
* note number by that many steps. It also sends the value to    *
* the eTar so it can change the transpose value of the on-board *
* synth.														*
\***************************************************************/
void MainWindowImpl::transposeSelected(int transposeValue){
   
    int eNum = 0;

    if (isConcertMode() == true) {
#ifndef mini6410
        QString eName = MainWindowImpl::tranDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

	doTranspose( transposeValue, eNum);

	   //USB Command, BT Command, Data
    sendMessageToEtar(0x9E, 0x19, (unsigned char)transposeValue+12, eNum);

}

void MainWindowImpl::doTranspose( int transposeValue, int eNum)
{
	 QString transText, transValue;
	 transValue.setNum(transposeValue);

    if (transposeValue > 0){
        transText = "+";
        transText.append(transValue);
    } else if (transposeValue < 0){
        transText.setNum(transposeValue);
    } else if (transposeValue == 0) {
        transText = "+/-0";
    }
#ifndef mini6410
	MainWindowImpl::transValue->setValue(transposeValue);
    MainWindowImpl::curTransLbl->setText(transText);
#endif
    MainWindowImpl::profileCurTrans->setText(transValue);

    transposeValue = transposeValue ;
    currentTranspose[eNum] = transposeValue;

 

}

/***************************************************************\
* Name:	getTransStatus()										*
* Parameters: N/A												*
* Description: This function is called when the user selects a	*
* new device from the drop down menu on the transpose page. It	*
* will update the transpose GUI with the currently selected		*
* options for that device.										*
\***************************************************************/
void MainWindowImpl::getTransStatus(){
    QString transValue, transText;
    int eNum = 0;

    if (isConcertMode() == true) {
#ifndef mini6410
        QString eName = MainWindowImpl::tranDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    int tmpTrans = currentTranspose[eNum] ;

    transValue.setNum(tmpTrans);

    if (tmpTrans > 0){
        transText = "+";
        transText.append(transValue);
    } else if (tmpTrans < 0){
        transText.setNum(currentTranspose[eNum]);
    } else if (tmpTrans == 0) {
        transText = "+/-0";
    }

#ifndef mini6410
    MainWindowImpl::transValue->setValue(tmpTrans);
    MainWindowImpl::curTransLbl->setText(transText);
#endif

    MainWindowImpl::profileCurTrans->setText(transValue);
}

void syncTranspose(int btNum){
    sendMessageToEtar(0x9E, 0x19, (unsigned char)currentTranspose[btNum]+12, btNum);
}
/****************************************************************************************\
* Load Profile Functions															     *
\****************************************************************************************/
/***************************************************************\
* Name: loadProfileTranspose(char*)							    *
* Parameters: char* loadTrans - the transpose value from profile*
* Description: When the user loads a profile, this function is	*
* called and passed the transpose value as a char*. It converts *
* it to an integer, sets the transpose value spinbox, then		*
* passes the transpose value to the function that sets the		*
* transpose value.												*
\***************************************************************/
void loadProfileTranspose(char* loadTrans){
    transMe = getWindowPointer();
    int loadTransValue = atoi(loadTrans);
#ifndef mini6410
    transMe->transValue->setValue(loadTransValue);
#endif
}

/***************************************************************\
* Name: updateTransProfile										*
* Parameters: N/A												*
* Description: Updates all the labels on the profile page with	*
* the current transpose settings for the selected device on the	*
* profile page.													*
\***************************************************************/
void MainWindowImpl::updateTransProfile(){
    int eNum = 0;
    int tmpTrans;
    QString transText, transValue;

    if (isConcertMode() == true) {
#ifndef mini6410
        QString eName = MainWindowImpl::profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    } else {
        eNum = 0;
    }

    tmpTrans = currentTranspose[eNum];

    transValue.setNum(tmpTrans);

    if (tmpTrans > 0){
        transText = "+";
        transText.append(transValue);
    } else if (tmpTrans < 0){
        transText.setNum(currentTranspose[eNum]);
    } else if (tmpTrans == 0) {
        transText = "+/-0";
    }

    MainWindowImpl::profileCurTrans->setText(transValue);
}

/*****************************************************************************************\
 * Vector Functions																	   	  *
\*****************************************************************************************/
/***************************************************************\
* Name:void newTransposeVectorElement						    *
* Parameters: N/A												*
* Description: This function will resize all vectors used in	*
* transpose.cpp to be 1 element larger. If the vector needs a	*
* default value, that value is passed to it though append().	*
\***************************************************************/
void newTransposeVectorElement(){
    currentTranspose.append(12) ;
}

/***************************************************************\
* Name: void delTransposeVectorElement						    *
* Parameters: int vPos - vector position						*
* Description: This function will remove the element at position*
* vPos in all vectors used by transpose.cpp						*
\***************************************************************/
void delTransposeVectorElement(int vPos){
    currentTranspose.remove(vPos);
}

/***************************************************************\
* Name:	void delTransposeVector								    *
* Parameters: N/A												*
* Description: This function will clear all vectors used in		*
* transpose.cpp and release all memory used by them.			*
\***************************************************************/
void delTransposeVector(){
    currentTranspose.clear();
}

