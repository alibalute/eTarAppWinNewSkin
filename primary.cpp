#include "StdAfx.h"
#include "mainwindowimpl.h"
#include <fstream>

void MainWindowImpl::setPrimaryDevice(bool isPrimary){
    FILE *pFile;
    QString tmpDev = getPrimaryDevice();
    QString pStr = btDevList->currentText();

    if (tmpDev.compare(pStr) != 0 && isPrimary == true){
        char *pSetting = new char[20];

        QByteArray pBa = pStr.toLocal8Bit();
        pSetting = pBa.data();
#ifdef windows
        pFile = fopen("./pdevice.vtar", "w");
#elif defined macosx
        pFile = fopen("eTarApp.app/Contents/Resources/pdevice.vtar", "w");
#else
        pFile = fopen("/home/balute/pdevice.vtar", "w");
#endif
        fwrite(pSetting, strlen(pSetting), 1, pFile);
        fclose(pFile);

        consoleWriteStatus("Primary Device Changed to " + pStr);
    }
}

QString MainWindowImpl::getPrimaryDevice(){
    fstream pFile;
    char tmpBuffer[100];
    QString currentPrimary;

#ifdef windows
    pFile.open("./pdevice.vtar", fstream::in);
#elif defined macosx
    pFile.open("eTarApp.app/Contents/Resources/pdevice.vtar", fstream::in);
#else
    pFile.open("/home/balute/pdevice.vtar", fstream::in);
#endif

    if (pFile.is_open()){
        pFile.getline(tmpBuffer, 100);
        pFile.close();
        currentPrimary = tmpBuffer;

        return currentPrimary;
    } else {
        QString err("error");

        return err;
    }
}

void MainWindowImpl::setPrimaryBox(QString selDev){
#ifndef mini6410
    QString pDev = getPrimaryDevice();
    if (pDev.compare(selDev) == 0){
        primaryEtar->setChecked(true);
    } else {
        primaryEtar->setChecked(false);
    }
#endif
}
