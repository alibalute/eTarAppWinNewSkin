#include "StdAfx.h"
#include "freqbox.h"
#include "virtual.h"
#include "freqtable.h"
#include "conversion.h"

/****************************************************************************************\
* Freq Box Variables			  														 *
\****************************************************************************************/	
int freqChangeNote;
fluid_synth_t* virFreqSynth;

/****************************************************************************************\
* Freq Box Functions			  														 *
\****************************************************************************************/	
//constructor
freqbox::freqbox(QWidget *parent, Qt::WFlags f)
    : QWidget(parent, f)
{
    setupUi(this);
}

//destructor
freqbox::~freqbox()
{

}

//reimplemented paintEvent
void freqbox::paintEvent(QPaintEvent *){
    QStyleOption opt;
    opt.init(this);
    QPainter p(this);
    style()->drawPrimitive(QStyle::PE_Widget, &opt, &p, this);
}

/****************************************************************************************\
* Freq Box Window Functions			  													 *
\****************************************************************************************/	
/***************************************************************\
* Name: void saveFreqSelection()								*
* Parameters: N/A												*
* Description: This function will save the user selected pitch  *
* bend for the selected note into the array.					*
\***************************************************************/
void freqbox::saveFreqSelection(){
#ifdef withConsole
    cout << "Save\n";
#endif
    setPitchBend(freqChangeNote);
    freqbox::hide();
    setFreqWindowFlag(false);
}

/***************************************************************\
* Name: void closeFreqWindow()									*
* Parameters: N/A												*
* Description: This function will hide the frequency box and set*
* the appropriate flag.											*
\***************************************************************/
void freqbox::closeFreqWindow(){
    freqbox::hide();
    setFreqWindowFlag(false);
}

/***************************************************************\
* Name: void setLastFreqNote(int)								*
* Parameters: int freqNote - note to change frequency for		*
* Description: When the freqbox is opened this function is		*
* called to set the note that is to be changed.					*
\***************************************************************/
void setLastFreqNote(int freqNote){
    freqChangeNote = freqNote;
}

/****************************************************************************************\
* Freq Box Note Functions			  													 *
\****************************************************************************************/	
/***************************************************************\
* Name: int noteNumToOctave(int)								*
* Parameters: int octNoteNum - note number to find octave for	*
* Description: This function accepts a note number and returns	*
* what octave it belongs to as an integer.						*
\***************************************************************/
int noteNumToOctave(int octNoteNum){
    if (octNoteNum < 72){
        return 1;
    } else if (octNoteNum >= 72 && octNoteNum <= 95){
        return 2;
    } else if (octNoteNum >= 96 && octNoteNum <= 119){
        return 3;
    } else if (octNoteNum >= 120 && octNoteNum <= 143){
        return 4;
    } else if (octNoteNum >= 144 && octNoteNum <= 167){
        return 5;
    } else if (octNoteNum > 167){
        return 6;
    }
}

/***************************************************************\
* Name: void playFreqNote(int)									*
* Parameters: int freqPlayPitch - selected pitch bend			*
* Description: Every time the frequency spin box is changed this*
* function is passed the selected pitch bend value and the note	*
* selected is played with that pitch bend.						*
\***************************************************************/
void freqbox::playFreqNote(int freqPlayPitch){
    int freqModValue;
    virFreqSynth = getVirtualSynth();
    int freq12NoteNum = (int)get12NoteNumber(freqChangeNote);
    int freqVelocity = getCurVelocity();

    setLastPitch(freqPlayPitch);

    freqModValue = freqChangeNote % 2;

    if (freqModValue != 0){
        fluid_synth_noteon(virFreqSynth, 1, freq12NoteNum, freqVelocity);
        fluid_synth_pitch_bend(virFreqSynth, 1, freqPlayPitch);
    } else if (freqModValue == 0) {
        fluid_synth_noteon(virFreqSynth, 0, freq12NoteNum, freqVelocity);
        fluid_synth_pitch_bend(virFreqSynth, 0, freqPlayPitch);
    }
}

