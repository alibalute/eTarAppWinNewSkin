#include "StdAfx.h"
#include <QApplication>
#include "mainwindowimpl.h"
#include <QBitmap>
#include <qsplashscreen.h>

#ifdef virtualEtar
    #include "virtual.h"
    #include "helpwindow.h"
#endif

#ifdef devnotification
#include <Dbt.h>
#include <tchar.h>
bool myEventFilter(void * message, long * result);
#endif

MainWindowImpl *me2;

#ifdef virtualEtar
    Virtual *myVirtualGui;
    helpwindow *myHelpWindow;
#endif

FILE *helpFile;
char *doNotView = new char[1];
bool doNotViewHelp = false;

int main(int argc, char ** argv)
{

    QApplication app( argc, argv );
	QPixmap pixmap("./balute.png");
    QSplashScreen splash(pixmap);
	splash.show();

#ifdef computer

#ifdef virtualEtar
    //opens the helpscreen text file
	#ifdef macosx
		#ifdef freeVersion
			helpFile = fopen("vTar Lite.app/Contents/Resources/helpscreen.vtar", "r");
		#else
            helpFile = fopen("eTarApp.app/Contents/Resources/helpscreen.vtar", "r");
		#endif
	#elif defined ubuntu
		#ifdef freeVersion
			helpFile = fopen("/usr/share/vTar Lite/Data/helpscreen.vtar", "r");
		#else
			helpFile = fopen("/usr/share/vTar/Data/helpscreen.vtar", "r");
		#endif
	#else
                helpFile = fopen("/home/balute/helpscreen.vtar", "r");
	#endif

    if (helpFile != NULL){
        fread(doNotView, 1, 1, helpFile);

        //if file had a '0', show help screen. if '1', do not.
        if (*doNotView == '0'){
            doNotViewHelp = false;
        } else if (*doNotView == '1') {
            doNotViewHelp = true;
        }
        fclose(helpFile);
    } else {
	#ifdef withConsole
        cout << "File not opened\n";
	#endif
    }

    if (doNotViewHelp == false){
	#ifdef windows
        myVirtualGui = new Virtual(0, Qt::MSWindowsFixedSizeDialogHint);
	#else
        myVirtualGui = new Virtual(0, 0);
	#endif

        myVirtualGui->setAttribute( Qt::WA_DeleteOnClose );
        myVirtualGui->setGeometry(4,25,978,461);

	#ifdef windows
        myHelpWindow = new helpwindow(0, Qt::MSWindowsFixedSizeDialogHint);
	#else
        myHelpWindow = new helpwindow(0, 0);
        myHelpWindow->setMaximumSize(437, 651);
        myHelpWindow->setMinimumSize(437, 651);
	#endif

        myHelpWindow->show();
    } else {
	#ifdef windows
        myHelpWindow = new helpwindow(0, Qt::MSWindowsFixedSizeDialogHint);
	#else
        myHelpWindow = new helpwindow(0, 0);
        myHelpWindow->setMaximumSize(437, 651);
        myHelpWindow->setMinimumSize(437, 651);
	#endif

	#ifdef windows
        myVirtualGui = new Virtual(0, Qt::MSWindowsFixedSizeDialogHint);
	#else
        myVirtualGui = new Virtual(0, 0);
	#endif
        myVirtualGui->setAttribute( Qt::WA_DeleteOnClose );
        myVirtualGui->setGeometry(4,25,978,461);
        myVirtualGui->show();
    }
#else
	QBitmap mask("./images/mask.png");
	//MainWindowImpl win(0, Qt::CustomizeWindowHint | Qt::FramelessWindowHint); //Qt::CustomizeWindowHint hides the window title bar
#ifdef windows
	MainWindowImpl win(0, Qt::CustomizeWindowHint |  Qt::WindowTitleHint |  Qt::WindowMaximizeButtonHint |  Qt::WindowMinimizeButtonHint);//MSWindowsFixedSizeDialogHint
#elif defined macosx
	MainWindowImpl win(0, Qt::CustomizeWindowHint |  Qt::WindowTitleHint |  Qt::WindowMaximizeButtonHint |  Qt::WindowMinimizeButtonHint);//MSWindowsFixedSizeDialogHint
#else
	MainWindowImpl win(0, 0);
    win.setMaximumSize(600, 385);
    win.setMinimumSize(600, 385);
#endif
	me2 = &win;

	#ifdef tabletApp
		win.showFullScreen();
	#else
		win.showMaximized();
	#endif

	//win.setMask(mask);
	
	splash.finish(&win);
#endif

#else //if not computer
	#ifdef synthApp
		MainWindowImpl win(0, Qt::CustomizeWindowHint); //Qt::CustomizeWindowHint hides the window title bar
		win.showMaximized(); //showMaximized opens it to the full size of the screen
	#endif
#endif
    app.connect( &app, SIGNAL( lastWindowClosed() ), &app, SLOT( quit() ) );
    return app.exec();
}


#ifdef devnotification
int i = 0;

bool myEventFilter(void * msg, long * result) {
    MSG * m = static_cast<MSG *>(msg);
    if (m->message == WM_DEVICECHANGE) {
        std::cout << "winmm\n";
        std::cout << (LOWORD(m->lParam)) << "\n";
        //me2->midiConnectOnAttach();
    }
    switch (LOWORD(m->wParam))
    {	//device arrival
    case DBT_DEVICEARRIVAL:
        //Sleep(1000);
        me2->midiConnectOnAttach();
        std::cout << "ARRIVED\n";
        break;

    case DBT_DEVICEREMOVECOMPLETE:
        i = 0;
        me2->midiDisconnectOnRemove();
        std::cout << "REMOVED\n";
        break;

    case DBT_DEVNODES_CHANGED:
        std::cout << i << "\n";

        if (i == 2){
            //i = 0;
            //me2->midiConnectOnAttach();
        } else {
            i++;
        }
        break;
    }
    return false;
}
#endif

