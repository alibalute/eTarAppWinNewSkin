#include "StdAfx.h"
#include "effects.h"
//#include "libusb2.h"
#include "winmm.h"
#include "bluetooth.h"

/****************************************************************************************\
* Effects Variables																	     *
\****************************************************************************************/
fluid_synth_t *eff_synth;

QVector<bool> effectsActive (1, false);
QVector<QVector<int> > effectValues(1, QVector<int>(3, 0));
QVector<int> currentReverb(1, 0);

MainWindowImpl *effMe;

/****************************************************************************************\
* Effects Functions																	     *
\****************************************************************************************/
/***************************************************************\
* Name: chorusDialMoved(int)								    *
* Parameters: int chorusVal - the value of the chorus dial		*
* Description: When the user changes the value of the chorus	*
* dial this function is called. It takes the value of the dial	*
* and passes it to a chorus effect control change message for	*
* each channel. This controls the intensity of the effect. A	*
* value of 0 will turn it off.									*
\***************************************************************/
void MainWindowImpl::chorusDialMoved(int chorusVal){
    QString curChorus;
    int eNum = 0;

    if (isConcertMode() == false){
        eNum = 0;
        eff_synth  = getActiveSynth();
    } else {
#ifndef mini6410
        QString eName = MainWindowImpl::effDevSelect->currentText();

        eNum = getEtarNum(eName);
        eff_synth  = getConcertSynth(eNum);
#endif
    }

    effectValues[eNum][0] = chorusVal;

    for(int x = 0; x < 16; x++){
        fluid_synth_cc(eff_synth, x, 0x5D, chorusVal);
    }

    curChorus.setNum(chorusVal);
    MainWindowImpl::profileCurChorus->setText(curChorus);
}

/***************************************************************\
* Name: reverbDialMoved(int)								    *
* Parameters: int reverbVal - the value of the reverb dial		*
* Description: When the user changes the value of the reverb	*
* dial this function is called. It takes the value of the dial	*
* and passes it to a reverb effect control change message for	*
* each channel. This controls the intensity of the effect. A	*
* value of 0 will turn it off. This value is then passed to		*
* the eTar so it can change the reverb effect of the on board	*
* synth.														*
\***************************************************************/
void MainWindowImpl::reverbDialMoved(int reverbVal){
    QString curReverb;
    int eNum = 0;

    if (isConcertMode() == false){
        eNum = 0;
        eff_synth  = getActiveSynth();
    } else {
#ifndef mini6410
        QString eName = MainWindowImpl::effDevSelect->currentText();

        eNum = getEtarNum(eName);
        eff_synth  = getConcertSynth(eNum);
#endif
    }

    effectValues[eNum][1] = reverbVal;

    for(int x = 0; x < 16; x++){
        fluid_synth_cc(eff_synth, x, 0x5B, reverbVal);
    }

    curReverb.setNum(reverbVal);
    MainWindowImpl::profileCurReverb->setText(curReverb);

    currentReverb[eNum] = reverbVal;

    //USB Command, BT Command, Data
    sendMessageToEtar(0x9D, 0x18, (unsigned char)reverbVal, eNum);
}

/***************************************************************\
* Name: syncReverb()											*
* Parameters: N/A												*
* Description: When this function is called it syncs the reverb	*
* of the PIC with the currently selected reverb of the app.		* 
\***************************************************************/
void syncReverb(int btNum){
    sendMessageToEtar(0x9D, 0x18, (unsigned char)currentReverb[btNum], btNum);
}

/***************************************************************\
* Name: modDialMoved(int)									    *
* Parameters: int reverbVal - the value of the modulation dial	*
* Description: When the user changes the value of the			*
* modulation dial this function is called. It takes the value	*
* of the dial and passes it to a modulation effect control		*
* change message for each channel. This controls the intensity	*
* of the effect. A value of 0 will turn it off. 				*											*
\***************************************************************/
void MainWindowImpl::modDialMoved(int modVal){
    QString curMod;
    int eNum = 0;

    if (isConcertMode() == false){
        eNum = 0;
        eff_synth  = getActiveSynth();
    } else {
#ifndef mini6410
        QString eName = MainWindowImpl::effDevSelect->currentText();
        eNum = getEtarNum(eName);
        eff_synth  = getConcertSynth(eNum);
#endif
    }

    effectValues[eNum][2] = modVal;

    for(int x = 0; x < 16; x++){
        fluid_synth_cc(eff_synth, x, 0x01, modVal);
    }

    curMod.setNum(modVal);
    MainWindowImpl::profileCurMod->setText(curMod);
}
/****************************************************************************************\
* Effects Reset Functions															     *
\****************************************************************************************/
/***************************************************************\
* Name: chorusResetPressed()								    *
* Parameters: N/A												*
* Description: When the user presses the reset button for		*
* the chorus effect this function is called. It will send the	*
* appropriate control change message to turn off the chorus		*
* effect as well as reflect this change in the GUI.				*
\***************************************************************/
void MainWindowImpl::chorusResetPressed(){
    if (isConcertMode() == false){
        eff_synth  = getActiveSynth();
    } else {
#ifndef mini6410
        QString eName = MainWindowImpl::effDevSelect->currentText();
        int eNum = getEtarNum(eName);
        eff_synth  = getConcertSynth(eNum);
#endif
    }

    for(int x = 0; x < 16; x++){
        //sets chorus off
        fluid_synth_cc(eff_synth, x, 0x5D, 0);
    }

    MainWindowImpl::chorusDial->setValue(0);
    MainWindowImpl::chorusValue->setText("0");
    MainWindowImpl::profileCurChorus->setText("0");
}

/***************************************************************\
* Name: reverbResetPressed()								    *
* Parameters: N/A												*
* Description: When the user presses the reset button for		*
* the reverb effect this function is called. It will send the	*
* appropriate control change message to turn off the reverb		*
* effect as well as reflect this change in the GUI.				*
\***************************************************************/
void MainWindowImpl::reverbResetPressed(){
    if (isConcertMode() == false){
        eff_synth  = getActiveSynth();
    } else {
#ifndef mini6410
        QString eName = MainWindowImpl::effDevSelect->currentText();
        int eNum = getEtarNum(eName);
        eff_synth  = getConcertSynth(eNum);
#endif
    }

    for(int x = 0; x < 16; x++){
        fluid_synth_cc(eff_synth, x, 0x5B, 0);
    }

    //USB Command, BT Command, Data
    if (isConcertMode() == false){
        sendMessageToEtar(0x9D, 0x18, 0x00, 0);
    } else {
#ifndef mini6410
        QString eName = MainWindowImpl::effDevSelect->currentText();

        int eNum = getEtarNum(eName);
        sendMessageToEtar(0x9D, 0x18, 0x00, eNum);
#endif
    }

    MainWindowImpl::reverbDial->setValue(0);
    MainWindowImpl::reverbValue->setText("0");
    MainWindowImpl::profileCurReverb->setText("0");
}

/***************************************************************\
* Name: modResetPressed()										*
* Parameters: N/A												*
* Description: When the user presses the reset button for		*
* the mod effect this function is called. It will send the		*
* appropriate control change message to turn off the mod		*
* effect as well as reflect this change in the GUI.				*
\***************************************************************/
void MainWindowImpl::modResetPressed(){
    if (isConcertMode() == false){
        eff_synth  = getActiveSynth();
    } else {
#ifndef mini6410
        QString eName = MainWindowImpl::effDevSelect->currentText();
        int eNum = getEtarNum(eName);
        eff_synth  = getConcertSynth(eNum);
#endif
    }

    for(int x = 0; x < 16; x++){
        fluid_synth_cc(eff_synth, x, 0x01, 0);
    }

    MainWindowImpl::modDial->setValue(0);
    MainWindowImpl::modValue->setText("0");
    MainWindowImpl::profileCurMod->setText("0");
}
/****************************************************************************************\
* Effects Toggle Function															     *
\****************************************************************************************/
/***************************************************************\
* Name: effectsToggle()										    *
* Parameters: N/A												*
* Description: When the user presses the effects toggle button	*
* this function is called. It toggles the effectsActive flag	*
* and takes the appropriate actiond depending if it is being	*
* turned off or turned on. When turned off, it resets all the	*
* effects to 0 and disables the dials. When turned on, it		*
* enables the dials allowing the user to add effects.			*
\***************************************************************/
void MainWindowImpl::effectsToggle(){
    int eNum = 0;
    if (isConcertMode() == false){
        eNum = 0;
    } else {
#ifndef mini6410
        QString eName = MainWindowImpl::effDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    }

    effectsActive[eNum] = !effectsActive[eNum];
    unsigned char effectsSendValue;
    if (effectsActive[eNum] == true) {
        effectsSendValue = 0x01;
        MainWindowImpl::chorusDial->setEnabled(true);
        MainWindowImpl::chorusReset->setEnabled(true);
        MainWindowImpl::reverbDial->setEnabled(true);
        MainWindowImpl::reverbReset->setEnabled(true);
        MainWindowImpl::modDial->setEnabled(true);
        MainWindowImpl::modReset->setEnabled(true);
        MainWindowImpl::effectsLbl->setText("Effects: On");

        MainWindowImpl::chorusDial->setValue(effectValues[eNum][0]);
        MainWindowImpl::chorusValue->setNum(effectValues[eNum][0]);
        MainWindowImpl::reverbDial->setValue(effectValues[eNum][1]);
        MainWindowImpl::reverbValue->setNum(effectValues[eNum][1]);
        MainWindowImpl::modDial->setValue(effectValues[eNum][2]);
        MainWindowImpl::modValue->setNum(effectValues[eNum][2]);

        MainWindowImpl::profileCurChorus->setNum(effectValues[eNum][0]);
        MainWindowImpl::profileCurReverb->setNum(effectValues[eNum][1]);
        MainWindowImpl::profileCurMod->setNum(effectValues[eNum][2]);
#ifndef mini6410
        MainWindowImpl::curEffectsLbl->setText("On");
#endif

    } else {
        effectsSendValue = 0x00;

        if (isConcertMode() == false){
            eff_synth  = getActiveSynth();
        } else {
#ifndef mini6410
            eff_synth  = getConcertSynth(eNum);
#endif
        }

        for(int x = 0; x < 4; x++){
            //sets chorus, reverb and modulation effects off
            fluid_synth_cc(eff_synth, x, 0x01, 0);
            fluid_synth_cc(eff_synth, x, 0x5B, 0);
            fluid_synth_cc(eff_synth, x, 0x5D, 0);
        }

        MainWindowImpl::chorusDial->setValue(0);
        MainWindowImpl::chorusValue->setText("0");
        MainWindowImpl::reverbDial->setValue(0);
        MainWindowImpl::reverbValue->setText("0");
        MainWindowImpl::modDial->setValue(0);
        MainWindowImpl::modValue->setText("0");

        MainWindowImpl::chorusDial->setEnabled(false);
        MainWindowImpl::chorusReset->setEnabled(false);
        MainWindowImpl::reverbDial->setEnabled(false);
        MainWindowImpl::reverbReset->setEnabled(false);
        MainWindowImpl::modDial->setEnabled(false);
        MainWindowImpl::modReset->setEnabled(false);

        MainWindowImpl::effectsLbl->setText("Effects: Off");
        MainWindowImpl::profileCurChorus->setText("Off");
        MainWindowImpl::profileCurReverb->setText("Off");
        MainWindowImpl::profileCurMod->setText("Off");
#ifndef mini6410
        MainWindowImpl::curEffectsLbl->setText("Off");
#endif
    }

    //USB Command, BT Command, Data
    sendMessageToEtar(0x9F, 0x1B, effectsSendValue, eNum);
}

/***************************************************************\
* Name: setEffectsFlag 											*	
* Parameters: bool effFlag - what to set effects to 			*
* Description: This function allows you to turn effects on or	*
* off without having to toggle									*
\***************************************************************/
void MainWindowImpl::setEffectsFlag(bool effFlag){
    effectsActive[0] = effFlag;
    unsigned char effectsSendValue;
    if (effectsActive[0] == true) {
        MainWindowImpl::chorusDial->setEnabled(true);
        MainWindowImpl::chorusReset->setEnabled(true);
        MainWindowImpl::reverbDial->setEnabled(true);
        MainWindowImpl::reverbReset->setEnabled(true);
        MainWindowImpl::modDial->setEnabled(true);
        MainWindowImpl::modReset->setEnabled(true);
        MainWindowImpl::effectsLbl->setText("Effects: On");

        MainWindowImpl::chorusDial->setValue(effectValues[0][0]);
        MainWindowImpl::chorusValue->setNum(effectValues[0][0]);
        MainWindowImpl::reverbDial->setValue(effectValues[0][1]);
        MainWindowImpl::reverbValue->setNum(effectValues[0][1]);
        MainWindowImpl::modDial->setValue(effectValues[0][2]);
        MainWindowImpl::modValue->setNum(effectValues[0][2]);

        MainWindowImpl::profileCurChorus->setNum(effectValues[0][0]);
        MainWindowImpl::profileCurReverb->setNum(effectValues[0][1]);
        MainWindowImpl::profileCurMod->setNum(effectValues[0][2]);
#ifndef mini6410
        MainWindowImpl::curEffectsLbl->setText("On");
#endif

        sendMessageToEtar(0x9F, 0x1B, 0x01, 0);
    } else {
        eff_synth  = getActiveSynth();

        for(int x = 0; x < 4; x++){
            //sets chorus, reverb and modulation effects off
            fluid_synth_cc(eff_synth, x, 0x01, 0);
            fluid_synth_cc(eff_synth, x, 0x5B, 0);
            fluid_synth_cc(eff_synth, x, 0x5D, 0);
        }

        MainWindowImpl::chorusDial->setValue(0);
        MainWindowImpl::chorusValue->setText("0");
        MainWindowImpl::reverbDial->setValue(0);
        MainWindowImpl::reverbValue->setText("0");
        MainWindowImpl::modDial->setValue(0);
        MainWindowImpl::modValue->setText("0");

        MainWindowImpl::chorusDial->setEnabled(false);
        MainWindowImpl::chorusReset->setEnabled(false);
        MainWindowImpl::reverbDial->setEnabled(false);
        MainWindowImpl::reverbReset->setEnabled(false);
        MainWindowImpl::modDial->setEnabled(false);
        MainWindowImpl::modReset->setEnabled(false);

        MainWindowImpl::effectsLbl->setText("Effects: Off");
        MainWindowImpl::profileCurChorus->setText("Off");
        MainWindowImpl::profileCurReverb->setText("Off");
        MainWindowImpl::profileCurMod->setText("Off");
#ifndef mini6410
        MainWindowImpl::curEffectsLbl->setText("Off");
#endif

        sendMessageToEtar(0x9F, 0x1B, 0x00, 0);
    }
}

/****************************************************************************************\
* Profile Functions																	     *
\****************************************************************************************/
/***************************************************************\
* Name: loadProfileEffects(char*, char*, char*)				    *
* Parameters: char* loadChorus - chorus setting from profile	*
* char* loadReverb - reverb setting from profile				*
* char* loadMod - mod setting from profile						*
* Description: When the user loads a profile, the effects		*
* settings are passed to this function. This includes the		*
* values for chorus, reverb and mod. If any of them are = to	*	
* "Off" it turns the effects toggle "Off". If any of them are	*
* a numerical value, the effects toggle is turned on, and then	*
* each effect value is used to set the dial of the corresponding*
* effect. A dial value change triggers the slot function for	*
* it, even if initiated from the code. So this effectively		*
* changes the effects.											*
\***************************************************************/
void loadProfileEffects(char* loadChorus, char* loadReverb, char* loadMod){
    int loadChorusValue, loadReverbValue, loadModValue;
    effMe = getWindowPointer();

    int eNum = 0;
    if (effMe->isConcertMode() == false){
        eNum = 0;
    } else {
#ifndef mini6410
        QString eName = effMe->profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    }

    if (strcmp(loadChorus, "Off") == 0 || strcmp(loadReverb, "Off") == 0 || strcmp(loadMod, "Off") == 0){
        effectsActive[eNum] = true;
        effMe->effectsToggle();
    } else {
        effectsActive[eNum] = false;
        effMe->effectsToggle();
        loadChorusValue = atoi(loadChorus);
        effMe->chorusDial->setValue(loadChorusValue);

        loadReverbValue = atoi(loadReverb);
        effMe->reverbDial->setValue(loadReverbValue);

        loadModValue = atoi(loadMod);
        effMe->modDial->setValue(loadModValue);
    }
}

/***************************************************************\
* Name: updateEffectsProfile									*
* Parameters: N/A												*
* Description: Updates all the labels on the profile page with	*
* the current effect settings for the selected device on the	*
* profile page.													*
\***************************************************************/
void MainWindowImpl::updateEffectsProfile(){
    int eNum = 0;

    if (isConcertMode() == false){
        eNum = 0;
    } else {
#ifndef mini6410
        QString eName = MainWindowImpl::profDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    }

    if (effectsActive[eNum] == false) {
        MainWindowImpl::profileCurChorus->setText("Off");
        MainWindowImpl::profileCurReverb->setText("Off");
        MainWindowImpl::profileCurMod->setText("Off");
    } else {
        MainWindowImpl::profileCurChorus->setNum(effectValues[eNum][0]);
        MainWindowImpl::profileCurReverb->setNum(effectValues[eNum][1]);
        MainWindowImpl::profileCurMod->setNum(effectValues[eNum][2]);
    }
}

/***************************************************************\
* Name:	getEffectsStatus()										*
* Parameters: N/A												*
* Description: This function is called when the user selects a	*
* new device from the drop down menu on the effects page. It	*
* will update the effects GUI with the currently selected		*
* options for that device.										*
\***************************************************************/
void MainWindowImpl::getEffectsStatus(){
    int eNum = 0;
    if (isConcertMode() == false){
        eNum = 0;
    } else {
#ifndef mini6410
        QString eName = MainWindowImpl::effDevSelect->currentText();
        eNum = getEtarNum(eName);
#endif
    }

    if (effectsActive[eNum] == false){
        effectsActive[eNum] = true;
        effectsToggle();
    } else {
        effectsActive[eNum] = false;
        effectsToggle();
        chorusDial->setValue(effectValues[eNum][0]);
        reverbDial->setValue(effectValues[eNum][1]);
        modDial->setValue(effectValues[eNum][2]);
    }

}
/****************************************************************************************\
* Vector Functions																	     *
\****************************************************************************************/
/***************************************************************\
* Name: newEffectVectorElement									*
* Parameters: N/A												*
* Description: This function will resize all vectors used by	*
* effects.cpp to one element larger. A default value is appended*
* if needed. The multidimensional array must be filled.			*
\***************************************************************/
void newEffectVectorElement(){
    effectsActive.append(false);
    currentReverb.append(0);
    effectValues.resize(effectValues.size() + 1);

    //Fills the newest row with 0's. Can't figure out append for multidimensional
    effectValues[effectValues.size() - 1].fill(0, 3);
}

/***************************************************************\
* Name: void delEffectVectorElement							    *
* Parameters: int vPos - vector position						*
* Description: This function will remove the element at position*
* vPos in all vectors used by effects.cpp						*
\***************************************************************/
void delEffectVectorElement(int vPos){
    effectsActive.remove(vPos);
    effectValues.remove(vPos);
    currentReverb.remove(vPos);
}

/***************************************************************\
* Name:	void delEffectVector								    *
* Parameters: N/A												*
* Description: This function will clear all vectors used in		*
* effects.cpp and release all memory used by them.				*
\***************************************************************/
void delEffectVector(){
    effectsActive.clear();
    effectValues.clear();
    currentReverb.clear();
}
