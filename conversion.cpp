#include "StdAfx.h"
#include "conversion.h"

/****************************************************************************************\
* Note Conversion Variables															     *
\****************************************************************************************/
MainWindowImpl *conv_me;

/****************************************************************************************\
* Note Conversion Functions															     *
\****************************************************************************************/
/***************************************************************\
* Name: get24NoteNumber(unsigned int, unsigned int)				*
* Parameters: unsigned int noteNum - the note number of a		*
* played note													*
* unsigned int pBend - the pitch bend value received from eTar  *
* Description: This function will accept a note number on a		*
* 12-note scale and pitch bend value from the eTar and convert	*
* it to its 24-note equivalent. It uses the pitch bend value	*
* to determine if it is a quarter tone or not.					*
\***************************************************************/
unsigned int get24NoteNumber(unsigned int noteNum, unsigned int pBend) {
    unsigned int tempNote;

    //checks if pitch bend is for semi-tone or quarter-tone
    if (pBend == 0x2000) {
        //if semi-tone note number is not offset
        tempNote = noteNum * 2;
    } else if (pBend == 0x2800) {
        //if quarter-tone note number is offset by 1
        tempNote = (noteNum * 2) + 1;
    }

    return tempNote;
}

/***************************************************************\
* Name: get12NoteNumber(unsigned int)							*
* Parameters: unsigned int noteNum - the note number of a		*
* played note													*
* Description: This function will accept a note number on a		*
* 24-note scale and convert it to a 12-note scale number. It	*
* checks if it is divisible by 2 to determine if it was a		*
* quarter-tone or semi-tone, and adjust the number accordingly. *
\***************************************************************/
unsigned int get12NoteNumber(unsigned int noteNum) {
    unsigned int tempNote;

    if (noteNum % 2 == 0) {
        tempNote = noteNum / 2;
    } else if (noteNum % 2 != 0) {
        tempNote = (noteNum - 1) / 2;
    }

    return tempNote;
}

/***************************************************************\
* Name: indexToNoteNum(int)										*
* Parameters: int indexNum - the index value of the individual	*
* string tuning selection drop down menu						*
* Description: This function will convert the received index	*
* value to its related base note number. It is used to obtain	*
* the base note number for individual string tuning.			*
\***************************************************************/
int indexToNoteNum(int indexNum, int stringNum){
	int octave;
    conv_me = getWindowPointer();
	if (stringNum == 1){
		octave = conv_me->string1oct->value();
	} else if (stringNum == 2){
		octave = conv_me->string2oct->value();
	} else if (stringNum == 3){
		octave = conv_me->string3oct->value();
	} else if (stringNum == 4){
		octave = conv_me->string4oct->value();
	}
    
    return indexNum + ((octave+1) * 24);
}

/***************************************************************\
* Name: noteNameToIndex(char*)									*
* Parameters: char* myNoteName - the name of the note in text	*
* Description: This function will convert the received note name*
* to its related index number on drop down menus.				*
\***************************************************************/
int noteNameToIndex(char* myNoteName){
    if (strcmp(myNoteName, "C") == 0){
        return 0;
    } else if (strcmp(myNoteName, "Cs") == 0){
        return 1;
    } else if (strcmp(myNoteName, "C#") == 0){
        return 2;
    } else if (strcmp(myNoteName, "Dk") == 0){
        return 3;
    } else if (strcmp(myNoteName, "D") == 0){
        return 4;
    } else if (strcmp(myNoteName, "Ds") == 0){
        return 5;
    } else if (strcmp(myNoteName, "D#") == 0){
        return 6;
    } else if (strcmp(myNoteName, "Ek") == 0){
        return 7;
    } else if (strcmp(myNoteName, "E") == 0){
        return 8;
    } else if (strcmp(myNoteName, "Es") == 0){
        return 9;
    } else if (strcmp(myNoteName, "F") == 0){
        return 10;
    } else if (strcmp(myNoteName, "Fs") == 0){
        return 11;
    } else if (strcmp(myNoteName, "F#") == 0){
        return 12;
    } else if (strcmp(myNoteName, "Gk") == 0){
        return 13;
    } else if (strcmp(myNoteName, "G") == 0){
        return 14;
    } else if (strcmp(myNoteName, "Gs") == 0){
        return 15;
    } else if (strcmp(myNoteName, "G#") == 0){
        return 16;
    } else if (strcmp(myNoteName, "Ak") == 0){
        return 17;
    } else if (strcmp(myNoteName, "A") == 0){
        return 18;
    } else if (strcmp(myNoteName, "As") == 0){
        return 19;
    } else if (strcmp(myNoteName, "A#") == 0){
        return 20;
    } else if (strcmp(myNoteName, "Bk") == 0){
        return 21;
    } else if (strcmp(myNoteName, "B") == 0){
        return 22;
    } else if (strcmp(myNoteName, "Bs") == 0){
        return 23;
    }
}

/****************************************************************************************\
* Scale Misc Functions																     *
\****************************************************************************************/
/***************************************************************\
* Name: getScaleIndex(char*)									*
* Parameters: char* scaleName - name of scale to load			*
* Description: This function accepts the name of which scale	*
* is to be loaded from a profile, and returns its index value	*
* relative to the Scale drop down menu as an integer.			*
\***************************************************************/
int getScaleIndex(char* scaleName){
    if (strcmp(scaleName, "Major") == 0) {
        return 0;
    } else if (strcmp(scaleName, "Minor") == 0) {
        return 1;
    } else if (strcmp(scaleName, "Shoor") == 0) {
        return 2;
    } else if (strcmp(scaleName, "Humayun") == 0) {
        return 3;
    } else if (strcmp(scaleName, "Segah") == 0) {
        return 4;
    } else if (strcmp(scaleName, "Chargah") == 0) {
        return 5;
    } else if (strcmp(scaleName, "Natural Minor") == 0) {
        return 6;
    } else if (strcmp(scaleName, "Melodic Minor") == 0) {
        return 7;
    } else if (strcmp(scaleName, "Harmonic Minor") == 0) {
        return 8;
    } else if (strcmp(scaleName, "Ionian") == 0) {
        return 9;
    } else if (strcmp(scaleName, "Dorian") == 0) {
        return 10;
    } else if (strcmp(scaleName, "Phrygian") == 0) {
        return 11;
    } else if (strcmp(scaleName, "Lydian") == 0) {
        return 12;
    } else if (strcmp(scaleName, "Mixolydian") == 0) {
        return 13;
    } else if (strcmp(scaleName, "Aeolian") == 0) {
        return 14;
    } else if (strcmp(scaleName, "Locrian") == 0) {
        return 15;
    }
}

/***************************************************************\
* Name: QString getScaleName()									*
* Parameters: int tmpIndex - index value to get scale name		*
* Description: This function will return the name of the scale  *
* that is at the index tmpIndex in the scale drop down.			*
\***************************************************************/
QString getScaleName(int tmpIndex){
	QString tmpStr;

	if (tmpIndex == 0){
		tmpStr = "Major";
	} else if (tmpIndex == 1){
		tmpStr = "Minor";
	} else if (tmpIndex == 2){
		tmpStr = "Shoor";
	} else if (tmpIndex == 3){
		tmpStr = "Humayun";
	} else if (tmpIndex == 4){
		tmpStr = "Segah";
	} else if (tmpIndex == 5){
		tmpStr = "Chargah";
	} else if (tmpIndex == 6){
		tmpStr = "Natural Minor";
	} else if (tmpIndex == 7){
		tmpStr = "Melodic Minor";
	} else if (tmpIndex == 8){
		tmpStr = "Harmonic Minor";
	} else if (tmpIndex == 9){
		tmpStr = "Ionian";
	} else if (tmpIndex == 10){
		tmpStr = "Dorian";
	} else if (tmpIndex == 11){
		tmpStr = "Phrygian";
	} else if (tmpIndex == 12){
		tmpStr = "Lydian";
	} else if (tmpIndex == 13){
		tmpStr = "Mixolydian";
	} else if (tmpIndex == 14){
		tmpStr = "Aeolian";
	} else if (tmpIndex == 15){
		tmpStr = "Locrian";
	}

	return tmpStr;
}

/***************************************************************\
* Name: QString getTonicName()									*
* Parameters: int tmpIndex - index value to get scale name		*
* Description: This function will return the name of the tonic  *
* that is at the index tmpIndex in the tonic drop down.			*
\***************************************************************/
QString getTonicName(int tmpIndex){
	QString tmpStr;

	if (tmpIndex == 0){
		tmpStr = "C";
	} else if (tmpIndex == 1){
		tmpStr = "Cs";
	} else if (tmpIndex == 2){
		tmpStr = "C#";
	} else if (tmpIndex == 3){
		tmpStr = "Dk";
	} else if (tmpIndex == 4){
		tmpStr = "D";
	} else if (tmpIndex == 5){
		tmpStr = "Ds";
	} else if (tmpIndex == 6){
		tmpStr = "D#";
	} else if (tmpIndex == 7){
		tmpStr = "Ek";
	} else if (tmpIndex == 8){
		tmpStr = "E";
	} else if (tmpIndex == 9){
		tmpStr = "Es";
	} else if (tmpIndex == 10){
		tmpStr = "F";
	} else if (tmpIndex == 11){
		tmpStr = "Fs";
	} else if (tmpIndex == 12){
		tmpStr = "F#";
	} else if (tmpIndex == 13){
		tmpStr = "Gk";
	} else if (tmpIndex == 14){
		tmpStr = "G";
	} else if (tmpIndex == 15){
		tmpStr = "Gs";
	} else if (tmpIndex == 16){
		tmpStr = "G#";
	} else if (tmpIndex == 17){
		tmpStr = "Ak";
	} else if (tmpIndex == 18){
		tmpStr = "A";
	} else if (tmpIndex == 19){
		tmpStr = "As";
	} else if (tmpIndex == 20){
		tmpStr = "A#";
	} else if (tmpIndex == 21){
		tmpStr = "Bk";
	} else if (tmpIndex == 22){
		tmpStr = "B";
	} else if (tmpIndex == 23){
		tmpStr = "Bs";
	}

	return tmpStr;
}

#ifdef windows
/***************************************************************\
* Name: wchar_t* convertCharToWchar(char*)					    *
* Parameters: char* myString - string to convert to Wchar	    *
* Description: This function will accept a char* string and		*
* convert it to a wchar_t* type for use with functions that		*
* require a WCHAR parameter. The converted string is returned	*
* by the function.												*
\***************************************************************/
wchar_t * convertCharToWchar(char * myString){
    DWORD dwNumber;
    wchar_t * myConvertedString;

    //get number of characters in string
    dwNumber = MultiByteToWideChar (CP_ACP, 0, myString, -1, NULL, 0);

    //allocate memory for that many characters
    myConvertedString = new wchar_t[dwNumber];

    if(!myConvertedString)
    {
        //if memory did not allocate correct, delete
        delete []myConvertedString;
    } else {
        //convert 'myString' to wchar_t* and put into 'myConvertedString'
        MultiByteToWideChar (CP_ACP, 0, myString, -1, myConvertedString, dwNumber );
        //return converted string
        return myConvertedString;
    }
}
#endif
