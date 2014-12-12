#include "StdAfx.h"
#include "frets.h"
#include "tuning.h"
#include "virtualscales.h"
#include "virtual.h"

/****************************************************************************************\
* Fret Variables			  															 *
\****************************************************************************************/
int noteSteps[11] = { 4, 4, 2, 4, 4, 4, 2, 4, 4, 2, 4 };

/****************************************************************************************\
* Fret Functions			  															 *
\****************************************************************************************/
/***************************************************************\
* Name: int getFretFromNote(int, int)							*
* Parameters: int virNote - note number							*
* int stringNum - string number									*
* Description: This function accepts a note number and string	*
* number, and based on the current tuning, will return what fret*
* the given note number is on the given string.					*
\***************************************************************/
int getFretFromNote(int virNote, int stringNum){
    int tempOpen, tempResult;
    int *curTune = getCurrentTuning();

    tempOpen = curTune[stringNum - 1];
    tempResult = (virNote - tempOpen) + 1;
    return tempResult;
}

/***************************************************************\
* Name: QString indexToNoteName(int)							*
* Parameters: int virNoteIndex - index number of note			*
* Description: This function accepts the index value of a note	*
* (which is note number % 24), and returns it's name as a		*
* QString.														*
\***************************************************************/
QString indexToNoteName(int virNoteIndex){
    QString tempNoteName;
    if (virNoteIndex == 0){
        tempNoteName = "C";
    } else if (virNoteIndex == 1){
        tempNoteName = "Cs";
    } else if (virNoteIndex == 2){
        tempNoteName = "C#";
    } else if (virNoteIndex == 3){
        tempNoteName = "Dk";
    } else if (virNoteIndex == 4){
        tempNoteName = "D";
    } else if (virNoteIndex == 5){
        tempNoteName = "Ds";
    } else if (virNoteIndex == 6){
        tempNoteName = "D#";
    } else if (virNoteIndex == 7){
        tempNoteName = "Ek";
    } else if (virNoteIndex == 8){
        tempNoteName = "E";
    } else if (virNoteIndex == 9){
        tempNoteName = "Es";
    } else if (virNoteIndex == 10){
        tempNoteName = "F";
    } else if (virNoteIndex == 11){
        tempNoteName = "Fs";
    } else if (virNoteIndex == 12){
        tempNoteName = "F#";
    } else if (virNoteIndex == 13){
        tempNoteName = "Gk";
    } else if (virNoteIndex == 14){
        tempNoteName = "G";
    } else if (virNoteIndex == 15){
        tempNoteName = "Gs";
    } else if (virNoteIndex == 16){
        tempNoteName = "G#";
    } else if (virNoteIndex == 17){
        tempNoteName = "Ak";
    } else if (virNoteIndex == 18){
        tempNoteName = "A";
    } else if (virNoteIndex == 19){
        tempNoteName = "As";
    } else if (virNoteIndex == 20){
        tempNoteName = "A#";
    } else if (virNoteIndex == 21){
        tempNoteName = "Bk";
    } else if (virNoteIndex == 22){
        tempNoteName = "B";
    } else if (virNoteIndex == 23){
        tempNoteName = "Bs";
    }

    return tempNoteName;
}

/***************************************************************\
* Name: void setNoteLabels()									*
* Parameters: N/A												*
* Description: When this function is called it will update all	*
* the note labels on screen with the most current notes. The	*
* labels effected are the scale note labels for the 1st string, *
* and the current tuning labels.								*
\***************************************************************/
void Virtual::setNoteLabels(){
    QString tempNoteLabel;
    int *virTune = getCurrentTuning();
    QString *virCurOct = getCurrentOctaves();
    int currentNote = virTune[0];

    tempNoteLabel = indexToNoteName(currentNote%24);
    tempNoteLabel.append(virCurOct[0]);
    Virtual::tuneLbl1->setText(tempNoteLabel);

    Virtual::noteLbl1->setText(indexToNoteName(currentNote%24));
    currentNote = currentNote + 4;
    Virtual::noteLbl2->setText(indexToNoteName(currentNote%24));
    currentNote = currentNote + 4;
    Virtual::noteLbl3->setText(indexToNoteName(currentNote%24));
    currentNote = currentNote + 2;
    Virtual::noteLbl4->setText(indexToNoteName(currentNote%24));
    currentNote = currentNote + 4;
    Virtual::noteLbl5->setText(indexToNoteName(currentNote%24));
    currentNote = currentNote + 4;
    Virtual::noteLbl6->setText(indexToNoteName(currentNote%24));
    currentNote = currentNote + 4;
    Virtual::noteLbl7->setText(indexToNoteName(currentNote%24));
    currentNote = currentNote + 2;
    Virtual::noteLbl8->setText(indexToNoteName(currentNote%24));
    currentNote = currentNote + 4;
    Virtual::noteLbl9->setText(indexToNoteName(currentNote%24));
    currentNote = currentNote + 4;
    Virtual::noteLbl10->setText(indexToNoteName(currentNote%24));
    currentNote = currentNote + 2;
    Virtual::noteLbl11->setText(indexToNoteName(currentNote%24));
    currentNote = currentNote + 4;
    Virtual::noteLbl12->setText(indexToNoteName(currentNote%24));

    currentNote = virTune[1];
    tempNoteLabel = indexToNoteName(currentNote%24);
    tempNoteLabel.append(virCurOct[1]);
    Virtual::tuneLbl2->setText(tempNoteLabel);

    currentNote = virTune[2];
    tempNoteLabel = indexToNoteName(currentNote%24);
    tempNoteLabel.append(virCurOct[2]);
    Virtual::tuneLbl3->setText(tempNoteLabel);

    currentNote = virTune[3];
    tempNoteLabel = indexToNoteName(currentNote%24);
    tempNoteLabel.append(virCurOct[3]);
    Virtual::tuneLbl4->setText(tempNoteLabel);
}

/****************************************************************************************\
* Fret Highlight Functions			  													 *
\****************************************************************************************/
/***************************************************************\
* Name: void setFretHighlight(int, int)							*
* Parameters: int fretNum - fretNumber to highlight				*
* int stringNum - string to highlight fret on					*
* Description: This function accepts a fret number and a string	*
* number and will highlight the corresponding note button on the*
* GUI. It does this by adding a 2 pixel solid red border around	*
* it. This is normally called on a note press.					*															*
\***************************************************************/
void Virtual::setFretHighlight(int fretNum, int stringNum){
    if (stringNum == 1){
        if (fretNum == 1){
            Virtual::s1_f1->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 2){
            Virtual::s1_f2->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 3){
            Virtual::s1_f3->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 4){
            Virtual::s1_f4->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 5){
            Virtual::s1_f5->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 6){
            Virtual::s1_f6->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 7){
            Virtual::s1_f7->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 8){
            Virtual::s1_f8->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 9){
            Virtual::s1_f9->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 10){
            Virtual::s1_f10->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 11){
            Virtual::s1_f11->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 12){
            Virtual::s1_f12->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 13){
            Virtual::s1_f13->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 14){
            Virtual::s1_f14->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 15){
            Virtual::s1_f15->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 16){
            Virtual::s1_f16->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 17){
            Virtual::s1_f17->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 18){
            Virtual::s1_f18->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 19){
            Virtual::s1_f19->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 20){
            Virtual::s1_f20->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 21){
            Virtual::s1_f21->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 22){
            Virtual::s1_f22->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 23){
            Virtual::s1_f23->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 24){
            Virtual::s1_f24->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 25){
            Virtual::s1_f25->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 26){
            Virtual::s1_f26->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 27){
            Virtual::s1_f27->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 28){
            Virtual::s1_f28->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 29){
            Virtual::s1_f29->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 30){
            Virtual::s1_f30->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 31){
            Virtual::s1_f31->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 32){
            Virtual::s1_f32->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 33){
            Virtual::s1_f33->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 34){
            Virtual::s1_f34->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 35){
            Virtual::s1_f35->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 36){
            Virtual::s1_f36->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 37){
            Virtual::s1_f37->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 38){
            Virtual::s1_f38->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 39){
            Virtual::s1_f39->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 40){
            Virtual::s1_f40->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        }
    } else if (stringNum == 2){
        if (fretNum == 1){
            Virtual::s2_f1->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 2){
            Virtual::s2_f2->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 3){
            Virtual::s2_f3->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 4){
            Virtual::s2_f4->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 5){
            Virtual::s2_f5->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 6){
            Virtual::s2_f6->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 7){
            Virtual::s2_f7->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 8){
            Virtual::s2_f8->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 9){
            Virtual::s2_f9->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 10){
            Virtual::s2_f10->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 11){
            Virtual::s2_f11->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 12){
            Virtual::s2_f12->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 13){
            Virtual::s2_f13->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 14){
            Virtual::s2_f14->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 15){
            Virtual::s2_f15->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 16){
            Virtual::s2_f16->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 17){
            Virtual::s2_f17->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 18){
            Virtual::s2_f18->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 19){
            Virtual::s2_f19->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 20){
            Virtual::s2_f20->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 21){
            Virtual::s2_f21->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 22){
            Virtual::s2_f22->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 23){
            Virtual::s2_f23->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 24){
            Virtual::s2_f24->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 25){
            Virtual::s2_f25->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 26){
            Virtual::s2_f26->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 27){
            Virtual::s2_f27->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 28){
            Virtual::s2_f28->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 29){
            Virtual::s2_f29->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 30){
            Virtual::s2_f30->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 31){
            Virtual::s2_f31->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 32){
            Virtual::s2_f32->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 33){
            Virtual::s2_f33->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 34){
            Virtual::s2_f34->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 35){
            Virtual::s2_f35->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 36){
            Virtual::s2_f36->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 37){
            Virtual::s2_f37->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 38){
            Virtual::s2_f38->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 39){
            Virtual::s2_f39->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 40){
            Virtual::s2_f40->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        }
    } else if (stringNum == 3){
        if (fretNum == 1){
            Virtual::s3_f1->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 2){
            Virtual::s3_f2->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 3){
            Virtual::s3_f3->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 4){
            Virtual::s3_f4->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 5){
            Virtual::s3_f5->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 6){
            Virtual::s3_f6->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 7){
            Virtual::s3_f7->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 8){
            Virtual::s3_f8->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 9){
            Virtual::s3_f9->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 10){
            Virtual::s3_f10->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 11){
            Virtual::s3_f11->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 12){
            Virtual::s3_f12->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 13){
            Virtual::s3_f13->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 14){
            Virtual::s3_f14->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 15){
            Virtual::s3_f15->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 16){
            Virtual::s3_f16->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 17){
            Virtual::s3_f17->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 18){
            Virtual::s3_f18->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 19){
            Virtual::s3_f19->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 20){
            Virtual::s3_f20->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 21){
            Virtual::s3_f21->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 22){
            Virtual::s3_f22->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 23){
            Virtual::s3_f23->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 24){
            Virtual::s3_f24->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 25){
            Virtual::s3_f25->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 26){
            Virtual::s3_f26->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 27){
            Virtual::s3_f27->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 28){
            Virtual::s3_f28->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 29){
            Virtual::s3_f29->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 30){
            Virtual::s3_f30->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 31){
            Virtual::s3_f31->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 32){
            Virtual::s3_f32->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 33){
            Virtual::s3_f33->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 34){
            Virtual::s3_f34->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 35){
            Virtual::s3_f35->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 36){
            Virtual::s3_f36->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 37){
            Virtual::s3_f37->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 38){
            Virtual::s3_f38->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 39){
            Virtual::s3_f39->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 40){
            Virtual::s3_f40->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        }
    } else if (stringNum == 4){
        if (fretNum == 1){
            Virtual::s4_f1->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 2){
            Virtual::s4_f2->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 3){
            Virtual::s4_f3->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 4){
            Virtual::s4_f4->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 5){
            Virtual::s4_f5->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 6){
            Virtual::s4_f6->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 7){
            Virtual::s4_f7->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 8){
            Virtual::s4_f8->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 9){
            Virtual::s4_f9->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 10){
            Virtual::s4_f10->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 11){
            Virtual::s4_f11->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 12){
            Virtual::s4_f12->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 13){
            Virtual::s4_f13->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 14){
            Virtual::s4_f14->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 15){
            Virtual::s4_f15->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 16){
            Virtual::s4_f16->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 17){
            Virtual::s4_f17->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 18){
            Virtual::s4_f18->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 19){
            Virtual::s4_f19->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 20){
            Virtual::s4_f20->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 21){
            Virtual::s4_f21->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 22){
            Virtual::s4_f22->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 23){
            Virtual::s4_f23->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 24){
            Virtual::s4_f24->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 25){
            Virtual::s4_f25->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 26){
            Virtual::s4_f26->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 27){
            Virtual::s4_f27->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 28){
            Virtual::s4_f28->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 29){
            Virtual::s4_f29->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 30){
            Virtual::s4_f30->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 31){
            Virtual::s4_f31->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 32){
            Virtual::s4_f32->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 33){
            Virtual::s4_f33->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 34){
            Virtual::s4_f34->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 35){
            Virtual::s4_f35->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 36){
            Virtual::s4_f36->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 37){
            Virtual::s4_f37->setStyleSheet("background-color:Cyan;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 38){
            Virtual::s4_f38->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 39){
            Virtual::s4_f39->setStyleSheet("background-color:Chartreuse;" "border-color:red;" "border-style:solid;" "border-width:2px;");
        } else if (fretNum == 40){
            Virtual::s4_f40->setStyleSheet("border-color:red;" "border-style:solid;" "border-width:2px;");
        }
    }
}

/***************************************************************\
* Name: void endFretHighlight(int, int)							*
* Parameters: int fretNum - fretNumber to highlight				*
* int stringNum - string to highlight fret on					*
* Description: This function accepts a fret number and a string	*
* number and will end the highlight on the corresponding note	*
* button on the GUI. It does this by removing the border from	*
* the style sheet. This is normally called on a note release.   *
\***************************************************************/
void Virtual::endFretHighlight(int fretNum, int stringNum){
    if (stringNum == 1){
        if (fretNum == 1){
            Virtual::s1_f1->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 2){
            Virtual::s1_f2->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 3){
            Virtual::s1_f3->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 4){
            Virtual::s1_f4->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 5){
            Virtual::s1_f5->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 6){
            Virtual::s1_f6->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 7){
            Virtual::s1_f7->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 8){
            Virtual::s1_f8->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 9){
            Virtual::s1_f9->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 10){
            Virtual::s1_f10->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 11){
            Virtual::s1_f11->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 12){
            Virtual::s1_f12->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 13){
            Virtual::s1_f13->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 14){
            Virtual::s1_f14->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 15){
            Virtual::s1_f15->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 16){
            Virtual::s1_f16->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 17){
            Virtual::s1_f17->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 18){
            Virtual::s1_f18->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 19){
            Virtual::s1_f19->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 20){
            Virtual::s1_f20->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 21){
            Virtual::s1_f21->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 22){
            Virtual::s1_f22->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 23){
            Virtual::s1_f23->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 24){
            Virtual::s1_f24->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 25){
            Virtual::s1_f25->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 26){
            Virtual::s1_f26->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 27){
            Virtual::s1_f27->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 28){
            Virtual::s1_f28->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 29){
            Virtual::s1_f29->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 30){
            Virtual::s1_f30->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 31){
            Virtual::s1_f31->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 32){
            Virtual::s1_f32->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 33){
            Virtual::s1_f33->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 34){
            Virtual::s1_f34->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 35){
            Virtual::s1_f35->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 36){
            Virtual::s1_f36->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 37){
            Virtual::s1_f37->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 38){
            Virtual::s1_f38->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 39){
            Virtual::s1_f39->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 40){
            Virtual::s1_f40->setStyleSheet("background-color: rgb(255, 236, 185)");
        }
    } else if (stringNum == 2){
        if (fretNum == 1){
            Virtual::s2_f1->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 2){
            Virtual::s2_f2->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 3){
            Virtual::s2_f3->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 4){
            Virtual::s2_f4->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 5){
            Virtual::s2_f5->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 6){
            Virtual::s2_f6->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 7){
            Virtual::s2_f7->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 8){
            Virtual::s2_f8->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 9){
            Virtual::s2_f9->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 10){
            Virtual::s2_f10->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 11){
            Virtual::s2_f11->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 12){
            Virtual::s2_f12->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 13){
            Virtual::s2_f13->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 14){
            Virtual::s2_f14->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 15){
            Virtual::s2_f15->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 16){
            Virtual::s2_f16->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 17){
            Virtual::s2_f17->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 18){
            Virtual::s2_f18->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 19){
            Virtual::s2_f19->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 20){
            Virtual::s2_f20->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 21){
            Virtual::s2_f21->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 22){
            Virtual::s2_f22->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 23){
            Virtual::s2_f23->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 24){
            Virtual::s2_f24->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 25){
            Virtual::s2_f25->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 26){
            Virtual::s2_f26->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 27){
            Virtual::s2_f27->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 28){
            Virtual::s2_f28->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 29){
            Virtual::s2_f29->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 30){
            Virtual::s2_f30->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 31){
            Virtual::s2_f31->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 32){
            Virtual::s2_f32->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 33){
            Virtual::s2_f33->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 34){
            Virtual::s2_f34->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 35){
            Virtual::s2_f35->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 36){
            Virtual::s2_f36->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 37){
            Virtual::s2_f37->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 38){
            Virtual::s2_f38->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 39){
            Virtual::s2_f39->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 40){
            Virtual::s2_f40->setStyleSheet("background-color: rgb(255, 236, 185)");
        }
    } else if (stringNum == 3){
        if (fretNum == 1){
            Virtual::s3_f1->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 2){
            Virtual::s3_f2->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 3){
            Virtual::s3_f3->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 4){
            Virtual::s3_f4->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 5){
            Virtual::s3_f5->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 6){
            Virtual::s3_f6->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 7){
            Virtual::s3_f7->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 8){
            Virtual::s3_f8->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 9){
            Virtual::s3_f9->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 10){
            Virtual::s3_f10->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 11){
            Virtual::s3_f11->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 12){
            Virtual::s3_f12->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 13){
            Virtual::s3_f13->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 14){
            Virtual::s3_f14->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 15){
            Virtual::s3_f15->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 16){
            Virtual::s3_f16->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 17){
            Virtual::s3_f17->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 18){
            Virtual::s3_f18->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 19){
            Virtual::s3_f19->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 20){
            Virtual::s3_f20->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 21){
            Virtual::s3_f21->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 22){
            Virtual::s3_f22->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 23){
            Virtual::s3_f23->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 24){
            Virtual::s3_f24->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 25){
            Virtual::s3_f25->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 26){
            Virtual::s3_f26->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 27){
            Virtual::s3_f27->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 28){
            Virtual::s3_f28->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 29){
            Virtual::s3_f29->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 30){
            Virtual::s3_f30->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 31){
            Virtual::s3_f31->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 32){
            Virtual::s3_f32->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 33){
            Virtual::s3_f33->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 34){
            Virtual::s3_f34->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 35){
            Virtual::s3_f35->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 36){
            Virtual::s3_f36->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 37){
            Virtual::s3_f37->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 38){
            Virtual::s3_f38->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 39){
            Virtual::s3_f39->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 40){
            Virtual::s3_f40->setStyleSheet("background-color: rgb(255, 236, 185)");
        }
    } else if (stringNum == 4){
        if (fretNum == 1){
            Virtual::s4_f1->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 2){
            Virtual::s4_f2->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 3){
            Virtual::s4_f3->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 4){
            Virtual::s4_f4->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 5){
            Virtual::s4_f5->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 6){
            Virtual::s4_f6->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 7){
            Virtual::s4_f7->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 8){
            Virtual::s4_f8->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 9){
            Virtual::s4_f9->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 10){
            Virtual::s4_f10->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 11){
            Virtual::s4_f11->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 12){
            Virtual::s4_f12->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 13){
            Virtual::s4_f13->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 14){
            Virtual::s4_f14->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 15){
            Virtual::s4_f15->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 16){
            Virtual::s4_f16->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 17){
            Virtual::s4_f17->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 18){
            Virtual::s4_f18->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 19){
            Virtual::s4_f19->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 20){
            Virtual::s4_f20->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 21){
            Virtual::s4_f21->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 22){
            Virtual::s4_f22->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 23){
            Virtual::s4_f23->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 24){
            Virtual::s4_f24->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 25){
            Virtual::s4_f25->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 26){
            Virtual::s4_f26->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 27){
            Virtual::s4_f27->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 28){
            Virtual::s4_f28->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 29){
            Virtual::s4_f29->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 30){
            Virtual::s4_f30->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 31){
            Virtual::s4_f31->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 32){
            Virtual::s4_f32->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 33){
            Virtual::s4_f33->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 34){
            Virtual::s4_f34->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 35){
            Virtual::s4_f35->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 36){
            Virtual::s4_f36->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 37){
            Virtual::s4_f37->setStyleSheet("background-color:Cyan;");
        } else if (fretNum == 38){
            Virtual::s4_f38->setStyleSheet("background-color: rgb(255, 236, 185)");
        } else if (fretNum == 39){
            Virtual::s4_f39->setStyleSheet("background-color:Chartreuse;");
        } else if (fretNum == 40){
            Virtual::s4_f40->setStyleSheet("background-color: rgb(255, 236, 185)");
        }
    }
}

/***************************************************************\
* Name: void highlightScale()									*
* Parameters: N/A												*
* Description: When this function is called it will highlight	*
* the note buttons that are part of the currently selected scale*
* by putting an 'O' in the box. This is normally called after	*
* changing the scale or tonic value.							*
\***************************************************************/
void Virtual::highlightScale(){
    int *notesInScale = getVirNoteArray();
    int arrayFretNum;

    resetHighlight();

    for (int sNum = 1; sNum <= 4; sNum++){
        for (int aPos = 0; aPos < 32; aPos++){
            arrayFretNum = getFretFromNote(notesInScale[aPos], sNum);
            highlightScaleNote(arrayFretNum, sNum);
        }
    }
}

/***************************************************************\
* Name: void highlightScaleNote(int, int)						*
* Parameters: N/A												*
* Description: This function accepts a fret number and a string	*
* number and will highlight the corresonding note by setting the*
* text to 'O'. This function is used to highlight a note in the	*
* selected scale. It is called in a loop when a new scale is	*
* selected.														*
\***************************************************************/
void Virtual::highlightScaleNote(int fretNum, int stringNum){
    if (stringNum == 1){
        if (fretNum == 1){

            Virtual::s1_f1->setText("O");
        } else if (fretNum == 2){
            Virtual::s1_f2->setText("O");
        } else if (fretNum == 3){
            Virtual::s1_f3->setText("O");
        } else if (fretNum == 4){
            Virtual::s1_f4->setText("O");
        } else if (fretNum == 5){
            Virtual::s1_f5->setText("O");
        } else if (fretNum == 6){
            Virtual::s1_f6->setText("O");
        } else if (fretNum == 7){
            Virtual::s1_f7->setText("O");
        } else if (fretNum == 8){
            Virtual::s1_f8->setText("O");
        } else if (fretNum == 9){
            Virtual::s1_f9->setText("O");
        } else if (fretNum == 10){
            Virtual::s1_f10->setText("O");
        } else if (fretNum == 11){
            Virtual::s1_f11->setText("O");
        } else if (fretNum == 12){
            Virtual::s1_f12->setText("O");
        } else if (fretNum == 13){
            Virtual::s1_f13->setText("O");
        } else if (fretNum == 14){
            Virtual::s1_f14->setText("O");
        } else if (fretNum == 15){
            Virtual::s1_f15->setText("O");
        } else if (fretNum == 16){
            Virtual::s1_f16->setText("O");
        } else if (fretNum == 17){
            Virtual::s1_f17->setText("O");
        } else if (fretNum == 18){
            Virtual::s1_f18->setText("O");
        } else if (fretNum == 19){
            Virtual::s1_f19->setText("O");
        } else if (fretNum == 20){
            Virtual::s1_f20->setText("O");
        } else if (fretNum == 21){
            Virtual::s1_f21->setText("O");
        } else if (fretNum == 22){
            Virtual::s1_f22->setText("O");
        } else if (fretNum == 23){
            Virtual::s1_f23->setText("O");
        } else if (fretNum == 24){
            Virtual::s1_f24->setText("O");
        } else if (fretNum == 25){
            Virtual::s1_f25->setText("O");
        } else if (fretNum == 26){
            Virtual::s1_f26->setText("O");
        } else if (fretNum == 27){
            Virtual::s1_f27->setText("O");
        } else if (fretNum == 28){
            Virtual::s1_f28->setText("O");
        } else if (fretNum == 29){
            Virtual::s1_f29->setText("O");
        } else if (fretNum == 30){
            Virtual::s1_f30->setText("O");
        } else if (fretNum == 31){
            Virtual::s1_f31->setText("O");
        } else if (fretNum == 32){
            Virtual::s1_f32->setText("O");
        } else if (fretNum == 33){
            Virtual::s1_f33->setText("O");
        } else if (fretNum == 34){
            Virtual::s1_f34->setText("O");
        } else if (fretNum == 35){
            Virtual::s1_f35->setText("O");
        } else if (fretNum == 36){
            Virtual::s1_f36->setText("O");
        } else if (fretNum == 37){
            Virtual::s1_f37->setText("O");
        } else if (fretNum == 38){
            Virtual::s1_f38->setText("O");
        } else if (fretNum == 39){
            Virtual::s1_f39->setText("O");
        } else if (fretNum == 40){
            Virtual::s1_f40->setText("O");
        }
    } else if (stringNum == 2){
        if (fretNum == 1){
            Virtual::s2_f1->setText("O");
        } else if (fretNum == 2){
            Virtual::s2_f2->setText("O");
        } else if (fretNum == 3){
            Virtual::s2_f3->setText("O");
        } else if (fretNum == 4){
            Virtual::s2_f4->setText("O");
        } else if (fretNum == 5){
            Virtual::s2_f5->setText("O");
        } else if (fretNum == 6){
            Virtual::s2_f6->setText("O");
        } else if (fretNum == 7){
            Virtual::s2_f7->setText("O");
        } else if (fretNum == 8){
            Virtual::s2_f8->setText("O");
        } else if (fretNum == 9){
            Virtual::s2_f9->setText("O");
        } else if (fretNum == 10){
            Virtual::s2_f10->setText("O");
        } else if (fretNum == 11){
            Virtual::s2_f11->setText("O");
        } else if (fretNum == 12){
            Virtual::s2_f12->setText("O");
        } else if (fretNum == 13){
            Virtual::s2_f13->setText("O");
        } else if (fretNum == 14){
            Virtual::s2_f14->setText("O");
        } else if (fretNum == 15){
            Virtual::s2_f15->setText("O");
        } else if (fretNum == 16){
            Virtual::s2_f16->setText("O");
        } else if (fretNum == 17){
            Virtual::s2_f17->setText("O");
        } else if (fretNum == 18){
            Virtual::s2_f18->setText("O");
        } else if (fretNum == 19){
            Virtual::s2_f19->setText("O");
        } else if (fretNum == 20){
            Virtual::s2_f20->setText("O");
        } else if (fretNum == 21){
            Virtual::s2_f21->setText("O");
        } else if (fretNum == 22){
            Virtual::s2_f22->setText("O");
        } else if (fretNum == 23){
            Virtual::s2_f23->setText("O");
        } else if (fretNum == 24){
            Virtual::s2_f24->setText("O");
        } else if (fretNum == 25){
            Virtual::s2_f25->setText("O");
        } else if (fretNum == 26){
            Virtual::s2_f26->setText("O");
        } else if (fretNum == 27){
            Virtual::s2_f27->setText("O");
        } else if (fretNum == 28){
            Virtual::s2_f28->setText("O");
        } else if (fretNum == 29){
            Virtual::s2_f29->setText("O");
        } else if (fretNum == 30){
            Virtual::s2_f30->setText("O");
        } else if (fretNum == 31){
            Virtual::s2_f31->setText("O");
        } else if (fretNum == 32){
            Virtual::s2_f32->setText("O");
        } else if (fretNum == 33){
            Virtual::s2_f33->setText("O");
        } else if (fretNum == 34){
            Virtual::s2_f34->setText("O");
        } else if (fretNum == 35){
            Virtual::s2_f35->setText("O");
        } else if (fretNum == 36){
            Virtual::s2_f36->setText("O");
        } else if (fretNum == 37){
            Virtual::s2_f37->setText("O");
        } else if (fretNum == 38){
            Virtual::s2_f38->setText("O");
        } else if (fretNum == 39){
            Virtual::s2_f39->setText("O");
        } else if (fretNum == 40){
            Virtual::s2_f40->setText("O");
        }
    } else if (stringNum == 3){
        if (fretNum == 1){
            Virtual::s3_f1->setText("O");
        } else if (fretNum == 2){
            Virtual::s3_f2->setText("O");
        } else if (fretNum == 3){
            Virtual::s3_f3->setText("O");
        } else if (fretNum == 4){
            Virtual::s3_f4->setText("O");
        } else if (fretNum == 5){
            Virtual::s3_f5->setText("O");
        } else if (fretNum == 6){
            Virtual::s3_f6->setText("O");
        } else if (fretNum == 7){
            Virtual::s3_f7->setText("O");
        } else if (fretNum == 8){
            Virtual::s3_f8->setText("O");
        } else if (fretNum == 9){
            Virtual::s3_f9->setText("O");
        } else if (fretNum == 10){
            Virtual::s3_f10->setText("O");
        } else if (fretNum == 11){
            Virtual::s3_f11->setText("O");
        } else if (fretNum == 12){
            Virtual::s3_f12->setText("O");
        } else if (fretNum == 13){
            Virtual::s3_f13->setText("O");
        } else if (fretNum == 14){
            Virtual::s3_f14->setText("O");
        } else if (fretNum == 15){
            Virtual::s3_f15->setText("O");
        } else if (fretNum == 16){
            Virtual::s3_f16->setText("O");
        } else if (fretNum == 17){
            Virtual::s3_f17->setText("O");
        } else if (fretNum == 18){
            Virtual::s3_f18->setText("O");
        } else if (fretNum == 19){
            Virtual::s3_f19->setText("O");
        } else if (fretNum == 20){
            Virtual::s3_f20->setText("O");
        } else if (fretNum == 21){
            Virtual::s3_f21->setText("O");
        } else if (fretNum == 22){
            Virtual::s3_f22->setText("O");
        } else if (fretNum == 23){
            Virtual::s3_f23->setText("O");
        } else if (fretNum == 24){
            Virtual::s3_f24->setText("O");
        } else if (fretNum == 25){
            Virtual::s3_f25->setText("O");
        } else if (fretNum == 26){
            Virtual::s3_f26->setText("O");
        } else if (fretNum == 27){
            Virtual::s3_f27->setText("O");
        } else if (fretNum == 28){
            Virtual::s3_f28->setText("O");
        } else if (fretNum == 29){
            Virtual::s3_f29->setText("O");
        } else if (fretNum == 30){
            Virtual::s3_f30->setText("O");
        } else if (fretNum == 31){
            Virtual::s3_f31->setText("O");
        } else if (fretNum == 32){
            Virtual::s3_f32->setText("O");
        } else if (fretNum == 33){
            Virtual::s3_f33->setText("O");
        } else if (fretNum == 34){
            Virtual::s3_f34->setText("O");
        } else if (fretNum == 35){
            Virtual::s3_f35->setText("O");
        } else if (fretNum == 36){
            Virtual::s3_f36->setText("O");
        } else if (fretNum == 37){
            Virtual::s3_f37->setText("O");
        } else if (fretNum == 38){
            Virtual::s3_f38->setText("O");
        } else if (fretNum == 39){
            Virtual::s3_f39->setText("O");
        } else if (fretNum == 40){
            Virtual::s3_f40->setText("O");
        }
    } else if (stringNum == 4){
        if (fretNum == 1){
            Virtual::s4_f1->setText("O");
        } else if (fretNum == 2){
            Virtual::s4_f2->setText("O");
        } else if (fretNum == 3){
            Virtual::s4_f3->setText("O");
        } else if (fretNum == 4){
            Virtual::s4_f4->setText("O");
        } else if (fretNum == 5){
            Virtual::s4_f5->setText("O");
        } else if (fretNum == 6){
            Virtual::s4_f6->setText("O");
        } else if (fretNum == 7){
            Virtual::s4_f7->setText("O");
        } else if (fretNum == 8){
            Virtual::s4_f8->setText("O");
        } else if (fretNum == 9){
            Virtual::s4_f9->setText("O");
        } else if (fretNum == 10){
            Virtual::s4_f10->setText("O");
        } else if (fretNum == 11){
            Virtual::s4_f11->setText("O");
        } else if (fretNum == 12){
            Virtual::s4_f12->setText("O");
        } else if (fretNum == 13){
            Virtual::s4_f13->setText("O");
        } else if (fretNum == 14){
            Virtual::s4_f14->setText("O");
        } else if (fretNum == 15){
            Virtual::s4_f15->setText("O");
        } else if (fretNum == 16){
            Virtual::s4_f16->setText("O");
        } else if (fretNum == 17){
            Virtual::s4_f17->setText("O");
        } else if (fretNum == 18){
            Virtual::s4_f18->setText("O");
        } else if (fretNum == 19){
            Virtual::s4_f19->setText("O");
        } else if (fretNum == 20){
            Virtual::s4_f20->setText("O");
        } else if (fretNum == 21){
            Virtual::s4_f21->setText("O");
        } else if (fretNum == 22){
            Virtual::s4_f22->setText("O");
        } else if (fretNum == 23){
            Virtual::s4_f23->setText("O");
        } else if (fretNum == 24){
            Virtual::s4_f24->setText("O");
        } else if (fretNum == 25){
            Virtual::s4_f25->setText("O");
        } else if (fretNum == 26){
            Virtual::s4_f26->setText("O");
        } else if (fretNum == 27){
            Virtual::s4_f27->setText("O");
        } else if (fretNum == 28){
            Virtual::s4_f28->setText("O");
        } else if (fretNum == 29){
            Virtual::s4_f29->setText("O");
        } else if (fretNum == 30){
            Virtual::s4_f30->setText("O");
        } else if (fretNum == 31){
            Virtual::s4_f31->setText("O");
        } else if (fretNum == 32){
            Virtual::s4_f32->setText("O");
        } else if (fretNum == 33){
            Virtual::s4_f33->setText("O");
        } else if (fretNum == 34){
            Virtual::s4_f34->setText("O");
        } else if (fretNum == 35){
            Virtual::s4_f35->setText("O");
        } else if (fretNum == 36){
            Virtual::s4_f36->setText("O");
        } else if (fretNum == 37){
            Virtual::s4_f37->setText("O");
        } else if (fretNum == 38){
            Virtual::s4_f38->setText("O");
        } else if (fretNum == 39){
            Virtual::s4_f39->setText("O");
        } else if (fretNum == 40){
            Virtual::s4_f40->setText("O");
        }
    }
}

/***************************************************************\
* Name: void resetHighlight()									*
* Parameters: N/A												*
* Description: When this function is called it will reset		*
* all of the scale highlighting to nothing, so no scale is		*
* highlighted. This function is called after a new scale is		*
* selected and before the new scale is highlighted. This		*
* prevents overlapping highlighting.							*
\***************************************************************/
void Virtual::resetHighlight(){
    //String 1
    Virtual::s1_f1->setText("");
    Virtual::s1_f2->setText("");
    Virtual::s1_f3->setText("");
    Virtual::s1_f4->setText("");
    Virtual::s1_f5->setText("");
    Virtual::s1_f6->setText("");
    Virtual::s1_f7->setText("");
    Virtual::s1_f8->setText("");
    Virtual::s1_f9->setText("");
    Virtual::s1_f10->setText("");
    Virtual::s1_f11->setText("");
    Virtual::s1_f12->setText("");
    Virtual::s1_f13->setText("");
    Virtual::s1_f14->setText("");
    Virtual::s1_f15->setText("");
    Virtual::s1_f16->setText("");
    Virtual::s1_f17->setText("");
    Virtual::s1_f18->setText("");
    Virtual::s1_f19->setText("");
    Virtual::s1_f20->setText("");
    Virtual::s1_f21->setText("");
    Virtual::s1_f22->setText("");
    Virtual::s1_f23->setText("");
    Virtual::s1_f24->setText("");
    Virtual::s1_f25->setText("");
    Virtual::s1_f26->setText("");
    Virtual::s1_f27->setText("");
    Virtual::s1_f28->setText("");
    Virtual::s1_f29->setText("");
    Virtual::s1_f30->setText("");
    Virtual::s1_f31->setText("");
    Virtual::s1_f32->setText("");
    Virtual::s1_f33->setText("");
    Virtual::s1_f34->setText("");
    Virtual::s1_f35->setText("");
    Virtual::s1_f36->setText("");
    Virtual::s1_f37->setText("");
    Virtual::s1_f38->setText("");
    Virtual::s1_f39->setText("");
    Virtual::s1_f40->setText("");

    //String 2
    Virtual::s2_f1->setText("");
    Virtual::s2_f2->setText("");
    Virtual::s2_f3->setText("");
    Virtual::s2_f4->setText("");
    Virtual::s2_f5->setText("");
    Virtual::s2_f6->setText("");
    Virtual::s2_f7->setText("");
    Virtual::s2_f8->setText("");
    Virtual::s2_f9->setText("");
    Virtual::s2_f10->setText("");
    Virtual::s2_f11->setText("");
    Virtual::s2_f12->setText("");
    Virtual::s2_f13->setText("");
    Virtual::s2_f14->setText("");
    Virtual::s2_f15->setText("");
    Virtual::s2_f16->setText("");
    Virtual::s2_f17->setText("");
    Virtual::s2_f18->setText("");
    Virtual::s2_f19->setText("");
    Virtual::s2_f20->setText("");
    Virtual::s2_f21->setText("");
    Virtual::s2_f22->setText("");
    Virtual::s2_f23->setText("");
    Virtual::s2_f24->setText("");
    Virtual::s2_f25->setText("");
    Virtual::s2_f26->setText("");
    Virtual::s2_f27->setText("");
    Virtual::s2_f28->setText("");
    Virtual::s2_f29->setText("");
    Virtual::s2_f30->setText("");
    Virtual::s2_f31->setText("");
    Virtual::s2_f32->setText("");
    Virtual::s2_f33->setText("");
    Virtual::s2_f34->setText("");
    Virtual::s2_f35->setText("");
    Virtual::s2_f36->setText("");
    Virtual::s2_f37->setText("");
    Virtual::s2_f38->setText("");
    Virtual::s2_f39->setText("");
    Virtual::s2_f40->setText("");

    //String 3
    Virtual::s3_f1->setText("");
    Virtual::s3_f2->setText("");
    Virtual::s3_f3->setText("");
    Virtual::s3_f4->setText("");
    Virtual::s3_f5->setText("");
    Virtual::s3_f6->setText("");
    Virtual::s3_f7->setText("");
    Virtual::s3_f8->setText("");
    Virtual::s3_f9->setText("");
    Virtual::s3_f10->setText("");
    Virtual::s3_f11->setText("");
    Virtual::s3_f12->setText("");
    Virtual::s3_f13->setText("");
    Virtual::s3_f14->setText("");
    Virtual::s3_f15->setText("");
    Virtual::s3_f16->setText("");
    Virtual::s3_f17->setText("");
    Virtual::s3_f18->setText("");
    Virtual::s3_f19->setText("");
    Virtual::s3_f20->setText("");
    Virtual::s3_f21->setText("");
    Virtual::s3_f22->setText("");
    Virtual::s3_f23->setText("");
    Virtual::s3_f24->setText("");
    Virtual::s3_f25->setText("");
    Virtual::s3_f26->setText("");
    Virtual::s3_f27->setText("");
    Virtual::s3_f28->setText("");
    Virtual::s3_f29->setText("");
    Virtual::s3_f30->setText("");
    Virtual::s3_f31->setText("");
    Virtual::s3_f32->setText("");
    Virtual::s3_f33->setText("");
    Virtual::s3_f34->setText("");
    Virtual::s3_f35->setText("");
    Virtual::s3_f36->setText("");
    Virtual::s3_f37->setText("");
    Virtual::s3_f38->setText("");
    Virtual::s3_f39->setText("");
    Virtual::s3_f40->setText("");

    //String 4
    Virtual::s4_f1->setText("");
    Virtual::s4_f2->setText("");
    Virtual::s4_f3->setText("");
    Virtual::s4_f4->setText("");
    Virtual::s4_f5->setText("");
    Virtual::s4_f6->setText("");
    Virtual::s4_f7->setText("");
    Virtual::s4_f8->setText("");
    Virtual::s4_f9->setText("");
    Virtual::s4_f10->setText("");
    Virtual::s4_f11->setText("");
    Virtual::s4_f12->setText("");
    Virtual::s4_f13->setText("");
    Virtual::s4_f14->setText("");
    Virtual::s4_f15->setText("");
    Virtual::s4_f16->setText("");
    Virtual::s4_f17->setText("");
    Virtual::s4_f18->setText("");
    Virtual::s4_f19->setText("");
    Virtual::s4_f20->setText("");
    Virtual::s4_f21->setText("");
    Virtual::s4_f22->setText("");
    Virtual::s4_f23->setText("");
    Virtual::s4_f24->setText("");
    Virtual::s4_f25->setText("");
    Virtual::s4_f26->setText("");
    Virtual::s4_f27->setText("");
    Virtual::s4_f28->setText("");
    Virtual::s4_f29->setText("");
    Virtual::s4_f30->setText("");
    Virtual::s4_f31->setText("");
    Virtual::s4_f32->setText("");
    Virtual::s4_f33->setText("");
    Virtual::s4_f34->setText("");
    Virtual::s4_f35->setText("");
    Virtual::s4_f36->setText("");
    Virtual::s4_f37->setText("");
    Virtual::s4_f38->setText("");
    Virtual::s4_f39->setText("");
    Virtual::s4_f40->setText("");
}
