#include "StdAfx.h"
#include "virtual.h"

/****************************************************************************************\
* Dynamics Functions				  													 *
\****************************************************************************************/
/***************************************************************\
* Name: void virFortissimoPressed()								*
* Parameters: N/A												*
* Description: When the Fortissimo button is pressed by the user*
* this function is called. It updates the noteVelocity variable	*
* with the proper value by calling setCurDynamic(int), and high-*
* lights the fortissimo button on the GUI while unhighlighting  *
* the other 3 dynamic buttons.									*
\***************************************************************/
void Virtual::virFortissimoPressed(){
    setCurDynamic(120);

    Virtual::virPianissimoBtn->setStyleSheet("");
    Virtual::virPianoBtn->setStyleSheet("");
    Virtual::virForteBtn->setStyleSheet("");
    Virtual::virFortissimoBtn->setStyleSheet("background: rgb(210, 255, 255);");
}

/***************************************************************\
* Name: void virFortePressed()									*
* Parameters: N/A												*
* Description: When the Forte button is pressed by the user		*
* this function is called. It updates the noteVelocity variable	*
* with the proper value by calling setCurDynamic(int), and high-*
* lights the Forte button on the GUI while unhighlighting		*
* the other 3 dynamic buttons.									*
\***************************************************************/
void Virtual::virFortePressed(){
    setCurDynamic(88);

    Virtual::virPianissimoBtn->setStyleSheet("");
    Virtual::virPianoBtn->setStyleSheet("");
    Virtual::virForteBtn->setStyleSheet("background: rgb(210, 255, 255);");
    Virtual::virFortissimoBtn->setStyleSheet("");
}

/***************************************************************\
* Name: void virPianoPressed()									*
* Parameters: N/A												*
* Description: When the Piano button is pressed by the user		*
* this function is called. It updates the noteVelocity variable	*
* with the proper value by calling setCurDynamic(int), and high-*
* lights the Piano button on the GUI while unhighlighting		*
* the other 3 dynamic buttons.									*
\***************************************************************/
void Virtual::virPianoPressed(){
    setCurDynamic(56);

    Virtual::virPianissimoBtn->setStyleSheet("");
    Virtual::virPianoBtn->setStyleSheet("background: rgb(210, 255, 255);");
    Virtual::virForteBtn->setStyleSheet("");
    Virtual::virFortissimoBtn->setStyleSheet("");
}

/***************************************************************\
* Name: void virPianissimoPressed()								*
* Parameters: N/A												*
* Description: When the Pianissimo button is pressed by the user*
* this function is called. It updates the noteVelocity variable	*
* with the proper value by calling setCurDynamic(int), and high-*
* lights the Pianissimo button on the GUI while unhighlighting	*
* the other 3 dynamic buttons.									*
\***************************************************************/
void Virtual::virPianissimoPressed(){
    setCurDynamic(24);

    Virtual::virPianissimoBtn->setStyleSheet("background: rgb(210, 255, 255);");
    Virtual::virPianoBtn->setStyleSheet("");
    Virtual::virForteBtn->setStyleSheet("");
    Virtual::virFortissimoBtn->setStyleSheet("");
}
