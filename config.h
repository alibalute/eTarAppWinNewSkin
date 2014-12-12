#ifndef CONFIG_H
#define CONFIG_H

/*************************************************\
 * Platform Flags					             *
\*************************************************/
//#define windows64               //if on 64-bit windows
#define windows32				//if on 32-bit windows
//#define ubuntu				//if on ubuntu
//#define ubuntu_dev
//#define macosx              //if on mac
//#define overo					//if on overo
//#define mini2440              //if on mini2440
//#define mini6410              //if on mini6410

//App Type
#define synthApp
//#define virtualEtar

//#define tabletApp

//Free / Pro
//#define freeVersion
//#define withConsole

//SMTP Enable
#define smtp_en

//Sequencer Enable
//#define sequencer

//Pattern Enable
#define patterns

//Debugging
//#define debugTools
//#define debugMsg

/*************************************************\
 * Configuration Flags                            *
\*************************************************/
#ifdef windows32
	#define computer
	#define windows
    //#define useJack

	#ifdef smtp_en
		#define win_smtp
	#endif

	#ifdef synthApp
		#define bt_en
		#define bt_win
		#define winmm_lib
	#endif
#endif

#ifdef windows64
	#define computer
	#define windows
	//#define useJack

	#ifdef smtp_en
		#define win_smtp
	#endif

	#ifdef synthApp
		#define bt_en
		#define bt_win
		#define libusb 
	#endif
#endif

#ifdef ubuntu
    #define computer
    #define linux_app

	#ifdef smtp_en
		#define linux_smtp
	#endif
	
	#ifdef synthApp
        #define libusb
        #define bt_en
        #define bt_linux
	#endif
#endif

#ifdef ubuntu_dev
    #define computer
    #define linux_app

	#ifdef smtp_en
		#define linux_smtp
	#endif

	#ifdef synthApp
		#define libusb
		#define bt_en
		#define bt_linux
	#endif
#endif

#ifdef macosx
    #define computer

    #ifdef smtp_en
		#define linux_smtp
	#endif

    #ifdef synthApp
        #define libusb
        #define bt_en
        #define bt_mac
    #endif
#endif

#ifdef overo
	#define libusb
#endif

#ifdef mini2440
	#define mini
	#define libusb
#endif

#ifdef mini6410
	#define mini
	#define libusb
        #define bt_en
        #define bt_linux
        #define bt_mini
#endif



/*************************************************\
 * Common Includes					             *
\*************************************************/


#include <QWidget>
#include <QListWidgetItem>
#include <QFileDialog>
#include <QDebug>
#include <QPainter>
#include <QTimer>
#include <QTextEdit>
#include <qdatetime.h>
#include <qtextstream.h>
#include <qpointer.h>
#include <qvector.h>
#include <qmessagebox.h>
#include <qlistwidget.h>
#include <qwhatsthis.h>

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <iostream>
#include <pthread.h>


using namespace std;

#ifdef windows
	//#include <windows.h> //changed to include winsock2.h instead of winsock.h
    #include <time.h>
#else
    #include <sys/time.h>
    #include <sys/stat.h>
    #include <sys/types.h>
#endif

#ifdef mini
        //#include "/home/balute/setup-scripts/build/tmp-angstrom_2008_1/sysroots/armv4t-angstrom-linux-gnueabi/usr/include/fluidsynth.h"
        //#include "/home/balute/setup-scripts/build/tmp-angstrom_2008_1/sysroots/armv4t-angstrom-linux-gnueabi/usr/include/libusb-1.0/libusb.h"
        #include <fluidsynth.h>
        #include <signal.h>
        #include <libusb-1.0/libusb.h>
#elif defined windows 
	#include <fluidsynth.h>
	#include <signal.h>
	//#include <libusb.h>
	
#else
    #include "/Users/Balute/Desktop/FluidSynth/fluidsynth-1.1.6/include/fluidsynth.h"
    #include <signal.h>
#ifdef libusb
    #include <libusb-1.0/libusb.h>
#endif
#endif

#endif
