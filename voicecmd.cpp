#include "StdAfx.h"
#include "mainwindowimpl.h"
#include "voicecmd.h"
#include "resource1.h"


MainWindowImpl *voiceMe;
bool voiceCmdActive = false;
int vcRet;
pthread_t vcThread;

const char *scaleParams[3] = {
	"SCALETYPE",
	"TONICTYPE",
	"SCALESETTING"
};

#ifndef mini
inline HRESULT BlockForResult(ISpRecoContext * pRecoCtxt, ISpRecoResult ** ppResult)
{
    HRESULT hr = S_OK;
    CSpEvent myEvent;
 
    while (SUCCEEDED(hr) &&
           SUCCEEDED(hr = myEvent.GetFrom(pRecoCtxt)) &&
           hr == S_FALSE)
    {
        hr = pRecoCtxt->WaitForNotifyEvent(INFINITE);
    }
 
    *ppResult = myEvent.RecoResult();
    if (*ppResult)
    {
        (*ppResult)->AddRef();
    }
 
    return hr;
}

void startVoiceRecog() {
	vcRet = pthread_create(&vcThread, NULL, voice_listen_thread, NULL);
	if (vcRet == 0){
		//#ifdef debugMsg
			cout << "Voice Command Thread Created" << endl;
		//#endif
	}
}

void *voice_listen_thread(void * ptr) {
	HRESULT hr = E_FAIL;
	HRESULT hr2, hr3, hr4;
	
	voiceMe = getWindowPointer();

	cout << "Listen Thread 1" << endl;
 
    if (SUCCEEDED(hr = ::CoInitialize(NULL)))
    {
		cout << "Listen Thread 2" << endl;
        {
			cout << "Listen Thread 3" << endl;
            CComPtr<ISpRecoContext> cpRecoCtxt;
            CComPtr<ISpRecoGrammar> cpGrammar;

            hr = cpRecoCtxt.CoCreateInstance(CLSID_SpSharedRecoContext);
            if(SUCCEEDED(hr))
            {
				cout << "Listen Thread 4" << endl;
				if (cpRecoCtxt &&	
					SUCCEEDED(hr = cpRecoCtxt->SetNotifyWin32Event()) &&
					SUCCEEDED(hr = cpRecoCtxt->SetInterest(SPFEI(SPEI_RECOGNITION), SPFEI(SPEI_RECOGNITION))) &&
					SUCCEEDED(hr4 = cpRecoCtxt->CreateGrammar(0, &cpGrammar)) &&
					SUCCEEDED(hr2 = cpGrammar->LoadCmdFromResource(NULL, (const WCHAR*)MAKEINTRESOURCE(IDR_MYGRAMMAR1), L"MYGRAMMAR", 0x0409, SPLO_STATIC)) &&
					SUCCEEDED(hr3 = cpGrammar->SetRuleState(NULL, NULL, SPRS_ACTIVE)))
				{
					cout << "Listen Thread 5" << endl;
					#ifdef debugMsg
            			printf("Now Listening\n");
            		#endif

					const WCHAR * const pchStop = L"Stop";
					CComPtr<ISpRecoResult> cpResult;

					while (SUCCEEDED(hr = BlockForResult(cpRecoCtxt, &cpResult)))
					{
						cout << "Listen Thread 6" << endl;
						CSpDynamicString dstrText;

						SPPHRASE *pPhrase = NULL;
						hr = cpResult->GetPhrase( &pPhrase );

						//Instrument Change Voice Command
						if ((0 == wcscmp(L"INSTCHANGE", pPhrase->Rule.pszName)) && (0 == wcscmp(L"INSTTYPE", pPhrase->pProperties->pszName))) {
							hr = cpResult->GetText(pPhrase->pProperties->ulFirstElement,
                                            pPhrase->pProperties->ulCountOfElements,
                                            FALSE,
                                            &dstrText,
                                            NULL);

							const char * instName = (LPSTR)CW2A(dstrText);
							#ifdef debugMsg
								cout << "Instrument Name: " << instName << endl;
							#endif

							short instValue = (short)pPhrase->pProperties->vValue.intVal;

							voiceMe->changeAppSynthProgram(instValue , 0); //0 is for eTar number
							voiceMe->appInstrumentList->setCurrentIndex(instValue);

						//Tuning Change Voice Command
						} else if ((0 == wcscmp(L"TUNECHANGE", pPhrase->Rule.pszName)) && (0 == wcscmp(L"TUNETYPE", pPhrase->pProperties->pszName))) {
							hr = cpResult->GetText(pPhrase->pProperties->ulFirstElement,
                                            pPhrase->pProperties->ulCountOfElements,
                                            FALSE,
                                            &dstrText,
                                            NULL);

							const char * tuneName = (LPSTR)CW2A(dstrText);

							short tuneValue = (short)pPhrase->pProperties->vValue.intVal;

							#ifdef debugMsg
								cout << "Tuning Selected: " << tuneName << endl;
								cout << "Value: " << tuneValue << endl;
							#endif

							voiceMe->tuningList->setCurrentIndex(tuneValue);

						//Sustain Change Voice Command
						} else if ((0 == wcscmp(L"SUSCHANGE", pPhrase->Rule.pszName)) && (0 == wcscmp(L"SUSTYPE", pPhrase->pProperties->pszName))) {
							hr = cpResult->GetText(pPhrase->pProperties->ulFirstElement,
                                            pPhrase->pProperties->ulCountOfElements,
                                            FALSE,
                                            &dstrText,
                                            NULL);

							short susValue = (short)pPhrase->pProperties->vValue.intVal;
							voiceMe->sustain(susValue, 0);

						//Scale On Voice Command
						} else if (0 == wcscmp(L"SCALEON", pPhrase->Rule.pszName)){
							short scaleVal, tonicVal, toggleVal;
							const char *scaleName, *tonicName;

							//If the first property is a scale type it will be turned on
							if (0 == wcscmp(L"SCALETYPE", pPhrase->pProperties[0].pszName)){
								hr = cpResult->GetText(pPhrase->pProperties[0].ulFirstElement,
											pPhrase->pProperties[0].ulCountOfElements,
											FALSE,
											&dstrText,
											NULL);

								scaleName = (LPSTR)CW2A(dstrText);
								scaleVal = (short)pPhrase->pProperties[0].vValue.intVal;

								//Tonic Type Property
								if (0 == wcscmp(L"TONICTYPE", pPhrase->pProperties[1].pszName)){
									hr = cpResult->GetText(pPhrase->pProperties[1].ulFirstElement,
												pPhrase->pProperties[1].ulCountOfElements,
												FALSE,
												&dstrText,
												NULL);

									tonicName = (LPSTR)CW2A(dstrText);
									tonicVal = (short)pPhrase->pProperties[1].vValue.intVal;
								}
								
								//Scale Setting Property
								if (0 == wcscmp(L"SCALESETTING", pPhrase->pProperties[2].pszName)){
									hr = cpResult->GetText(pPhrase->pProperties[2].ulFirstElement,
												pPhrase->pProperties[2].ulCountOfElements,
												FALSE,
												&dstrText,
												NULL);

									toggleVal = (short)pPhrase->pProperties[2].vValue.intVal;

									if (toggleVal == 0){
										#ifdef debugMsg
											cout << "Scale " << scaleName << " " << tonicName << " On" << endl;
										#endif
										voiceMe->scaleSelect->setCurrentIndex(scaleVal);
										voiceMe->tonicSelect->setCurrentIndex(tonicVal);
										voiceMe->setScale(true);
									} else {
										#ifdef debugMsg
											cout << "Scale Off" << endl;
										#endif
										voiceMe->setScale(false);
									}
								}
							}

						//Scale Off Voice Command
						} else if (0 == wcscmp(L"SCALEOFF", pPhrase->Rule.pszName)){
							#ifdef debugMsg
								cout << "Scale Off" << endl;
							#endif
							voiceMe->setScale(false);

						//Transpose Change Voice Command
						} else if (0 == wcscmp(L"TRANSCHANGE", pPhrase->Rule.pszName)){
							short transDir;
							short transVal = 0;

							//Transpose Direction Property
							if (0 == wcscmp(L"TRANSDIR", pPhrase->pProperties[0].pszName)){
								hr = cpResult->GetText(pPhrase->pProperties[0].ulFirstElement,
											pPhrase->pProperties[0].ulCountOfElements,
											FALSE,
											&dstrText,
											NULL);

								transDir = (short)pPhrase->pProperties[0].vValue.intVal;

								//If the direction was not "Reset" or "Zero", then get value
								if (transDir != 2){
									//Transpose Value Property
									if (0 == wcscmp(L"TRANSVAL", pPhrase->pProperties[1].pszName)){
										hr = cpResult->GetText(pPhrase->pProperties[1].ulFirstElement,
													pPhrase->pProperties[1].ulCountOfElements,
													FALSE,
													&dstrText,
													NULL);

										transVal = (short)pPhrase->pProperties[1].vValue.intVal;
									}
								}

								//Process Transpose
								if (transDir == 0) { //Down
									#ifdef debugMsg
										cout << "Transpose Down " << transVal << endl;
									#endif
									voiceMe->transValue->setValue(0 - transVal);
								} else if (transDir == 1){ //Up
									#ifdef debugMsg
										cout << "Transpose Up " << transVal << endl;
									#endif
									voiceMe->transValue->setValue(transVal);
								} else if (transDir == 2) { //Reset
									#ifdef debugMsg
										cout << "Transpose Reset" << endl;
									#endif
									voiceMe->transValue->setValue(0);
								}
							}
						//Tapping Change Voice Command
						} else if ((0 == wcscmp(L"TAPCHANGE", pPhrase->Rule.pszName)) && (0 == wcscmp(L"TAPVAL", pPhrase->pProperties->pszName))) { 
							hr = cpResult->GetText(pPhrase->pProperties->ulFirstElement,
                                            pPhrase->pProperties->ulCountOfElements,
                                            FALSE,
                                            &dstrText,
                                            NULL);

							short tapValue = (short)pPhrase->pProperties->vValue.intVal;
							if (tapValue == 1){
								#ifdef debugMsg
									cout << "Tapping On" << endl;
								#endif
								voiceMe->setTappingFlag(true);
							} else {
								#ifdef debugMsg
									cout << "Tapping Off" << endl;
								#endif
								voiceMe->setTappingFlag(false);
							}

						//Resonation Change Voice Command
						} else if ((0 == wcscmp(L"RESCHANGE", pPhrase->Rule.pszName)) && (0 == wcscmp(L"RESVALUE", pPhrase->pProperties->pszName))) {
							hr = cpResult->GetText(pPhrase->pProperties->ulFirstElement,
                                            pPhrase->pProperties->ulCountOfElements,
                                            FALSE,
                                            &dstrText,
                                            NULL);

							short resValue = (short)pPhrase->pProperties->vValue.intVal;
							if (resValue == 1){
								#ifdef debugMsg
									cout << "Resonation On" << endl;
								#endif
								voiceMe->setResonateFlag(true);
							} else {
								#ifdef debugMsg
									cout << "Resonation Off" << endl;
								#endif
								voiceMe->setResonateFlag(false);
							}

						//Quarter Tone Change Voice Command
						} else if ((0 == wcscmp(L"QTONECHANGE", pPhrase->Rule.pszName)) && (0 == wcscmp(L"QTONEVAL", pPhrase->pProperties->pszName))) {
							hr = cpResult->GetText(pPhrase->pProperties->ulFirstElement,
                                            pPhrase->pProperties->ulCountOfElements,
                                            FALSE,
                                            &dstrText,
                                            NULL);

							short qToneValue = (short)pPhrase->pProperties->vValue.intVal;
							if (qToneValue == 1){
								#ifdef debugMsg
									cout << "Quarter Tones On" << endl;
								#endif
								voiceMe->setQuarterToneFlag(true);
							} else {
								#ifdef debugMsg
									cout << "Quarter Tones Off" << endl;
								#endif
								voiceMe->setQuarterToneFlag(false);
							}

						//Vibrato Change Voice Command
						} else if ((0 == wcscmp(L"VIBCHANGE", pPhrase->Rule.pszName)) && (0 == wcscmp(L"VIBVALUE", pPhrase->pProperties->pszName))) {
							hr = cpResult->GetText(pPhrase->pProperties->ulFirstElement,
                                            pPhrase->pProperties->ulCountOfElements,
                                            FALSE,
                                            &dstrText,
                                            NULL);

							short vibValue = (short)pPhrase->pProperties->vValue.intVal;
							if (vibValue == 1){
								#ifdef debugMsg
									cout << "Vibrato On" << endl;
								#endif
								voiceMe->setVibratoFlag(true);
							} else {
								#ifdef debugMsg
									cout << "Vibrato Off" << endl;
								#endif
								voiceMe->setVibratoFlag(false);
							}

						//Volume Change Voice Command
						} else if ((0 == wcscmp(L"VOLCHANGE", pPhrase->Rule.pszName)) && (0 == wcscmp(L"VOLVALUE", pPhrase->pProperties->pszName))) {
							hr = cpResult->GetText(pPhrase->pProperties->ulFirstElement,
                                            pPhrase->pProperties->ulCountOfElements,
                                            FALSE,
                                            &dstrText,
                                            NULL);

							short volValue = (short)pPhrase->pProperties->vValue.intVal;

							#ifdef debugMsg
								cout << "Volume - " << volValue << endl;
							#endif

							voiceMe->volumeSlider->setValue(volValue);

						//Mute Change Voice Command
						} else if ((0 == wcscmp(L"MUTECHANGE", pPhrase->Rule.pszName)) && (0 == wcscmp(L"MUTEVAL", pPhrase->pProperties->pszName))) {
							hr = cpResult->GetText(pPhrase->pProperties->ulFirstElement,
                                            pPhrase->pProperties->ulCountOfElements,
                                            FALSE,
                                            &dstrText,
                                            NULL);

							short muteValue = (short)pPhrase->pProperties->vValue.intVal;
							if (muteValue == 1){
								#ifdef debugMsg
									cout << "Muted" << endl;
								#endif
								voiceMe->setVolumeMute(true);
							} else if (muteValue == 0){
								#ifdef debugMsg
									cout << "Unmuted" << endl;
								#endif
								voiceMe->setVolumeMute(false);
							}

						//SoundFont Change Voice Command
						} else if ((0 == wcscmp(L"SFCHANGE", pPhrase->Rule.pszName)) && (0 == wcscmp(L"SFVAL", pPhrase->pProperties->pszName))) {
							hr = cpResult->GetText(pPhrase->pProperties->ulFirstElement,
                                            pPhrase->pProperties->ulCountOfElements,
                                            FALSE,
                                            &dstrText,
                                            NULL);

							short sfValue = (short)pPhrase->pProperties->vValue.intVal;
							if (sfValue == 5){
								#ifdef debugMsg
									cout << "Load Other SoundFont" << endl;
								#endif
								voiceMe->loadSoundFontPressed();
							} 

						//Effects Toggle Voice Command
						} else if ((0 == wcscmp(L"EFFCHANGE", pPhrase->Rule.pszName)) && (0 == wcscmp(L"EFFVAL", pPhrase->pProperties->pszName))) {
							hr = cpResult->GetText(pPhrase->pProperties->ulFirstElement,
                                            pPhrase->pProperties->ulCountOfElements,
                                            FALSE,
                                            &dstrText,
                                            NULL);

							short effVal = (short)pPhrase->pProperties->vValue.intVal;
							if (effVal == 1){
								#ifdef debugMsg
									cout << "Effects On" << endl;
								#endif
								voiceMe->setEffectsFlag(true);
							} else {
								#ifdef debugMsg
									cout << "Effects Off" << endl;
								#endif
								voiceMe->setEffectsFlag(false);
							}

						//Chorus Change Voice Command
						} else if ((0 == wcscmp(L"CHORUSCHANGE", pPhrase->Rule.pszName)) && (0 == wcscmp(L"CHORVAL", pPhrase->pProperties->pszName))) {
							hr = cpResult->GetText(pPhrase->pProperties->ulFirstElement,
                                            pPhrase->pProperties->ulCountOfElements,
                                            FALSE,
                                            &dstrText,
                                            NULL);

							short chorusVal = (short)pPhrase->pProperties->vValue.intVal;
							voiceMe->chorusDial->setValue(chorusVal);

						//Reverb Change Voice Command
						} else if ((0 == wcscmp(L"REVERBCHANGE", pPhrase->Rule.pszName)) && (0 == wcscmp(L"REVVAL", pPhrase->pProperties->pszName))) {
							hr = cpResult->GetText(pPhrase->pProperties->ulFirstElement,
                                            pPhrase->pProperties->ulCountOfElements,
                                            FALSE,
                                            &dstrText,
                                            NULL);

							short revVal = (short)pPhrase->pProperties->vValue.intVal;
							voiceMe->reverbDial->setValue(revVal);
						}
						
						if (pPhrase) ::CoTaskMemFree(pPhrase);
					} 
				} else {
					cout << "Damn" << endl;
				}
			} else {
				cout << "Shit" << endl;
			}
        }
        ::CoUninitialize();
    } else {
		cout << "WTF" << endl;
	}
	return NULL;
}

int findInstNumber(const char *){
	return 0;
}

void MainWindowImpl::voiceToggle(){
	voiceCmdActive = !voiceCmdActive;

	if (voiceCmdActive == true){
		startVoiceRecog();
		voiceLbl->setText("ON");
	} else {
		voiceLbl->setText("OFF");
	}
}
#else
void MainWindowImpl::voiceToggle(){}
#endif
