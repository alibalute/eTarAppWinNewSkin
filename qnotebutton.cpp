#include "StdAfx.h"
#include "qnotebutton.h"

/****************************************************************************************\
* Note Button Constructor & Destructor		  											 *
\****************************************************************************************/
//Constructor
QNoteButton::QNoteButton(QWidget *parent)
    : QToolButton(parent)
{
    setStyleSheet("background-color: rgb(255, 236, 185)");
}

//Destructor
QNoteButton::~QNoteButton()
{

}

/****************************************************************************************\
* Chord Button Functions			  													 *
\****************************************************************************************/
/***************************************************************\
* Name: int getNoteId()											*
* Parameters: N/A												*
* Description: This function returns the noteId member of the	*
* QNoteButton custom widget class.								*
\***************************************************************/
int QNoteButton::getNoteId(){
    return noteId;
}

/***************************************************************\
* Name: void setChordId(int)									*
* Parameters: int nId - note ID to set							*
* Description: This function accepts a note ID and updates the	*
* member variable.												*
\***************************************************************/
void QNoteButton::setNoteId(int nId){
    noteId = nId;
}
