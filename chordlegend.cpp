#include "StdAfx.h"
#include "chordlegend.h"
#include "chordbox.h"

/****************************************************************************************\
* Chord Legend Variables			  													 *
\****************************************************************************************/	
chordlegend *chordLegendWindow;
bool isChordLegend = false;

/****************************************************************************************\
* Chord Legend Constructor, Destructor & Pointer Function			  										 *
\****************************************************************************************/	
//constructor
chordlegend::chordlegend(QWidget *parent, Qt::WFlags f)
    : QWidget(parent, f)
{
    setupUi(this);
    chordLegendWindow = this;
}

//destructor
chordlegend::~chordlegend()
{

}

//returns a pointer to the ChordLegend GUI
chordlegend *getChordLegend(){
    return chordLegendWindow;
}

/****************************************************************************************\
* Chord Legend Window Functions			  												*
\****************************************************************************************/	
/***************************************************************\
* Name: chordOpenLegend()										*
* Parameters: N/A												*
* Description: This function will check if the window is open or*
* not and show the chord legend window if it is not already		*
* open. It opens it in the position where the legend button is	*
* on the screen.												*
\***************************************************************/
void chordbox::chordOpenLegend(){
    if (isChordLegend == false){
        QPoint pos = legendShowBtn->pos();
        QPoint gPos = mapToGlobal(pos);
        chordLegendWindow->move(gPos.x(), (gPos.y()-390));
        isChordLegend = true;
        chordLegendWindow->show();
    }
}

/***************************************************************\
* Name: chordCloseLegend										*
* Parameters: N/A												*
* Description: This function will check if the chord legend		*
* window is open, and if it is, it will close it.				*
\***************************************************************/
void chordlegend::chordCloseLegend(){
    if (isChordLegend == true){
        isChordLegend = false;
        chordLegendWindow->hide();
    }
}

/****************************************************************************************\
* Chord Legend Functions			  													 *
\****************************************************************************************/	
/***************************************************************\
* Name: paintEvent												*
* Parameters: QPaintEvent * - paint event parameters			*
* Description: This is a remiplemented paintEvent handler for a	*
* custom QWidget. It allows styling of the custom widget.		*
\***************************************************************/
void chordlegend::paintEvent(QPaintEvent *){
    QStyleOption opt;
    opt.init(this);
    QPainter p(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);
}
