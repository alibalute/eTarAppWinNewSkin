#include "StdAfx.h"
#include "libusb2.h"
#include "recording.h"
#include "conversion.h"
#include "freqtable.h"
#include "scale.h"
#include "vibrato.h"
#include "settings.h"

#ifndef windows
#include <libusb-1.0/libusb.h>
#endif

#ifdef windows64
#include <newdev.h>
#include <SetupAPI.h>

#include "libwdi.h"
#endif


#ifdef libusb //if using libusb
/*************************************************\
 * LibUSB Variables                              *
\*************************************************/
//driver variables and defines

#ifdef windows64
#define DEFAULT_DIR ".\\drivers"
#define INF_NAME
char extraction_path[MAX_PATH] = DEFAULT_DIR;
char deviceCurrentDriver[100];
#endif

libusb_context *ctx = NULL; 				// A libusb session
bool libusbConnect = false;
libusb_transfer* tmpTransfer;				// our transfer
libusb_device_handle *devhandle = NULL;		// Handle to our device
pthread_t usb_thread;						// usb thread

//data processing variables
START_STOP ss;
bool alreadyAttached = false;
unsigned char mydata[4];					// Data received
unsigned char getData[4];
int transcount = 0;							// How much was received

unsigned int noteNumberIn24, newNoteNumber, channel, noteNumber, velocity, \
	pitchBend, currentFret, previousFret, difference, traceNum, adcFretAverage, \
        fretBarMax, vBend;
unsigned int newPitchBend = 8192;
double Delta_f, InputVoltage;
int vibValue;

fluid_synth_t *libusbSynth;
MainWindowImpl *libusbMe;

struct timeval timeout;

bool libusbResonate = false;
bool libusbEventNoteOn = false;
bool libusbEventNoteOff = false;

/*****************************************************************************************\
 * LibUSB Functions																		  *
\*****************************************************************************************/
/***************************************************************\
* Name: *usb_check_thread(void*)							    *
* Parameters: void* ptr - Pointer to Start/Stop Structure	    *
* Description: This function is the function that runs in a     *
* background thread. It polls the USB port for events and	    *
* handles any incoming data using libusb_handle_events()	    *
\***************************************************************/
void *usb_check_thread(void* ptr)
{
    while (((START_STOP*)ptr)->end == false)
    {
#ifdef windows
        libusb_handle_events(ctx);
        //libusb_handle_events(NULL);

        Sleep(1);
#else
        gettimeofday(&timeout, NULL);
        timeout.tv_usec += 3000000;
        libusb_handle_events_timeout(ctx, &timeout);
        usleep(1000);
#endif
    }
    return NULL;
}

/***************************************************************\
* Name: readUsbCallback(libusb_transfer*)					    *
* Parameters: libusb_transfer* transfer - The LibUSB Transfer   *
* Structure containing data from USB event					    *
* Description: This function is the callback function that	    *
* is called by libusb_handle_events(). Everytime the USB port   *
* receives data from the eTar this funtion is invoked.		    *
\***************************************************************/
#ifdef windows
void CALLBACK readUsbCallback(libusb_transfer* transfer)
#else
        void readUsbCallback(libusb_transfer* transfer)
#endif
{
    QString tmpNum;
    if (transfer->actual_length > 0)
    {
        libusbSynth = getActiveSynth();
        libusbMe = getWindowPointer();

        if (transfer->buffer[0] == 0x9) {
            //note on event
            noteNumber = transfer->buffer[2];
            velocity = transfer ->buffer[3];

            channel = transfer->buffer[1]&0x0F;
            if (channel == 2){
                libusbResonate = true;
            } else {
                libusbResonate = false;
            }

            libusbEventNoteOn = true;
        } else if (transfer->buffer[0] == 0x8) {
            //note off event
            noteNumber = transfer->buffer[2];
            velocity = transfer ->buffer[3];

            channel = transfer->buffer[1]&0x0F;
            if (channel == 2){
                libusbResonate = true;
            } else {
                libusbResonate = false;
            }

            libusbEventNoteOff = true;
        } else if(transfer->buffer[0] == 0xE)  {
            if (libusbEventNoteOn == true){
                pitchBend = (transfer->buffer[2] | transfer->buffer[3] << 8);

                if (pitchBend == 0x2000){
                    channel = 0;
                } else if (pitchBend == 0x2800){
                    channel = 1;
                }

                noteNumberIn24 = get24NoteNumber(noteNumber, pitchBend);
                if (scaleOn(0) == true) {
                    noteNumberIn24 = quantizeToScale(noteNumberIn24, 0);
                }

                newPitchBend = getPitchBend(noteNumberIn24, 0); //changes pitch bend according to frequency table
                newNoteNumber = get12NoteNumber(noteNumberIn24); //converts note number from 24-scale to 12-scale

#ifndef mini6410
                if (recordingOn() == true && libusbResonate == false) {
                    writeNoteOn(newNoteNumber, velocity, 0);
                    writePitchBend(newPitchBend, 0);
                }
#endif

                fluid_synth_noteon(libusbSynth, channel, newNoteNumber, velocity);
                fluid_synth_pitch_bend(libusbSynth, channel, newPitchBend);

                libusbMe->consoleNoteOnEvent(newNoteNumber, velocity, channel);
                libusbMe->consolePitchBendEvent(newNoteNumber, channel, newPitchBend);

                libusbEventNoteOn = false;
            } else if (libusbEventNoteOff == true){
                pitchBend = (transfer->buffer[2] | transfer->buffer[3] << 8);

                if (pitchBend == 0x2000){
                    channel = 0;
                } else if (pitchBend == 0x2800){
                    channel = 1;
                }

                noteNumberIn24 = get24NoteNumber(noteNumber, pitchBend);
                if (scaleOn(0) == true) {
                    noteNumberIn24 = quantizeToScale(noteNumberIn24, 0);
                }

                newPitchBend = getPitchBend(noteNumberIn24, 0); //changes pitch bend according to frequency table
                newNoteNumber = get12NoteNumber(noteNumberIn24); //converts note number from 24-scale to 12-scale

#ifndef mini6410
                if (recordingOn() == true && libusbResonate == false) {
                    writeNoteOff(newNoteNumber, velocity, 0);
                }
#endif

                fluid_synth_noteoff(libusbSynth, channel, newNoteNumber);
                libusbMe->consoleNoteOffEvent(newNoteNumber, channel);

                libusbEventNoteOff = false;
            } else {
                vBend = transfer->buffer[2] | (transfer->buffer[3] << 8);
                vBend = vBend / 2;

                if (vBend == 0x2000){
                    fluid_synth_pitch_bend(libusbSynth, 0, vBend);
                } else if (vBend == 0x2800){
                    fluid_synth_pitch_bend(libusbSynth, 1, vBend);
                }
            }
        } else if(transfer->buffer[0] == 0xB) { //sustained effect control change
            //buffer[1] = channel, buffer[2] = control number, buffer[3] = control value
            if (transfer->buffer[2] == 0x40){
                cout << "Control Message (Synth Pedal)\n";
                for (int x = 0; x < 4; x++){
                    fluid_synth_cc(libusbSynth, x, transfer->buffer[2], transfer->buffer[3]);
                }
            } else if (transfer->buffer[2] == 0x78){
                libusbMe->consoleWriteStatus("Staccato");

                for (int x = 0; x < 16; x++){
                    fluid_synth_cc(libusbSynth, x, transfer->buffer[2], 0);
                }
            } else if (transfer->buffer[2] == 0x07){
                tmpNum.setNum(transfer->buffer[3]);
                libusbMe->consoleWriteStatus("Volume Changed to " + tmpNum);

                for (int x = 0; x < 4; x++){
                    fluid_synth_cc(libusbSynth, x, transfer->buffer[2], transfer->buffer[3]);
                }

                libusbMe->volumeSlider->setValue(transfer->buffer[3] / 12);
            }
        } else if (transfer->buffer[0] == 0x4) {
            vibValue = getVibratoValue();
            unsigned int accel_z = (transfer->buffer[2] | transfer->buffer[3] << 8);
            InputVoltage=((double)accel_z*3.3)/1024;
            Delta_f = DetectVibrato(InputVoltage);
            if (abs((int)Delta_f)>0){
#ifndef mini6410
                libusbMe->vibratoLbl->setText("Vibrato ON");
#endif
                fluid_synth_pitch_bend(libusbSynth, channel, newPitchBend+(Delta_f*(50*vibValue)));
            } else {
#ifndef mini6410
                libusbMe->vibratoLbl->setText("Vibrato OFF");
#endif
            }
        }
    }
    transfer->buffer[0] = 0;
    transfer->buffer[1] = 0;
    transfer->buffer[2] = 0;
    transfer->buffer[3] = 0;
    libusb_submit_transfer(transfer);
}

/***************************************************************\
* Name: setupUsbPressed()									    *
* Parameters: N/A											    *
* Description: This function does two things. It will install	*
* the appropriate driver if necessary, and then attempt to		*
* connect to the eTar using LibUSB. It checks to see if the		*
* correct device is attached and what driver is installed.		*
* If the correct driver is already installed it won't attempt	*
* to reinstall it. If the device is not attached it will not do *
* anything.														*
\***************************************************************/
void MainWindowImpl::setupUsbPressed(){
#ifdef windows64
    char deviceInstanceId[100], devDriverName[100], deviceName[100];
    char *devInstRtn, *devDriverNameRtn;
    char* inf_name = NULL;
    int r = WDI_ERROR_OTHER;
    int i = 0;
    struct wdi_device_info *device = NULL, *myList = NULL;
    struct wdi_options_prepare_driver pd_options = { 0 };
    struct wdi_options_install_driver id_options = { 0 };
    struct wdi_options_create_list testOptions = { 0 };

    //sets the options for the device list to include all devices
    testOptions.list_all = true;
    testOptions.list_hubs = true;
    testOptions.trim_whitespaces = false;

    //gets the window pointer to access GUI
    libusbMe = getWindowPointer();

    //turn off message reporting for libwdi
    wdi_set_log_level(WDI_LOG_LEVEL_NONE);

    //checks if the device is not connected through LibUSB already
    if (isLibusbConnected() == false) {

        //gets the Device Instance ID of the eTar
        devInstRtn = getDeviceInstanceId();
        strcpy(deviceInstanceId, devInstRtn);

        //if the string is not null then the device is attached
        if (deviceInstanceId[0] != '\0') {

            //gets the Device Driver name of the eTar
            devDriverNameRtn = getDeviceDriverName();
            strcpy(devDriverName, devDriverNameRtn);

            //if the current driver is not "WinUSB" then install WinUSB
            if (strcmp(devDriverName, "WinUSB") != 0) {

                //creates a list of all devices attached to the system
                if (wdi_create_list(&myList, (wdi_options_create_list*)&testOptions) == WDI_SUCCESS) {

                    //loops through each device in the list and checks if it is the eTar
                    for (device = myList; device != NULL; device = device->next) {

                        //if the current device has VID = 0x04D8, PID = 0x0059 and is_composite == false
                        //then eTar composite parent has been found
                        if (device->vid == 0x04D8 && device->pid == 0x0059 && device->is_composite == false) {
                            printf("Installing driver for USB device: \"%s\" (%04X:%04X)\n", device->desc, device->vid, device->pid);

                            //replaces spaces with underscores for the .inf filename
                            sprintf(deviceName, "%s", device->desc);
                            while (deviceName[i] != NULL) {
                                if (deviceName[i] == 0x20) {
                                    deviceName[i] = 0x5F;
                                }
                                i++;
                            }

                            //concatonates ".inf" onto the end of the device name with underscores
                            //to create the .inf filename
                            strcat(deviceName, ".inf");
                            inf_name = deviceName;
                            cout << "INF File: " << inf_name << "\n";

                            //prepares driver installation file for 'device', in 'extraction_path' with filename 'inf_name'
                            if (wdi_prepare_driver(device, extraction_path, inf_name, &pd_options) == WDI_SUCCESS) {
                                cout << "Succesfully extracted driver files.\n";
                                cout << "Installing driver. Please wait...\n";

                                //installs driver for 'device' using inf file in 'extraction_path' with filename 'inf_name'
                                if (wdi_install_driver(device, extraction_path, inf_name, &id_options) == WDI_SUCCESS) {
                                    cout << "Driver installed!\n";
                                    //since WinUSB has successfully installed, wait for system to register device and connect
                                    Sleep(5000);
                                    setupUsb();
                                } else {
                                    //if driver installation failed
                                    cout << r << " : " << wdi_strerror(r) << "\n";
                                }
                            } else {
                                //if the driver installation files could not be prepared
                                cout << "Could not extract files\n";
                            }
                            //if eTar was found in device list, break the loop
                            break;
                        }
                    }
                    //destroys list of usb device to free memory
                    wdi_destroy_list(myList);
                } else {
                    //if the usb list failed to create
                    cout << "Wdi_Create_list fail\n";
                }
            } else {
                //if WinUSB is already the active driver, go ahead and connect to eTar
                cout << "WinUSB already installed.\n";
                setupUsb();
            }
        } else {
            //if the device is not attached to the system
            cout << "Device not found.\n";
        }
    } else {
        //if the device is already connected through LibUSB
        cout << "LibUSB already connected.\n";
    }
#else
    if (isLibusbConnected() == false){
        cout << "Setting up LibUSB..\n";
        setupUsb();
    } else {
        cout << "LibUSB already connected.\n";
    }
#endif
}

/***************************************************************\
* Name: setupUsb()											    *
* Parameters: N/A											    *
* Description: When this function is called it will attempt to	*
* connect to a USB device with PID = 0x0059 and VID = 0x04D8.	*
* This is the eTar device. If successful, a USB connection will	*
* be established to transfer data to and from the eTar.			*
\***************************************************************/
void setupUsb(){
    cout << "1" << endl;
    libusb_device **usbList = NULL;
    libusb_device *found = NULL;
    libusb_device **devs = NULL; 	// Pointer to pointer of device, used to retrieve a list of devices
    struct libusb_device_descriptor desc = { 0 };
    cout << "2" << endl;
    struct timeval timeout = { 0, 0 };						// time out. im not sure how timeval is working without time.h
    int r, s, t, q, configVal;
    int CUI1 = 0, CUI2 = 0;								// Return value of the interface claim call
    ssize_t cnt = 0, usbCount = 0;
    cout << "3" << endl;
    libusbMe = getWindowPointer();
    cout << "4" << endl;
    devhandle = NULL;
    tmpTransfer = NULL;
    getData[0] = '\0';
    getData[1] = '\0';
    getData[2] = '\0';
    getData[3] = '\0';
    cout << "5" << endl;
    r = libusb_init(&ctx);
    cout << "6" << endl;
    if(r < 0) {
        cout << "LibUSB Error : Library failed to initalize : Error Code : " << r << "\n";
    } else {
#ifdef computer
        cout << "LibUSB Library initialized\n";

        libusb_set_debug(ctx, 0);

        cout << "LibUSB Debug Set.\n";

        cnt = libusb_get_device_list(ctx, &usbList);

        cout << "LibUSB Device List Created with " << cnt << " items.\n";

        for (usbCount = 0; usbCount < cnt; usbCount++) {
            libusb_device *device = usbList[usbCount];
            libusb_get_device_descriptor(device, &desc);
            if (desc.idProduct == 89 && desc.idVendor == 1240){ //our vendorID and productID
                found = device;
                break;
            } else {
                found = NULL;
            }
        }


        if (devhandle != NULL) {
            cout << "Closing existing device handle.\n";
            libusb_close(devhandle);
        }

        cout << "Opening found device.\n";

        if (found != NULL) {
            int r = libusb_open(found, &devhandle);
            cout << "libusb_open return: " << r << "\n";
        } else {
            devhandle = NULL;
        }

        cout << "Freeing device list.\n";

        libusb_free_device_list(usbList, 1);

        if (devhandle == NULL){
            cout << "Device could not be found\n";
        } else {
            cout << "Device found\n";

            s = libusb_get_configuration(devhandle, &configVal);

            if (s < 0) {
                cout << "Get config error\n";
            } else {
                cout << "Config Value = " << configVal << "\n";
            }

            if (configVal != 1){
                cout << "Configuration not correctly set.\n";

                s = libusb_set_configuration(devhandle , 0x01);
            	
                if (s < 0) {
                    if (s == LIBUSB_ERROR_NOT_FOUND) {
                        cout << "Config: LIBUSB_ERROR_NOT_FOUND - Configuration not found\n";
                    } else if (s == LIBUSB_ERROR_BUSY) {
                        cout << "Config: LIBUSB_ERROR_BUSY - Interfaces currently claimed.\n";
                    } else if (s == LIBUSB_ERROR_NO_DEVICE) {
                        cout << "Config: LIBUSB_ERROR_NO_DEVICE - Device disconnected.\n";
                    } else {
                        cout << "Config Error: " << s << "\n";
                    }
                } else {
                    cout << "Set Configuration okay\n";
                }

            } else {
                cout << "Configuration properly set already.\n";
            }


            CUI1 = libusb_claim_interface(devhandle, 0x0);

            if (CUI1 < 0) {
                if (CUI1 == LIBUSB_ERROR_NOT_FOUND) {
                    cout << "CUI1: LIBUSB_ERROR_NOT_FOUND - Interface does not exist\n";
                } else if (CUI1 == LIBUSB_ERROR_BUSY) {
                    cout << "CUI1: LIBUSB_ERROR_BUSY - Interface already claimed\n";
                } else if (CUI1 == LIBUSB_ERROR_NO_DEVICE) {
                    cout << "CUI1: LIBUSB_ERROR_NO_DEVICE - Device disconnected\n";
                } else {
                    cout << "CUI1 Error: " << CUI1 << "\n";
                }
            } else {
                cout << "Interface 1 Claimed\n";
            }

            CUI2 = libusb_claim_interface(devhandle, 0x1);

            if (CUI2 < 0) {
                if (CUI2 == LIBUSB_ERROR_NOT_FOUND) {
                    cout << "CUI2: LIBUSB_ERROR_NOT_FOUND - Interface does not exist\n";
                } else if (CUI2 == LIBUSB_ERROR_BUSY) {
                    cout << "CUI2: LIBUSB_ERROR_BUSY - Interface already claimed\n";
                } else if (CUI2 == LIBUSB_ERROR_NO_DEVICE) {
                    cout << "CUI2: LIBUSB_ERROR_NO_DEVICE - Device disconnected\n";
                } else {
                    cout << "CUI2 Error: " << CUI2 << "\n";
                }
            } else {
                cout << "Interface 2 Claimed\n";
            }
        }
#else
        cout << "7" << endl;
        //libusb_set_debug(ctx, 3);
        libusb_set_debug(ctx, 0);
        cout << "8" << endl;
        //returns a handle with a particular idVendor/idProduct combination.
        devhandle = libusb_open_device_with_vid_pid(ctx, 0x04D8, 0xF5C9);
        cout << "9" << endl;
        //1 = configuration; the bConfigurationValue of the configuration you wish to activate, or -1 if you wish to put the device in unconfigured state
        libusb_set_configuration(devhandle , 1);
        cout << "10" << endl;
        //Claim an interface on a given device handle.
        CUI1 = libusb_claim_interface(devhandle, 0x0);
        cout << "11" << endl;
        //returns a handle with a particular idVendor/idProduct combination.
        devhandle = libusb_open_device_with_vid_pid(ctx, 0x04D8, 0xF5C9);
        cout << "12" << endl;
        //Claim an interface on a given device handle.
        CUI2 = libusb_claim_interface(devhandle, 0x1);
        cout << "13" << endl;
#endif
    }

    if (devhandle != NULL) {
        //start incoming request thread here, or send first asyncro call

        //Allocate a libusb transfer with a specified number of isochronous packet descriptors. Transfers intended for non-isochronous endpoints (e.g. control, bulk, 		interrupt) should specify an iso_packets count of zero.
        tmpTransfer = libusb_alloc_transfer(0);

        if (tmpTransfer == NULL){
            cout << "Transfer allocation failed.\n";
        } else {
            cout << "Transfer allocation succeeded.\n";
        }

#ifdef mini6410
        //fills the transfer with data
        libusb_fill_bulk_transfer(
                tmpTransfer,					//transfer to populate
                devhandle,						//handle of device
                0x81,							//endpoint
                getData,						//data
                4,								//length of buffer
                readUsbCallback,				//callback function to be invoked
                NULL,							//user data
                0							//timeout in milliseconds
                );
#else
        //fills the transfer with data
        libusb_fill_bulk_transfer(
                tmpTransfer,					//transfer to populate
                devhandle,						//handle of device
                0x81,							//endpoint
                getData,						//data
                4,								//length of buffer
                readUsbCallback,				//callback function to be invoked
                NULL,							//user data
                5000							//timeout in milliseconds
                );
#endif

        cout << "Bulk transfer filled..\n";

        t = libusb_submit_transfer(tmpTransfer);


        if ( t < 0 ){
            if (t == LIBUSB_ERROR_NO_DEVICE) {
                cout << "Submit: Device disconnected\n";
            } else if (t == LIBUSB_ERROR_BUSY) {
                cout << "Submit: Transfer already submitted.\n";
            } else {
                cout << "Submit Error: " << t << "\n";
            }
        } else {
            cout << "Submit transfer okay.\n";
            libusbConnect = true;
        }

        if (isLibusbConnected() == true){

            //initial calibration of the PIC board
            for (int x = 0 ; x < 4 ; x++) {
                mydata[x] = 0x71;
            }

            libusb_bulk_transfer(
                    devhandle,
                    0x01,
                    mydata,
                    4,
                    &transcount,
                    1000
                    );

            cout << "USB Initialized.\nCreating thread..\n";

            // initializing the thread object and creating the thread
            int  iret1;
            ss.end = false;

#ifndef computer     		//if NOT defined
            //thread priority
            struct sched_param parm;
            pthread_attr_t attr;
            pthread_attr_init(&attr);
            parm.sched_priority=30;
            pthread_attr_setschedpolicy(&attr,SCHED_RR); //tried SCHED_FIFO too, not better
            pthread_attr_setschedparam(&attr,&parm);
#endif

            // Create independent threads each of which will execute function
            iret1 = pthread_create(&usb_thread, NULL, usb_check_thread, (void*) &ss);

            if (iret1 != 0){
                if (iret1 == EINVAL){
                    cout << "The value specified for the argument is not correct.\n";
                } else if (iret1 == EAGAIN) {
                    cout << "The system didn't have enough resources to create another thread\nor the maximum number of threads for this job has been reached.\n";
                } else if (iret1 == EBUSY) {
                    cout << "The system cannot allow thread creation in this process at this time.\n";
                } else {
                    cout << "pthread_create() not successful.\nError #: " << iret1 << "\n";
                }
            } else if (iret1 == 0 ) {
                cout << "pthread_create() successful.\n";
                cout << "Begin accepting strums..\n";
                libusbMe->profileLoad->setEnabled(true);
                libusbMe->libusbStatus->setText("Connected");
#ifndef mini6410
                libusbMe->curConnectLbl->setText("Connected");
#endif
                synchronizeWithEtar(0);
            }
        } else {
            cout << "LibUSB did not connect properly. Please check if correct driver are installed.\n";
        }
    }
}

/***************************************************************\
* Name: closeUsbPressed()									    *
* Parameters: N/A											    *
* Description: This function does two things. It will first		*
* disconnect from the eTar over LibUSB, and then it will		*
* restore the default windows drivers for the eTar. It checks	*
* if there is an active LibUSB connection and closes it if need *
* be, then it checks if WinUSB is the current driver, and if it	*
* is, it will replace the driver with the default windows one.	*
\***************************************************************/
void MainWindowImpl::closeUsbPressed(){
#ifdef windows64
    char *devInstRtn, *deviceNameRtn;
    char deviceInstanceId[100], deviceDriverName[100];
    HDEVINFO myDeviceList;
    SP_DEVINFO_DATA myDevice;
    SP_DRVINFO_DATA myDriver;
    DWORD dwNum;
    wchar_t *myDevId;
    bool *reqRestart, *reqRestart2;
    int closeLibusbRet;

    //gets the active window pointer for access to the GUI
    libusbMe = getWindowPointer();

    //get the Device Instance ID for the eTar
    devInstRtn = getDeviceInstanceId();
    strcpy(deviceInstanceId, devInstRtn);

    //if the device instance ID is not null, the eTar is attached to the system
    if (deviceInstanceId[0] != '\0') {
        //converts Device Instance ID to WCHAR for use with a function parameter later on
        myDevId = convertCharToWchar(deviceInstanceId);

        //gets the device driver name of the eTar
        deviceNameRtn = getDeviceDriverName();
        strcpy(deviceDriverName, deviceNameRtn);

        //if the Windows Default Drivers are not already installed, attempt to install them
        //the name for the Windows Default Driver is "usbccgp"
        if (strcmp(deviceDriverName, "usbccgp") != 0){

            //only disconnect if LibUSB is already connected
            if (isLibusbConnected() == true) {
                cout << "LibUSB Connected. Attempting to disconnect..";
                //attempt to close the LibUSB connection
                closeLibusbRet = closeLibusb();
                if (closeLibusbRet == 0) {
                    cout << "LibUSB Successfully closed.\n";
                }
            } else if (isLibusbConnected() == false) {
                cout << "LibUSB Disconnected. Continuing with driver installation..\n";
                closeLibusbRet = 0;
            }

            //if the LibUSB connection was successfully closed, it returns 0
            if (closeLibusbRet == 0){
                cout << "LibUSB Handle Closed.\n";
                wcout << "Device Instance ID: " << myDevId << "\n";
                cout << "Driver Name: " << deviceDriverName << "\n";

                //the cbSize members of these structs must be set to the sizeof() the type of struct
                myDevice.cbSize = sizeof(SP_DEVINFO_DATA);
                myDriver.cbSize = sizeof(SP_DRVINFO_DATA);

                //creates a list of all usb devices on the system
                myDeviceList = SetupDiCreateDeviceInfoList(NULL, NULL);

                //if myDeviceList is not INVALID_HANDLE_VALUE, the list successfully created
                if (myDeviceList != INVALID_HANDLE_VALUE) {
                    cout << "SetupDiCreateDeviceInfoList() Success..\n";

                    //fills a SP_DEVINFO_DATA structure with information for the device referred to by the Device Instance ID
                    if (SetupDiOpenDeviceInfo(myDeviceList, myDevId, NULL, 0, (SP_DEVINFO_DATA*)&myDevice) == true){
                        cout << "SetupDiOpenDeviceInfo() Success..\n";

                        //builds a list of drivers that are compatible with the device referred to by myDevice
                        if (SetupDiBuildDriverInfoList(myDeviceList, (SP_DEVINFO_DATA*)&myDevice, SPDIT_COMPATDRIVER) == true) {
                            cout << "SetupDiBuildDriverInfoList() Success..\n";
                            DWORD drvCount = 0;

                            //loops through each driver in the list until GetLastError returns ERROR_NO_MORE_ITEMS or
                            //the correct driver was found
                            while (GetLastError() != ERROR_NO_MORE_ITEMS){

                                //get the driver info for the driver in the driver list at position 'drvCount' and place it into myDriver
                                if (SetupDiEnumDriverInfo(myDeviceList, (SP_DEVINFO_DATA*)&myDevice, SPDIT_COMPATDRIVER, drvCount, (SP_DRVINFO_DATA*)&myDriver) == true){
                                    cout << "SetupDiEnumDriverInfo() Success..\n";

                                    //check if the provider for the current driver in the loop is Microsoft
                                    if (wcscmp(myDriver.ProviderName, L"Microsoft") == 0){
                                        //if it is then this is the driver we want
                                        //break the loop so myDriver contains this driver
                                        wcout << L"Found " << myDriver.ProviderName << L" Driver..\n";
                                        break;
                                    }

                                    //if the desired driver was not found, check the next one
                                    drvCount++;
                                } else {
                                    //if getting the driver info failed
                                    DWORD dw3 = GetLastError();
                                    if (dw3 == ERROR_NO_MORE_ITEMS){
                                        cout << "SetupDiEnumDriverInfo() no items in list\n";
                                    } else {
                                        cout << "SetupDiEnumDriverInfo() failure: " <<  dw3 << "\n";
                                    }
                                }
                            }

                            //after the loop has run, check if it found the correct driver
                            if (wcscmp(myDriver.ProviderName, L"Microsoft") == 0){
                                cout << "Installing driver..\n";
                                //if the provider is Microsoft, install the driver pointed to by 'myDriver' on to the device pointed to by 'myDevice'
                                if (DiInstallDevice(NULL, myDeviceList, (SP_DEVINFO_DATA*)&myDevice, (SP_DRVINFO_DATA*)&myDriver, DIIDFLAG_SHOWSEARCHUI, NULL) == true) {
                                    cout << "DiInstallDevice() Success..\nDefault Windows Drivers restored.\n";
                                } else {
                                    //if the driver installation failed
                                    DWORD dw = GetLastError();
                                    if (dw == ERROR_IN_WOW64) {
                                        cout << "DiInstallDevice() 64-bit error\n";
                                    } else if (dw == ERROR_INVALID_FLAGS) {
                                        cout << "DiInstallDevice() Invalid Flags\n";
                                    } else if (dw == ERROR_ACCESS_DENIED) {
                                        cout << "DiInstallDevice() Access Denied\n";
                                    } else {
                                        cout << "DiInstallDevice() Failure: " << dw << "\n";
                                    }
                                }
                            } else {
                                //if Microsoft Default driver was not found
                                cout << "No driver available.\n";
                            }

                        } else {
                            //if building the compatible driver list failed
                            cout << "SetupDiBuildDriverInfoList() Failure: " << GetLastError() << "\n";
                        }
                    } else {
                        //if opening the device failed
                        cout << "SetupDiOpenDeviceInfo() Failure: " << GetLastError() << "\n";
                    }
                } else {
                    //if creating the device list failed
                    cout << "SetupDiCreateDeviceInfoList() Failure: " << GetLastError() << "\n";
                }
            } else {
                //if LibUSB did not close properly
                cout << "LibUSB did not close properly.\n";
            }
        } else {
            //if correct driver already installed
            cout << "Windows Drivers already installed\n";
        }
    } else {
        //if eTar is not attached to system
        cout << "Device not found.\n";
    }
#else
    int closeLibusbRet;
    if (isLibusbConnected() == true){
        closeLibusbRet = closeLibusb();
        if (closeLibusbRet == 0){
            cout << "LibUSB Closed successfuly.\n";
        } else {
            cout << "LibUSB did not close properly.\n";
        }
    } else if (isLibusbConnected() == false) {
        cout << "LibUSB Already Disconnected.\n";
    }
#endif
}

/***************************************************************\
* Name: closeLibusb()										    *
* Parameters: N/A											    *
* Description: When this function is called it will end the USB	*
* connection to the eTar. It finishes the background USB		*
* thread, and frees all the Libusb transfers and claimed		*
* interfaces.													*
\***************************************************************/
int closeLibusb(){
    int threadRet;
    ss.end = true;									// end the usb thread
    threadRet = pthread_join(usb_thread, NULL);					// join threads?

    if (threadRet == 0) {
        cout << "Thread joined.\n";
        cout << "Closing LibUSB Device...\n";
        libusb_cancel_transfer(tmpTransfer);			// cancel any transfer
        cout << "1..\n";
        libusb_cancel_transfer(tmpTransfer);			// cancel any transfer
        cout << "2..\n";
        libusb_cancel_transfer(tmpTransfer);			// cancel any transfer
        cout << "3..\n";
        libusb_free_transfer(tmpTransfer);				// free up transfer
        cout << "Transfer cancelled..\nTransfer free..\n";
        libusb_release_interface(devhandle, 0x0); 		//----ali	release claim on USB
        cout << "Interface 0 Released..\n";
        libusb_release_interface(devhandle, 0x1); 		//----ali	release claim on USB
        cout << "Interface 1 Released..\n";
        libusb_close(devhandle);						//  \ Clean up the libusb
        cout << "USB Handle Closed...\n";					//  / library
        libusb_exit(ctx);
        libusbConnect = false;
        libusbMe->libusbStatus->setText("Disconnected");
#ifndef mini6410
        libusbMe->curConnectLbl->setText("Disconnected");
#endif
        libusbMe->profileLoad->setEnabled(false);
        ctx = NULL;
        cout << "LibUSB Closed.\n";
        return 0;
    } else {
        cout << "Thread could not be joined. Error: " << threadRet << "\n";
        return 1;
    }
}

/***************************************************************\
* Name: reconnectLibusb()									    *
* Parameters: N/A											    *
* Description: When this function is called it will attempt to	*
* reconnect to the eTar device without installing drivers.		*
* It checks if the deviice is connected and if WinUSB is the	*
* active driver before attempting to reconnect. If the device	*
* is already connected, it will attempt to disconnect first.	*
\***************************************************************/
void MainWindowImpl::reconnectLibusb(){
#ifdef windows64
    int closeRtn;
    char *devInstIdRtn, *devDrvNameRtn;
    char devInstanceId[100], devDrvName[100];

    //get the device instance ID of the eTar
    devInstIdRtn = getDeviceInstanceId();
    strcpy(devInstanceId, devInstIdRtn);

    //if the device isntance ID is not null, the eTar is attached
    if (devInstanceId[0] != '\0') {

        //get the device driver name
        devDrvNameRtn = getDeviceDriverName();
        strcpy(devDrvName, devDrvNameRtn);

        //if the driver is "WinUSB" then attempt to reconnect
        if (strcmp(devDrvName, "WinUSB") == 0){

            //check the status of the LibUSB connection
            if (isLibusbConnected() == true) {
                //if LibUSB is connected, attempt to disconnect
                closeRtn = closeLibusb();

                //if the disconnect was successful, reconnect to eTar
                if (closeRtn == 0){
                    Sleep(1000);
                    setupUsb();
                } else {
                    //if closing the LibUSB connection failed
                    cout << "Could not close LibUSB.\n";
                }
            } else if (isLibusbConnected() == false) {
                //if LibUSB is disconnected, reconnect to eTar
                setupUsb();
            } else {
                //if isLibUsbConnected() returns a strange value
                cout << "LibUSB Connection Dectect Error.\n";
            }
        } else {
            //if the driver is not WinUSB
            cout << "WinUSB not installed.\n";
        }
    } else {
        //if the eTar was not found
        cout << "Device not found.\n";
    }
#else
    int closeRtn;
    //check the status of the LibUSB connection
    if (isLibusbConnected() == true) {
        //if LibUSB is connected, attempt to disconnect
        closeRtn = closeLibusb();

        //if the disconnect was successful, reconnect to eTar
        if (closeRtn == 0){
#ifdef windows
            Sleep(1000);
#else
            usleep(10000);
#endif
            setupUsb();
        } else {
            //if closing the LibUSB connection failed
            cout << "Could not close LibUSB.\n";
        }
    } else if (isLibusbConnected() == false) {
        //if LibUSB is disconnected, reconnect to eTar
        setupUsb();
    } else {
        //if isLibUsbConnected() returns a strange value
        cout << "LibUSB Connection Dectect Error.\n";
    }
#endif
}

/***************************************************************\
* Name: sendLibusbData(unsigned char, unsigned char)		    *
* Parameters: unsigned char tempVal1 - the first byte to send   *
* unsigned char tempVal2 - the second byte to send				*
* Description: This function will accept to unsigned chars and	*
* transfer them to the eTar over the Libusb connection.			*
\***************************************************************/
void sendLibusbData(unsigned char tempVal1, unsigned char tempVal2) {
    mydata[3] = tempVal1; //receivedDataBuffer[3] on pic

    for (int x = 0 ; x < 4 ; x++) {
        if (x != 3){
            mydata[x] = tempVal2;
        }
    }

    if (devhandle != NULL) {
        libusb_bulk_transfer(
                devhandle,
                0x01,
                mydata,
                4,
                &transcount,
                1000
                );
    }
}

#ifdef windows64
/***************************************************************\
* Name: char* getDeviceDriverName()							    *
* Parameters: N/A											    *
* Description: This function will attempt to find the active	*
* driver name for the eTar device if it attached to the sytstem.*
* If the eTar is not attached this function returns a null		*
* string, if it is attached it will return a char* to			*
* the device driver name.										*
\***************************************************************/
char* MainWindowImpl::getDeviceDriverName(){
    char driverName[100];
    struct wdi_device_info *device = NULL, *myList = NULL;
    struct wdi_options_create_list testOptions = { 0 };

    //set options to fill list with all USB devices
    testOptions.list_all = true;
    testOptions.list_hubs = true;
    testOptions.trim_whitespaces = false;

    //turn of message logging for LibWDI
    wdi_set_log_level(WDI_LOG_LEVEL_NONE);

    //create null string
    driverName[0] = '\0';

    //create list of all USB devices on system
    if (wdi_create_list(&myList, (wdi_options_create_list*)&testOptions) == WDI_SUCCESS) {

        //loop through each device in the list
        for (device = myList; device != NULL; device = device->next) {

            //check if the device is the eTar
            if (device->vid == 0x04D8 && device->pid == 0x0059 && device->is_composite == false) {
                //if the device is the eTar, copy the driver name into the variable to return
                strcpy(driverName, device->driver);
            }
        }
        //destroy the usb list to free memory
        wdi_destroy_list(myList);
    } else {
        //if creating the list failed
        cout << "getDeviceDriverName: Wdi_Create_list fail\n";
    }

    //returns either a null string if it could not find the eTar
    //or the driver name for the eTar if it was found
    return driverName;
}

/***************************************************************\
* Name: char* getDeviceInstanceId()							    *
* Parameters: N/A											    *
* Description: This function will attempt to find the device	*
* instance ID for the eTar device if it attached to the sytstem.*
* If the eTar is not attached this function returns a null		*
* string, if it is attached it will return a char* to			*
* the device instance ID.										*
\***************************************************************/
char* MainWindowImpl::getDeviceInstanceId(){
    char deviceInst[100];
    struct wdi_device_info *device = NULL, *myList = NULL;
    struct wdi_options_create_list testOptions = { 0 };

    //set options to fill list with all USB devices
    testOptions.list_all = true;
    testOptions.list_hubs = true;
    testOptions.trim_whitespaces = false;

    //turn off message logging for LibWDI
    wdi_set_log_level(WDI_LOG_LEVEL_NONE);

    //create null string
    deviceInst[0] = '\0';

    //create list of all USB devices on system
    if (wdi_create_list(&myList, (wdi_options_create_list*)&testOptions) == WDI_SUCCESS) {

        //loop through each device in the list
        for (device = myList; device != NULL; device = device->next) {

            //check if the device is the eTar
            if (device->vid == 0x04D8 && device->pid == 0x0059 && device->is_composite == false) {

                //if the device is the eTar, copy the device instance ID into the variable to return
                strcpy(deviceInst, device->device_id);
            }
        }
        //destroy the usb list to free memory
        wdi_destroy_list(myList);
    } else {
        //if creating the list failed
        cout << "getDeviceInstanceId: Wdi_Create_list fail\n";
    }

    //returns either a null string if it could not find the eTar
    //or the device instance ID for the eTar if it was found
    return deviceInst;
}
#endif

/***************************************************************\
* Name: isLibusbConnected()									    *
* Parameters: N/A											    *
* Description: This function will check the state of the Libusb	*
* status flag and return its value.								*
\***************************************************************/
bool isLibusbConnected() {
    if (libusbConnect == true) {
        return true;
    } else {
        return false;
    }
}

#else
void MainWindowImpl::setupUsbPressed(){ }

void MainWindowImpl::closeUsbPressed(){ }
#endif
