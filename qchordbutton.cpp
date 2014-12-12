#include "StdAfx.h"
#include "qchordbutton.h"

/****************************************************************************************\
* Chord Button Constructor & Destructor		  											 *
\****************************************************************************************/
//Constructor
QChordButton::QChordButton(QWidget *parent)
    : QPushButton(parent)
{

}

//Destructor
QChordButton::~QChordButton()
{

}

/****************************************************************************************\
* Chord Button Functions			  													 *
\****************************************************************************************/
/***************************************************************\
* Name: int getChordId()										*
* Parameters: N/A												*
* Description: This function returns the chordId member of the	*
* QChordButton custom widget class.								*
\***************************************************************/
int QChordButton::getChordId(){
    return chordId;
}

/***************************************************************\
* Name: void setChordId(int)									*
* Parameters: int cId - chord ID to set							*
* Description: This function accepts a chord ID and updates	the	*
* member variable.												*
\***************************************************************/
void QChordButton::setChordId(int cId){
    chordId = cId;
}

/****************************************************************************************\
* Chord Reimplemented Functions			  												 *
\****************************************************************************************/
//reimplemented paint event
//passes the paint event to the QPushButton paintEvent handler
void QChordButton::paintEvent(QPaintEvent *e){
    QPushButton::paintEvent(e);
}

//reimplemented "setStyleSheet"
//passes the stylesheet to the QPushButton "setStyleSheet" function
void QChordButton::setStyleSheet(const QString & styleSheet){
    QPushButton::setStyleSheet(styleSheet);
}
