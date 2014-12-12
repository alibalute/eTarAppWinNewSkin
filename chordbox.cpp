#include "StdAfx.h"
#include "chordbox.h"
#include "virtual.h"

/****************************************************************************************\
* Chord Variables			  															 *
\****************************************************************************************/	
bool isChordBox = false;

chordbox *chordBoxWindow;
Virtual *keyPressPtr;

int curTriadInver = 0, curSevInver = 0, curNinInver = 0;

/****************************************************************************************\
* Chord Functions			  															 *
\****************************************************************************************/	
//constructor
chordbox::chordbox(QWidget *parent, Qt::WFlags f)
    : QWidget(parent, f)
{
    setupUi(this);
    chordBoxWindow = this;
}

//destructor
chordbox::~chordbox()
{
    isChordBox = false;
}

/****************************************************************************************\
* Chord Window Functions			  													 *
\****************************************************************************************/
/***************************************************************\
* Name: void virChordOpen()										*
* Parameters: N/A												*
* Description: This function will check if the window is open or*
* not and show the chord box window if it is not already open.	*
\***************************************************************/
void Virtual::virChordOpen(){
    if (isChordBox == false){
        isChordBox = true;
        chordBoxWindow->show();
    } else {
#ifdef withConsole
        cout << "Chord Box already open.\n";
#endif
    }
}

/***************************************************************\
* Name: void chordCloseWin()									*
* Parameters: N/A												*
* Description: This function will check if the window is open or*
* not and hide the chord box window if it is open.				*
\***************************************************************/
void chordbox::chordCloseWin(){
    if (isChordBox == true){
        chordBoxWindow->hide();
        isChordBox = false;
    } else {
#ifdef withConsole
        cout << "Chord Box not open.\n";
#endif
    }
}

/***************************************************************\
* Name: chordbox *getChordBoxPtr()								*
* Parameters: N/A												*
* Description: This function returns a pointer to the chord box	*
* window.														*
\***************************************************************/
chordbox *getChordBoxPtr(){
    return chordBoxWindow;
}

/****************************************************************************************\
* Chord Keyboard Handlers		  														 *
\****************************************************************************************/
/***************************************************************\
* Name: void keyPressEvent(QKeyEvent)							*
* Parameters: QKeyEvent *keyEvent - the parameters of the event *
* Description: This is the keyboard press handler for the chord	*
* box. It passes any keyboard events to the virtual eTar key	*
* event handler.												*
\***************************************************************/
void chordbox::keyPressEvent(QKeyEvent* keyEvent){
    keyPressPtr = getVirtualPointer();
    keyPressPtr->passKeyEvent(keyEvent);
}

/***************************************************************\
* Name: void keyReleaseEvent(QKeyEvent)							*
* Parameters: QKeyEvent *keyRelease - the parameters of the		*
* event															*
* Description: This is the keyboard release handler for the		*
* chord	box. It passes any keyboard events to the virtual eTar	*
* key event handler.											*
\***************************************************************/
void chordbox::keyReleaseEvent(QKeyEvent* keyRelease){
    keyPressPtr = getVirtualPointer();
    keyPressPtr->passKeyRelease(keyRelease);
}

/****************************************************************************************\
* Chord Wheel Handlers			  														 *
\****************************************************************************************/
/***************************************************************\
* Name: void wheelEvent(QWheelEvent)							*
* Parameters: wheelEvent - parameters of the wheel event		*
* Description: This is the event handler for a mouse wheel		*
* event on the chord box GUI. It changes the inversion value for*
* each group of chords. The one changed is dependant on the y	*
* coordinate when the wheel event happened. Depending on the	*
* direction of the wheel the inversion is either incremented or *
* decremented.													*
\***************************************************************/
void chordbox::wheelEvent(QWheelEvent* wheelEvent){
    //if delta > 0, the wheel was scrolled up
    if (wheelEvent->delta() > 0){
        //triads
        if (wheelEvent->y() >= 3 && wheelEvent->y() <= 91){
            if (curTriadInver == 0){
                chordbox::triad1stBox->setChecked(true);
            } else if (curTriadInver == 1){
                chordbox::triad2ndBox->setChecked(true);
            } else if (curTriadInver == 2){
                chordbox::triadRootBox->setChecked(true);
            }
            //7th
        } else if (wheelEvent->y() >= 103 && wheelEvent->y() <= 191){
            if (curSevInver == 0){
                chordbox::sev1stBox->setChecked(true);
            } else if (curSevInver == 1){
                chordbox::sev2ndBox->setChecked(true);
            } else if (curSevInver == 2){
                chordbox::sev3rdBox->setChecked(true);
            } else if (curSevInver == 3){
                chordbox::sevRootBox->setChecked(true);
            }
            //9th
        } else if (wheelEvent->y() >= 203 && wheelEvent->y() <= 291){
            if (curNinInver == 0){
                chordbox::nine1stBox->setChecked(true);
            } else if (curNinInver == 1){
                chordbox::nine2ndBox->setChecked(true);
            } else if (curNinInver == 2){
                chordbox::nine3rdBox->setChecked(true);
            } else if (curNinInver == 3){
                chordbox::nine4thBox->setChecked(true);
            } else if (curNinInver == 4){
                chordbox::nineRootBox->setChecked(true);
            }
        }
	//if delta < 0, the wheel was scrolled down
    } else if (wheelEvent->delta() < 0) {
        //triads
        if (wheelEvent->y() >= 3 && wheelEvent->y() <= 91){
            if (curTriadInver == 0){
                chordbox::triad2ndBox->setChecked(true);
            } else if (curTriadInver == 1){
                chordbox::triadRootBox->setChecked(true);
            } else if (curTriadInver == 2){
                chordbox::triad1stBox->setChecked(true);
            }
            //7th
        } else if (wheelEvent->y() >= 103 && wheelEvent->y() <= 191){
            if (curSevInver == 0){
                chordbox::sev3rdBox->setChecked(true);
            } else if (curSevInver == 1){
                chordbox::sevRootBox->setChecked(true);
            } else if (curSevInver == 2){
                chordbox::sev1stBox->setChecked(true);
            } else if (curSevInver == 3){
                chordbox::sev2ndBox->setChecked(true);
            }
            //9th
        } else if (wheelEvent->y() >= 203 && wheelEvent->y() <= 291){
            if (curNinInver == 0){
                chordbox::nine4thBox->setChecked(true);
            } else if (curNinInver == 1){
                chordbox::nineRootBox->setChecked(true);
            } else if (curNinInver == 2){
                chordbox::nine1stBox->setChecked(true);
            } else if (curNinInver == 3){
                chordbox::nine2ndBox->setChecked(true);
            } else if (curNinInver == 4){
                chordbox::nine3rdBox->setChecked(true);
            }
        }
    }
}

/***************************************************************\
* Name: void setCurTriad(int)									*
* Parameters: int triInver - the inversion value				*
* Description: This function sets the current inversion value	*
* for triads.													*
\***************************************************************/
void setCurTriad(int triInver){
    curTriadInver = triInver;
}

/***************************************************************\
* Name: void setCurSev(int)										*
* Parameters: int sevInver - the inversion value				*
* Description: This function sets the current inversion value	*
* for 7th chords.												*
\***************************************************************/
void setCurSev(int sevInver){
    curSevInver = sevInver;
}

/***************************************************************\
* Name: void setCurNine(int)									*
* Parameters: int nineInver - the inversion value				*
* Description: This function sets the current inversion value	*
* for 9th chords.												*
\***************************************************************/
void setCurNine(int nineInver){
    curNinInver = nineInver;
}

/***************************************************************\
* Name: void chordWhatsThis()									*
* Parameters: N/A                                  				*
* Description: This function will activate the "whats this"     *
* cursor on the chord window                                    *
\***************************************************************/
void chordbox::chordWhatsThis(){
    if (QWhatsThis::inWhatsThisMode() == false){
        QWhatsThis::enterWhatsThisMode();
    } else {
        QWhatsThis::leaveWhatsThisMode();
    }
}

