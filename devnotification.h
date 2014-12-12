#ifndef DEVNOTIFICATION_H
#define DEVNOTIFICATION_H
#include "mainwindowimpl.h"


#ifdef devnotification
#include <Dbt.h>
#include <devguid.h>
#include "C:\WinDDK\7600.16385.1\inc\api\usbiodef.h"
#include <InitGuid.h>

LRESULT bDevNotify( HDEVNOTIFY hDevNotify);
void midiConnectOnAttach();
void midiDisconnectOnRemove();
#endif

#endif
