#ifndef BLUETOOTH_H
#define BLUETOOTH_H
#include "mainwindowimpl.h"

#ifdef bt_win
    #include <initguid.h>
    #include <winsock2.h>
    #include <ws2bth.h>
    #include <strsafe.h>

    void connect_to_bt(ULONGLONG remoteAddress);
    void *bt_check_thread(void *);
    void process_bt_data(unsigned int btStatus, unsigned int btParam1, unsigned int btParam2, int sPos);
    void btNameToAddr(IN const char * pszRemoteName, OUT BTH_ADDR * pRemoteBthAddr);
    void start_winsock();
    void sendBtData(unsigned char, unsigned char, int);
    void closeBt();

	SOCKET getConfigSocket(int);

    bool btConnected(int);
    bool winsockActive();


	START_STOP getSSElement(int);
#elif defined bt_linux
    #include <stdio.h>
    #include <unistd.h>
    #include <fcntl.h>
    #include <sys/types.h>
    #include <sys/socket.h>
    #include <bluetooth/bluetooth.h>
    #include <bluetooth/rfcomm.h>
    #include <bluetooth/hci.h>
    #include <bluetooth/hci_lib.h>

    void connectToLinuxBt(char*);
    void disconnectFromLinuxBt();
    void *btLinux_check_thread(void *);
    void process_btLinux_data(unsigned int btStatus, unsigned int btParam1, unsigned int btParam2);
    void sendBtLinuxData(unsigned char, unsigned char);
    bool btLinuxConnected();
    void findBtLinuxDevices();
    int btLinuxNameToAddr(QString);

	

#elif defined bt_mac
    void processMacBt(unsigned char, unsigned char, unsigned char, int);
#endif

int numOfDevices();

#endif
