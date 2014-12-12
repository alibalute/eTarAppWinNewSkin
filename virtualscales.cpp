#include "StdAfx.h"
#include "virtualscales.h"

/*****************************************************************************************\
 * Virtual Scale Variables															   	  *
\*****************************************************************************************/
const int virScaleArray[16][7] =
{
    {4, 4, 2, 4, 4, 4, 2},	//major
    {4, 2, 4, 4, 2, 6, 2},	//minor
    {3, 3, 4, 4, 2, 4, 4},  //shoor
    {3, 5, 2, 4, 2, 4, 4},  //homayun
    {3, 4, 3, 4, 3, 4, 3},	//segah
    {3, 5, 2, 4, 3, 5, 2},	//chargah
    {4, 2, 4, 4, 2, 4 ,4},  //natural minor
    {4, 2, 4, 4, 4, 4, 2},  //melodic minor
    {4, 2, 4, 4, 2, 6, 2},	//harmonic minor
    {4, 4, 2, 4, 4, 4, 2},  //ionian
    {4, 2, 4, 4, 4, 2, 4},  //dorian
    {2, 4, 4, 4, 2, 4, 4},  //phrygian
    {4, 4, 4, 2, 4, 4, 2},  //lydian
    {4, 4, 2, 4, 4, 2, 4},  //mixolydian
    {4, 2, 4, 4, 2, 4, 4},  //aeolian
    {2, 4, 4, 2, 4, 4, 4},  //locrian

};

const int virKeySigValues[16][24] = 
{
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0}, //major
    {-3, 0,	4, 0, -1, 0, 6,	0, 1, 0, -4, 0,	3, 0, -2, 0, 5, 0, 0, 0, -5, 0, 2, 0}, //minor
    {-3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0, 0, 0, -5, 0, 2, 0}, //shoor
    {-3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0, 0, 0, -5, 0, 2, 0}, //humayun
    {0, 2, 0, -3, 0, 4,	0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0, 0, 0, -5}, //segah
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //chargah
    {-3, 0,	4, 0, -1, 0, 6,	0, 1, 0, -4, 0,	3, 0, -2, 0, 5, 0, 0, 0, -5, 0, 2, 0},  //natural minor
    {-3, 0,	4, 0, -1, 0, 6,	0, 1, 0, -4, 0,	3, 0, -2, 0, 5, 0, 0, 0, -5, 0, 2, 0},  //melodic minor
    {-3, 0,	4, 0, -1, 0, 6,	0, 1, 0, -4, 0,	3, 0, -2, 0, 5, 0, 0, 0, -5, 0, 2, 0},	//harmonic minor
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //ionian
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //dorian
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //phrygian
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //lydian
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //mixolydian
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //aeolian
    {0, 0, -5, 0, 2, 0, -3, 0, 4, 0, -1, 0, 6, 0, 1, 0, -4, 0, 3, 0, -2, 0, 5, 0},  //locrian

};

const int virLowestNote = 72;
unsigned int virNoteBuffer;
//int *virNoteArrayPtr;
int virNoteArray[32];

//Major = 0; Minor = 1; Shoor = 2; Humayun = 3; Segah = 4; Chargah = 5
int currentScaleIndex = 0; 

int currentTonicValue = 0; //C = 0; F = 10; 7 = Ek

/*****************************************************************************************\
 * Virtual Scale Functions															   	  *
\*****************************************************************************************/
/***************************************************************\
* Name: virScaleSelected(int)								    *
* Parameters: int virScaleSelect - the selected scale index		*
*														value   *
* Description: When the user selects a scale from the			*
* menu this function will take the index value, look up the		*
* corresponding values at that row in a multidimensional array, *
* and will fill another array with those values. 				*
\***************************************************************/
void virScaleSelected(int virScaleIndex){
    int i = 0;
    int scaleCount = 7;

    currentScaleIndex = virScaleIndex;

    //the first note is 72 (the lowest note) + the offset from tonic selection
    virNoteBuffer = virLowestNote + currentTonicValue;

    //do while scaleCount < 14 because it starts at 7, so 1 octave
    do {
        if (virNoteBuffer >= 96 ) { //within the playable range
            virNoteArray[scaleCount] = virNoteBuffer;   //put into array
            virNoteBuffer = virNoteBuffer + virScaleArray[virScaleIndex][i%7];  //move to next note
            scaleCount++;
            i++;
        } else {
            virNoteBuffer = virNoteBuffer + virScaleArray[virScaleIndex][i%7];  //move to next note
            i++;
        }
    }while (scaleCount < 14);

    //fills up an octave before
    for (int i = 0; i < 7; i++) {
        virNoteArray[i] = virNoteArray[i+7] - 24;
    }

    //takes the first octave and determines the rest of the notes
    // 7 - 25 will fill the rest of the array
    for (int j = 7; j < 25; j++) {
        //adds 24 to get an octave above
        virNoteArray[j+7] = virNoteArray[j] + 24;
    }
}

/***************************************************************\
* Name: virTonicSelect(int)									    *
* Parameters: int virTonic - the selected tonic index value		*
* Description: This function is called when the user picks a new*
* tonic value. It passes the value to the function that			*
* generates the note array, then calls the function that		*
* highlights every note in the selected scale with a 'O'.		*
\***************************************************************/
void Virtual::virTonicSelect(int virTonic){
    virTonicSelected(virTonic);
    highlightScale();
}

/***************************************************************\
* Name: virTonicSelected(int)									*
* Parameters: int virTonicSelect - the selected tonic index		*	
*														value   *
* Description: When the user selects a tonic from the drop down *
* menu or right clicking a note, this function will take		*
* that index value, look up the corresponding values at that row*
* in a multidimensional array and will fill another array with	*
* those values.													*
\***************************************************************/
void virTonicSelected(int virTonicValue){
    int i = 0;
    int scaleCount = 7;
    //cout << "Tonic: " << virTonicValue << "\n";

    currentTonicValue = virTonicValue;

    //the first note is 72 (the lowest note) + the offset from tonic selection
    virNoteBuffer = virLowestNote + currentTonicValue;

    //do while scaleCount < 14 because it starts at 7, so 1 octave
    do {
        if (virNoteBuffer >= 96 ) { //within the playable range
            virNoteArray[scaleCount] = virNoteBuffer;   //put into array
            virNoteBuffer = virNoteBuffer + virScaleArray[currentScaleIndex][i%7];  //move to next note
            scaleCount++;
            i++;
        } else {
            virNoteBuffer = virNoteBuffer + virScaleArray[currentScaleIndex][i%7];  //move to next note
            i++;
        }
    }while (scaleCount < 14);

    //fills up an octave before
    for (int i = 0; i < 7; i++) {
        virNoteArray[i] = virNoteArray[i+7] - 24;
    }

    //takes the first octave and determines the rest of the notes
    // 7 - 25 will fill the rest of the array
    for (int j = 7; j < 25; j++) {
        //adds 24 to get an octave above
        virNoteArray[j+7] = virNoteArray[j] + 24;
    }
}

/***************************************************************\
* Name: getArrayPosition(int)								    *
* Parameters: int virNoteNum - note to find position for	    *
* Description: This function is passed a note number and will	*
* find the position in the scale array that note number is at,  *
* or if its not in the array, it will return the closest note to*
* it. It then returns the position of the note in the scale		*
* array as an int.												*
\***************************************************************/
int getArrayPosition(int virNoteNum){
    int arrayPosition;

    //goes through the whole array
    for (int m = 0; m < 32; m++) {
        //if the note played is between two notes, or equal to the higher note
        if (virNoteNum > virNoteArray[m] && virNoteNum <= virNoteArray[m+1]) {
            arrayPosition = m+1;
        } else if (virNoteNum == virNoteArray[m]) {  //if equal to the lower note
            arrayPosition = m;
        }
    }
    return arrayPosition;
}

/***************************************************************\
* Name: getVirNoteArray()									    *
* Parameters: N/A												*
* Description: This function returns a pointer to the scale		*
* note array so it can be accessed anywhere.					*
\***************************************************************/
int *getVirNoteArray(){
    int *virNoteArrayPtr = virNoteArray;
    return virNoteArrayPtr;
}

/***************************************************************\
* Name: virMajorPressed()									    *
* Parameters: N/A												*
* Description: When the major button is pressed on the GUI,		*
* it calls virScaleSelected() with the right index value for	*
* a major scale, then highlights the entire scale with 'O'. Then*
* it changes the background of the major button to a blue color	*
* and resets the background of every other scale button to		*
* blank. This is to indicate that major scale is selected.		*
\***************************************************************/
void Virtual::virMajorPressed(){
    virScaleSelected(0);
    highlightScale();

    virScaleMenu->setStyleSheet("background: white;");
    Virtual::virMajorBtn->setStyleSheet("background: rgb(210, 255, 255);");
    Virtual::virMinorBtn->setStyleSheet("");
    Virtual::virShoorBtn->setStyleSheet("");
    Virtual::virHumBtn->setStyleSheet("");
    Virtual::virSegahBtn->setStyleSheet("");
    Virtual::virCharBtn->setStyleSheet("");
}

/***************************************************************\
* Name: virMinorPressed()									    *
* Parameters: N/A												*
* Description: When the minor button is pressed on the GUI,		*
* it calls virScaleSelected() with the right index value for	*
* a minor scale, then highlights the entire scale with 'O'. Then*
* it changes the background of the minor button to a blue color	*
* and resets the background of every other scale button to		*
* blank. This is to indicate that minor scale is selected.		*
\***************************************************************/
void Virtual::virMinorPressed(){
    virScaleSelected(1);
    highlightScale();

    virScaleMenu->setStyleSheet("background: white;");
    Virtual::virMajorBtn->setStyleSheet("");
    Virtual::virMinorBtn->setStyleSheet("background: rgb(210, 255, 255);");
    Virtual::virShoorBtn->setStyleSheet("");
    Virtual::virHumBtn->setStyleSheet("");
    Virtual::virSegahBtn->setStyleSheet("");
    Virtual::virCharBtn->setStyleSheet("");
}

/***************************************************************\
* Name: virShoorPressed()									    *
* Parameters: N/A												*
* Description: When the shoor button is pressed on the GUI,		*
* it calls virScaleSelected() with the right index value for	*
* a shoor scale, then highlights the entire scale with 'O'. Then*
* it changes the background of the shoor button to a blue color	*
* and resets the background of every other scale button to		*
* blank. This is to indicate that shoor scale is selected.		*
\***************************************************************/
void Virtual::virShoorPressed(){
    virScaleSelected(2);
    highlightScale();

    virScaleMenu->setStyleSheet("background: white;");
    Virtual::virMajorBtn->setStyleSheet("");
    Virtual::virMinorBtn->setStyleSheet("");
    Virtual::virShoorBtn->setStyleSheet("background: rgb(210, 255, 255);");
    Virtual::virHumBtn->setStyleSheet("");
    Virtual::virSegahBtn->setStyleSheet("");
    Virtual::virCharBtn->setStyleSheet("");
}

/***************************************************************\
* Name: virHumayunPressed()									    *
* Parameters: N/A												*
* Description: When the humayun button is pressed on the GUI,	*
* it calls virScaleSelected() with the right index value for	*
* a humayun scale, then highlights the entire scale with 'O'.	*
* Then it changes the background of the humayun button to a blue*
* color and resets the background of every other scale button to*
* blank. This is to indicate that humayun scale is selected.	*
\***************************************************************/
void Virtual::virHumayunPressed(){
    virScaleSelected(3);
    highlightScale();

    virScaleMenu->setStyleSheet("background: white;");
    Virtual::virMajorBtn->setStyleSheet("");
    Virtual::virMinorBtn->setStyleSheet("");
    Virtual::virShoorBtn->setStyleSheet("");
    Virtual::virHumBtn->setStyleSheet("background: rgb(210, 255, 255);");
    Virtual::virSegahBtn->setStyleSheet("");
    Virtual::virCharBtn->setStyleSheet("");
}

/***************************************************************\
* Name: virSegahPressed()									    *
* Parameters: N/A												*
* Description: When the segah button is pressed on the GUI,		*
* it calls virScaleSelected() with the right index value for	*
* a segah scale, then highlights the entire scale with 'O'. Then*
* it changes the background of the segah button to a blue color	*
* and resets the background of every other scale button to		*
* blank. This is to indicate that segah scale is selected.		*
\***************************************************************/
void Virtual::virSegahPressed(){
    virScaleSelected(4);
    highlightScale();

    virScaleMenu->setStyleSheet("background: white;");
    Virtual::virMajorBtn->setStyleSheet("");
    Virtual::virMinorBtn->setStyleSheet("");
    Virtual::virShoorBtn->setStyleSheet("");
    Virtual::virHumBtn->setStyleSheet("");
    Virtual::virSegahBtn->setStyleSheet("background: rgb(210, 255, 255);");
    Virtual::virCharBtn->setStyleSheet("");
}

/***************************************************************\
* Name: virChargahPressed()									    *
* Parameters: N/A												*
* Description: When the chargah button is pressed on the GUI,	*
* it calls virScaleSelected() with the right index value for	*
* a chargah scale, then highlights the entire scale with 'O'.	*
* Then it changes the background of the chargah button to a blue*
* color and resets the background of every other scale button to*
* blank. This is to indicate that chargah scale is selected.	*
\***************************************************************/
void Virtual::virChargahPressed(){
    virScaleSelected(5);
    highlightScale();

    virScaleMenu->setStyleSheet("background: white;");
    Virtual::virMajorBtn->setStyleSheet("");
    Virtual::virMinorBtn->setStyleSheet("");
    Virtual::virShoorBtn->setStyleSheet("");
    Virtual::virHumBtn->setStyleSheet("");
    Virtual::virSegahBtn->setStyleSheet("");
    Virtual::virCharBtn->setStyleSheet("background: rgb(210, 255, 255);");
}

void Virtual::virOtherScaleSelected(int sIndex){
    int scaleIndexVal = sIndex + 6;
    virScaleSelected(scaleIndexVal);
    highlightScale();

    virScaleMenu->setStyleSheet("background: rgb(210, 255, 255);");
    virMajorBtn->setStyleSheet("");
    virMinorBtn->setStyleSheet("");
    virShoorBtn->setStyleSheet("");
    virHumBtn->setStyleSheet("");
    virSegahBtn->setStyleSheet("");
    virCharBtn->setStyleSheet("");
}

/***************************************************************\
* Name: getVirKeyValue()									    *
* Parameters: N/A												*
* Description: Returns the key signature value according to the	*
* MIDI Standard from a multidimensional array based on the		*
* currently selected Scale and Tonic.							*
\***************************************************************/
//Major = 0; Minor = 1; Shoor = 2; Humayun = 3; Segah = 4; Chargah = 5
int getVirKeyValue(){
    return virKeySigValues[currentScaleIndex][currentTonicValue];
}
