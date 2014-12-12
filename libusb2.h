#ifndef LIBUSB2_H
#define LIBUSB2_H

#include "mainwindowimpl.h"
//#include "libwdi.h"



#ifdef libusb
void *usb_check_thread( void *ptr );
void setupUsb();
int closeLibusb();
void sendLibusbData(unsigned char, unsigned char);

#ifdef windows64
BOOL isLibusbConnected();
#else
bool isLibusbConnected();
#endif



#ifdef windows
void LIBUSB_CALL readUsbCallback(libusb_transfer*);
#else
void readUsbCallback(libusb_transfer*);
#endif

#endif

#endif
