#include "StdAfx.h"
#include "devnotification.h"

#ifdef devnotification
/****************************************************************************************\
* Device Notification Variables			  											     *
\****************************************************************************************/	
static HDEVNOTIFY *hDevNotify;
bool ourDevice;
MainWindowImpl *devMe;

/****************************************************************************************\
* Device Notification Functions			  											     *
\****************************************************************************************/	
LRESULT bDevNotify( HDEVNOTIFY hDevNotify)
{
    /* temporarily stores Windows HID Class GUID */
    DEV_BROADCAST_DEVICEINTERFACE NotificationFilter;	/* un/plug notification filter */

    /* Set up device notification (i.e. plug or unplug of HID Devices) */

    /* 2) clear the notification filter */
    ZeroMemory( &NotificationFilter, sizeof(NotificationFilter));

    /* 3) assign the previously cleared structure with the correct data
	so that the application is notified of HID device un/plug events */
    NotificationFilter.dbcc_size = sizeof(DEV_BROADCAST_DEVICEINTERFACE);
    NotificationFilter.dbcc_devicetype = DBT_DEVTYP_DEVICEINTERFACE;
    NotificationFilter.dbcc_classguid = GUID_DEVINTERFACE_USB_DEVICE;


    /* 4) register device notifications for this application */
    hDevNotify = RegisterDeviceNotification(	winId(),
                                                &NotificationFilter,
                                                DEVICE_NOTIFY_WINDOW_HANDLE );

    /* 5) notify the calling procedure if the HID device will not be recognized */
    if(!hDevNotify)
        return FALSE;

    return TRUE;

}

void midiConnectOnAttach(){
    unsigned long    iNumDevs, i;
    MIDIINCAPS     mic;
    QString devName, devID, devListName;
    ourDevice = FALSE;

    devMe = getWindowPointer();

    //clear the combo box
    devMe->midiComboBox->clear();

    // Get the number of MIDI In devices in this computer
    iNumDevs = midiInGetNumDevs();

    // Go through all of those devices, displaying their names
    for (int i = 0; i < iNumDevs; i++)
    {
        // Get info about the next device
        if (!midiInGetDevCaps(i, &mic, sizeof(MIDIINCAPS)))
        {
            // Display its Device ID and name
            std::wcout << "Device " << i << ":" << mic.szPname;
            cout << " - wPid: "  << mic.wPid << " - wMid: " << mic.wMid << "\n";

            devName = QString::fromUtf16((ushort*)mic.szPname);
            devID = QString::number(i);

            devListName = devID;
            devListName.append(" - ");
            devListName.append(devName);

            devMe->midiComboBox->addItem(devListName);

            if (!(err = midiInOpen(&handle, i, (DWORD)midiCallback, 0, CALLBACK_FUNCTION)))
            {
                cout << "MIDI Device " << i << " Open..\n";
                /* Store pointer to our input buffer for System Exclusive messages in MIDIHDR */
                midiHdr.lpData = (LPSTR)&SysXBuffer[0];

                /* Store its size in the MIDIHDR */
                midiHdr.dwBufferLength = sizeof(SysXBuffer);

                /* Flags must be set to 0 */
                midiHdr.dwFlags = 0;

                /* Prepare the buffer and MIDIHDR */
                err = midiInPrepareHeader(handle, &midiHdr, sizeof(MIDIHDR));
                if (!err)
                {
                    cout << "MIDI Header prepared..\n";
                    /* Queue MIDI input buffer */
                    err = midiInAddBuffer(handle, &midiHdr, sizeof(MIDIHDR));
                    if (!err)
                    {
                        cout << "MIDI Buffer added..\n";
                        /* Start recording Midi */
                        err = midiInStart(handle);
                        if (!err)
                        {
                            devMe->connectLbl->setText("MIDI Device Connected");
                            midiDeviceID = i;
                            midiConnected = TRUE;
                            devMe->unclaimButton->setText("Disconnect");
                            cout << "MIDI Input Device " << midiDeviceID << " connected.\n";
                        }
                    }
                }
            }

            if (!(err = midiOutOpen(&outHandle, i, NULL, 0, CALLBACK_NULL)))
            {
                // Store pointer to our input buffer for System Exclusive messages in MIDIHDR
                midiOutHdr.lpData = (LPSTR)&outputBuffer[0];

                // Store its size in the MIDIHDR
                midiOutHdr.dwBufferLength = sizeof(outputBuffer);

                // Flags must be set to 0
                midiOutHdr.dwFlags = 0;

                // Prepare the buffer and MIDIHDR
                err = midiOutPrepareHeader(outHandle, &midiOutHdr, sizeof(MIDIHDR));
                if (!err)
                {
                    cout << "MIDI Out Header prepared..\n";
                    midiDeviceID = i;
                    cout << "MIDI Output Device " << midiDeviceID << " connected.\n";

                    union {
                        DWORD dwData;
                        BYTE bData[4];
                    } u;

                    u.bData[0] = 0xe0;
                    u.bData[1] = 0xF4;   //code--dataBuffer[2] at pic
                    u.bData[2] = 0xF4;   //value---dataBuffer[3] at pic
                    u.bData[3] = 0x00;

                    err = midiOutShortMsg(outHandle, u.dwData);

                    if (err == MMSYSERR_NOERROR) {
                        cout << "Transfer ok\n";
                    } else if (err == MIDIERR_BADOPENMODE) {
                        cout << "The application sent a message without a status byte to a stream handle.\n";
                    } else if (err == MIDIERR_NOTREADY) {
                        cout << "The hardware is busy with other data.\n";
                    } else if (err == MMSYSERR_INVALHANDLE) {
                        cout << "The specified device handle is invalid.";
                    } else {
                        cout << "Transfer failed #: " << err << "\n";
                    }
                    Sleep(10);
                }

            }
        }
        if (ourDevice == FALSE) {
            cout << "ourDevice false\n";
            midiInReset(handle);
            midiInClose(handle);
            midiInUnprepareHeader(handle, &midiHdr, sizeof(MIDIHDR));
            cout << "MIDI Input Device " << i << " closed.\n";

            midiOutReset(outHandle);
            midiOutClose(outHandle);
            midiOutUnprepareHeader(outHandle, &midiOutHdr, sizeof(MIDIHDR));
            cout << "MIDI Output Device " << i << " closed.\n";
        } else if (ourDevice == TRUE) {
            sustain(on);
            cout << "ourDevice true\n";
            break;
        }
    }
}

void midiDisconnectOnRemove(){
    midiInReset(handle);
    midiInClose(handle);
    midiInUnprepareHeader(handle, &midiHdr, sizeof(MIDIHDR));
    cout << "midi in closed\n";

    midiOutReset(outHandle);
    midiOutClose(outHandle);
    midiOutUnprepareHeader(outHandle, &midiOutHdr, sizeof(MIDIHDR));
    cout << "midi out closed\n";
}

#endif
