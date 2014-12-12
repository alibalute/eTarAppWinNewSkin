#include "StdAfx.h"
#include "helpwindow.h"
#include "virtual.h"

/****************************************************************************************\
* Help Window Variables			  														 *
\****************************************************************************************/	
Virtual *helpVirtual;
FILE *saveHelpFile;

helpwindow *myHelpScreen;
/****************************************************************************************\
* Help Window Constructor, Destructor & Window Pointer Return	  						 *
\****************************************************************************************/	
//constructor
helpwindow::helpwindow(QWidget *parent, Qt::WFlags f)
    : QWidget(parent, f)
{
    setupUi(this);
    myHelpScreen = this;
}

//destructor
helpwindow::~helpwindow()
{

}

//returns pointer to helpscreen window
helpwindow *getHelpPointer(){
    return myHelpScreen;
}

/****************************************************************************************\
* Help Window Functions		  															 *
\****************************************************************************************/	
/***************************************************************\
* Name: closeEvent(QCloseEvent*)								*
* Parameters: *e - close event parameters						*
* Description: The reimplemented close event handler for the 	*
* help screen. IF doNotView checkbox is checked, it saves a '1' *
* to helpscreen.txt, indicating to hide the helpscreen on		*
* startup.														*
\***************************************************************/
void helpwindow::closeEvent(QCloseEvent *e){
    bool isDoNotView = helpwindow::doNotView->isChecked();
    if (isDoNotView == true){
#ifdef macosx
    #ifdef freeVersion
            remove("vTar Lite.app/Contents/Resources/helpscreen.vtar");
            saveHelpFile = fopen("vTar Lite.app/Contents/Resources/helpscreen.vtar", "w");
    #else
            remove("eTarApp.app/Contents/Resources/helpscreen.vtar");
            saveHelpFile = fopen("eTarApp.app/Contents/Resources/helpscreen.vtar", "w");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            remove("/usr/share/vTar Lite/Data/helpscreen.vtar");
            saveHelpFile = fopen("/usr/share/vTar Lite/Data/helpscreen.vtar", "w");
    #else
            remove("/usr/share/vTar/Data/helpscreen.vtar");
            saveHelpFile = fopen("/usr/share/vTar/Data/helpscreen.vtar", "w");
    #endif
#else
        remove("/home/balute/helpscreen.vtar");
        saveHelpFile = fopen("/home/balute/helpscreen.vtar", "w");
#endif
        if (saveHelpFile != NULL){
            fwrite("1", 1, 1, saveHelpFile);
            fclose(saveHelpFile);
        }
    }

    helpVirtual = getVirtualPointer();
    if (helpVirtual->isVisible() == false){
        helpVirtual->show();
    }
}


