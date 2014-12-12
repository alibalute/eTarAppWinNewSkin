#include "StdAfx.h"
#include "virtual.h"

/*****************************************************************************************\
 * Virtual Transpose Variables														   	  *
\*****************************************************************************************/
int virCurTranspose = 0;

/*****************************************************************************************\
 * Virtual Transpose Functions														   	  *
\*****************************************************************************************/
/***************************************************************\
* Name: void virTransUpPressed()								*
* Parameters: N/A												*
* Description: When the user pressed the transpose up button on	*
* the GUI, this function is called. Since the notes are on a	*
* 24-scale, transpose value is incremented by 2 to jump a		*
* semi-tone. If the value goes above 24 or below -24, the value	*
* gets set to 24 or -24. These are the limits. The transpose	*
* value is shown on the GUI in a range of -12 to 12 so the		*
* value is divided by 2 when you place it into the QString.		*
\***************************************************************/
void Virtual::virTransUpPressed(){
    QString virTransText, virTransValue;

    virCurTranspose = virCurTranspose + 2;

    if (virCurTranspose > 24){
        virCurTranspose = 24;
    } else if (virCurTranspose < -24){
        virCurTranspose = -24;
    }

#ifdef withConsole
    cout << "Transpose: " << virCurTranspose / 2 << "\n";
#endif
    virTransValue.setNum(virCurTranspose / 2);

    if (virCurTranspose > 0){
        virTransText = "+";
        virTransText.append(virTransValue);
    } else if (virCurTranspose < 0){
        virTransText = virTransValue;
    } else if (virCurTranspose == 0) {
        virTransText = "+/-0";
    }
//    Virtual::virTransLbl->setText(virTransText);
}

/***************************************************************\
* Name: void virTransDownPressed()								*
* Parameters: N/A												*
* Description: When the user pressed the transpose down button  * 
* on the GUI, this function is called. Since the notes are on a	*
* 24-scale, transpose value is decremented by 2 to jump a		*
* semi-tone. If the value goes above 24 or below -24, the value	*
* gets set to 24 or -24. These are the limits. The transpose	*
* value is shown on the GUI in a range of -12 to 12 so the		*
* value is divided by 2 when you place it into the QString.		*
\***************************************************************/
void Virtual::virTransDownPressed(){
    QString virTransText, virTransValue;

    virCurTranspose = virCurTranspose - 2;

    if (virCurTranspose > 24){
        virCurTranspose = 24;
    } else if (virCurTranspose < -24){
        virCurTranspose = -24;
    }
#ifdef withConsole
    cout << "Transpose: " << virCurTranspose / 2 << "\n";
#endif
    virTransValue.setNum(virCurTranspose / 2);

    if (virCurTranspose > 0){
        virTransText = "+";
        virTransText.append(virTransValue);
    } else if (virCurTranspose < 0){
        virTransText.setNum(virCurTranspose / 2);
    } else if (virCurTranspose == 0) {
        virTransText = "+/-0";
    }

//    Virtual::virTransLbl->setText(virTransText);
}

/***************************************************************\
* Name: int getCurTranspose()									*
* Parameters: N/A												*
* Description: This function returns the current transpose		*
* value. It is used when a key is pressed to determine how many *
* steps to change the note number for transpose.				*
\***************************************************************/
int getCurTranspose(){
    return virCurTranspose;
}
