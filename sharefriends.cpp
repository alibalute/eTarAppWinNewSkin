#include "StdAfx.h"
#include "sharewindow.h"
#include "virtual.h"
#include "conversion.h"
#include "mainwindowimpl.h"
#include <fstream>

Virtual* shrFriendVir;
sharewindow* shrFriendPtr;

/***************************************************************\
* Name: bool isFriendListEmpty()								*
* Parameters: N/A												*
* Description: This function will open the friendslist file		*
* and determine if it is empty or not. It will return a TRUE    *
* if is IS empty, and a FALSE if it IS NOT empty.               *
\***************************************************************/
bool sharewindow::isFriendListEmpty(){
    FILE* friendList;
    long fileSize;

#ifdef macosx
    #ifdef freeVersion
        friendList = fopen("vTar Lite.app/Contents/Resources/friendlist.vtar", "rb");
    #else
        friendList = fopen("vTar.app/Contents/Resources/friendlist.vtar", "rb");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        friendList = fopen("/usr/share/vTar Lite/Data/friendlist.vtar", "rb");
    #else
        friendList = fopen("/usr/share/vTar/Data/friendlist.vtar", "rb");
    #endif
#else
    friendList = fopen("friendlist.vtar", "rb");
#endif

    fseek(friendList, 0, SEEK_END);
    fileSize = ftell(friendList);
    rewind(friendList);
    fclose(friendList);

    if (fileSize == 0){
        return true;
    } else if (fileSize != 0){
        return false;
    }
}

/****************************************************************************************\
* Sharing Friend List Functions															 *
\****************************************************************************************/
/***************************************************************\
* Name: void updateFriendList()									*
* Parameters: N/A												*
* Description: When this function is called it updates the		*
* friends list combo boxes on both the main GUI and the share	*
* window. Friends are saved in a file. This function opens the  *
* file, reads it line by line and tokenizes the input into		*
* friend name and friend email. It places friend name into a	*
* drop down menu and then closes the file once all names have	*
* been read.													*
\***************************************************************/
void sharewindow::updateFriendList(){
    FILE* friendList;
    char thisLine[1000];
    char* pch;
    int nameCount = 0;
    QString friendName;

    shrFriendPtr = getSharePtr();
    shrFriendVir = getVirtualPointer();

    shrFriendList->clear();
//    shrFriendVir->virShareBox->clear();
    shrGrpFriendList->clear();
    shrFrEditList->clear();

    if (isFriendListEmpty() == false){
#ifdef macosx
    #ifdef freeVersion
        friendList = fopen("vTar Lite.app/Contents/Resources/friendlist.vtar", "r");
    #else
        friendList = fopen("vTar.app/Contents/Resources/friendlist.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        friendList = fopen("/usr/share/vTar Lite/Data/friendlist.vtar", "r");
    #else
        friendList = fopen("/usr/share/vTar/Data/friendlist.vtar", "r");
    #endif
#else
        friendList = fopen("friendlist.vtar", "r");
#endif
        while(!feof(friendList)){
            fgets(thisLine, sizeof(thisLine), friendList);
            pch = strtok(thisLine, ",");
            nameCount++;
            friendName = pch;
            while (pch != NULL){
                pch = strtok(NULL, ",");
                if (pch == NULL){
                    cout << "pch is null at namecount == " << nameCount << "\n";
                } else {
                    nameCount++;
                }

                if (nameCount == 2){
                    nameCount = 0;
                    friendName.remove(QChar('\n'));
//                    shrFriendVir->virShareBox->addItem(friendName);
                    shrFriendList->addItem(friendName);
                    shrGrpFriendList->addItem(friendName);
                    shrFrEditList->addItem(friendName);
                    friendName.clear();
                    break;
                }

            }

        }
        fclose(friendList);
    } else {
        shrFriendList->clear();
//        shrFriendVir->virShareBox->clear();
        shrGrpFriendList->clear();
        shrFrEditList->clear();
    }
}

/***************************************************************\
* Name: void shrAddFriend()										*
* Parameters: N/A												*
* Description: When the user clicks the add friend button this	*
* function is called and changes the share stacked widget to the*
* add friend page.												*
\***************************************************************/
void sharewindow::shrAddFriend(){
    shrFriendName->clear();
    shrFriendEmail->clear();
    shareStack->setCurrentIndex(2);
}

/***************************************************************\
* Name: void shrFriendAdd()           							*
* Parameters: N/A												*
* Description: This function is called when the user clicks the *
* button to save a friend. It checks the Name and E-mail field  *
* to see if they are valid, and if they are, it will open the   *
* friend list document and write the information into it on     *
* a new line.                                                   *
\***************************************************************/
void sharewindow::shrFriendAdd(){
    QString tempFStr;
    QByteArray tempFBA;
    char* tempCharPtr;
    char friendAddStr[1000];
    size_t myStrLen;
    FILE* friendList;

    tempFStr = shrFriendName->text();
    if (tempFStr != "" && tempFStr.startsWith(" ") == false){
        tempFBA = tempFStr.toLocal8Bit();
        tempCharPtr = tempFBA.data();

        if (isFriendListEmpty() == false){
            strcpy(friendAddStr, "\n");
            strcat(friendAddStr, tempCharPtr);
        } else {
            strcpy(friendAddStr, tempCharPtr);
        }
        strcat(friendAddStr, ",");

        tempFStr = shrFriendEmail->text();
        if (tempFStr != "" && tempFStr.startsWith(" ") == false){
            tempFBA = tempFStr.toLocal8Bit();
            tempCharPtr = tempFBA.data();
            strcat(friendAddStr, tempCharPtr);
            myStrLen = strlen(friendAddStr);

            if (tempFStr.contains(QChar('@')) == true){
                if (tempFStr.contains(QChar('.')) == true){
                    if (isFriendListEmpty() == false){
#ifdef macosx
                    #ifdef freeVersion
                        friendList = fopen("vTar Lite.app/Contents/Resources/friendlist.vtar", "a");
                    #else
                        friendList = fopen("vTar.app/Contents/Resources/friendlist.vtar", "a");
                    #endif
#elif defined ubuntu
                    #ifdef freeVersion
                        friendList = fopen("/usr/share/vTar Lite/Data/friendlist.vtar", "a");
                    #else
                        friendList = fopen("/usr/share/vTar/Data/friendlist.vtar", "a");
                    #endif
#else
                        friendList = fopen("friendlist.vtar", "a");
#endif
                    } else {
#ifdef macosx
                    #ifdef freeVersion
                        friendList = fopen("vTar Lite.app/Contents/Resources/friendlist.vtar", "w");
                    #else
                        friendList = fopen("vTar.app/Contents/Resources/friendlist.vtar", "w");
                    #endif
#elif defined ubuntu
                    #ifdef freeVersion
                        friendList = fopen("/usr/share/vTar Lite/Data/friendlist.vtar", "w");
                    #else
                        friendList = fopen("/usr/share/vTar/Data/friendlist.vtar", "w");
                    #endif
#else
                        friendList = fopen("friendlist.vtar", "w");
#endif
                    }

                    fwrite(friendAddStr, myStrLen, 1, friendList);

                    fclose(friendList);

                    if (isListGroups() == false){
                        updateFriendList();
                    }

                    shrFriendName->clear();
                    shrFriendEmail->clear();

                    shareStack->setCurrentIndex(1);
                } else {
                    QMessageBox::information(0, "Error", "Please enter a valid E-Mail Address");
                }
            } else {
                QMessageBox::information(0, "Error", "Please enter a valid E-Mail Address");
            }
        } else {
            QMessageBox::information(0, "Error", "Please enter Friend's E-Mail");
        }
    } else {
        QMessageBox::information(0, "Error", "Please enter Friend's Name");
    }
}

/****************************************************************************************\
* Sharing Friend Edit Functions															 *
\****************************************************************************************/
/***************************************************************\
* Name: void shrFriendEditPage()        						*
* Parameters: N/A												*
* Description: This function is called when the user pressed    *
* edit friend button from the friends menu. It will update the  *
* list with the latest list of friends, clear the edit boxes    *
* and select the first friend on the list. Then it makes the    *
* edit page visible.                                            *
\***************************************************************/
void sharewindow::shrFriendEditPage(){
    updateFriendList();
    if (isListGroups() == true){
        updateGroupList();
    }
    shrFrEditNameBox->clear();
    shrFrEditEmailBox->clear();
    shrFriendToEdit(shrFrEditList->currentText());
    shareStack->setCurrentIndex(3);
}

/***************************************************************\
* Name: void shrFriendToEdit(QString)        					*
* Parameters: QString thisFriend - name of friend to edit		*
* Description: When a new friend is picked to edit from the     *
* drop down menu, this function will place their Name and       *
* E-Mail into the edit boxes.                                   *
\***************************************************************/
void sharewindow::shrFriendToEdit(QString thisFriend){
    QString thisFriendsEmail = getEmailFor(thisFriend);
    shrFrEditNameBox->setText(thisFriend);
    shrFrEditEmailBox->setText(thisFriendsEmail);

}

/***************************************************************\
* Name: void shrSaveEditedFriend()      						*
* Parameters: N/A												*
* Description: This function will take the edited friend        *
* information from the text boxes and write the edited info in  *
* the friends file, on the same line that the friend existed on.*
* It will then open the groups file and search for any instances*
* of that friend, and edit the name.                            *
\***************************************************************/
void sharewindow::shrSaveEditedFriend(){
    if (isFriendListEmpty() == false){
        FILE* friendList;
        char* pch;
        char thisLine[1000];
        int thisLineNum = 0;
        int totalLines = 0;

        fstream sFriendList, tempFriendList;
        size_t friendLen;
        char tempFriendArray[1000];
        char editedFriendString[1000];

        char originalName[1000];
        char editedName[1000];
        char editedEmail[1000];

        //get name and email and convert to char*
        QString qOriginalName = shrFrEditList->currentText();
        QString qEditedName = shrFrEditNameBox->text();
        QString qEditedEmail = shrFrEditEmailBox->text();
        qOriginalName.remove(QChar('\n'));
        qEditedName.remove(QChar('\n'));
        qEditedEmail.remove(QChar('\n'));
        QByteArray originalNameBA = qOriginalName.toLocal8Bit();
        QByteArray editedNameBA = qEditedName.toLocal8Bit();
        QByteArray editedEmailBA = qEditedEmail.toLocal8Bit();
        char* tmpOriginalName = originalNameBA.data();
        char* tmpEditedName = editedNameBA.data();
        char* tmpEditedEmail = editedEmailBA.data();
        strcpy(originalName, tmpOriginalName);
        strcpy(editedName, tmpEditedName);
        strcpy(editedEmail, tmpEditedEmail);

        strcpy(editedFriendString, editedName);
        strcat(editedFriendString, ",");
        strcat(editedFriendString, editedEmail);

        //find which line matches
#ifdef macosx
    #ifdef freeVersion
        friendList = fopen("vTar Lite.app/Contents/Resources/friendlist.vtar", "r");
    #else
        friendList = fopen("vTar.app/Contents/Resources/friendlist.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        friendList = fopen("/usr/share/vTar Lite/Data/friendlist.vtar", "r");
    #else
        friendList = fopen("/usr/share/vTar/Data/friendlist.vtar", "r");
    #endif
#else
        friendList = fopen("friendlist.vtar", "r");
#endif

        while(!feof(friendList)){
            fgets(thisLine, sizeof(thisLine), friendList);
            totalLines++;
            pch = strtok(thisLine, ",");
            if (strcmp(pch, originalName) == 0){
                thisLineNum = totalLines;
            }
        }
        fclose(friendList);

        //copy line by line into temp file until you get the line to edit, then write in the new line
#ifdef macosx
    #ifdef freeVersion
            sFriendList.open("vTar Lite.app/Contents/Resources/friendlist.vtar", fstream::in);
            tempFriendList.open("vTar Lite.app/Contents/Resources/tempfriends.vtar", fstream::out);
    #else
            sFriendList.open("vTar.app/Contents/Resources/friendlist.vtar", fstream::in);
            tempFriendList.open("vTar.app/Contents/Resources/tempfriends.vtar", fstream::out);
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            sFriendList.open("/usr/share/vTar Lite/Data/friendlist.vtar", fstream::in);
            tempFriendList.open("/usr/share/vTar Lite/Data/tempfriends.vtar", fstream::out);
    #else
            sFriendList.open("/usr/share/vTar/Data/friendlist.vtar", fstream::in);
            tempFriendList.open("/usr/share/vTar/Data/tempfriends.vtar", fstream::out);
    #endif
#else
        sFriendList.open("friendlist.vtar", fstream::in);
        tempFriendList.open("tempfriends.vtar", fstream::out);
#endif

        for (int lnCnt = 1; lnCnt <= totalLines; lnCnt++){
            if (lnCnt != thisLineNum){
                sFriendList.getline(tempFriendArray, 1000);
                friendLen = strlen(tempFriendArray);
                tempFriendList.write(tempFriendArray, friendLen);
                if (lnCnt != totalLines){
                    tempFriendList.put('\n');
                }
            } else if (lnCnt == thisLineNum){
                sFriendList.getline(tempFriendArray, 1000);
                friendLen = strlen(editedFriendString);
                tempFriendList.write(editedFriendString, friendLen);
                if (lnCnt != totalLines){
                    tempFriendList.put('\n');
                }
            }
        }

        sFriendList.close();
        tempFriendList.close();

        //remove old friendlist and rename temp friend list
#ifdef macosx
    #ifdef freeVersion
            remove("vTar Lite.app/Contents/Resources/friendlist.vtar");
            rename("vTar Lite.app/Contents/Resources/tempfriends.vtar", "vTar Lite.app/Contents/Resources/friendlist.vtar");
    #else
            remove("vTar.app/Contents/Resources/friendlist.vtar");
            rename("vTar.app/Contents/Resources/tempfriends.vtar", "vTar.app/Contents/Resources/friendlist.vtar");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            remove("/usr/share/vTar Lite/Data/friendlist.vtar");
            rename("/usr/share/vTar Lite/Data/tempfriends.vtar", "/usr/share/vTar Lite/Data/friendlist.vtar");
    #else
            remove("/usr/share/vTar/Data/friendlist.vtar");
            rename("/usr/share/vTar/Data/tempfriends.vtar", "/usr/share/vTar/Data/friendlist.vtar");
    #endif
#else
        remove("friendlist.vtar");
        rename("tempfriends.vtar", "friendlist.vtar");
#endif

        if (isGroupListEmpty() == false){
            editFriendInGroups(qOriginalName, qEditedName);
        }

        //update the friend list
        updateFriendList();
        shrFrEditList->setCurrentIndex(thisLineNum - 1);
        if (isListGroups() == true){
            updateGroupList();
        }
    }
}

/***************************************************************\
* Name: void shrDeleteFriend()         							*
* Parameters: N/A												*
* Description: Similar to edit friend, but instead of replacing *
* the line, it will search the friendslist for the friend you   *
* wish to delete and then just remove the line.                 *
\***************************************************************/
void sharewindow::shrDeleteFriend(){
    if (isFriendListEmpty() == false){
        FILE* friendList;
        char* pch;
        char thisLine[1000];
        int thisLineNum = 0;
        int totalLines = 0;

        fstream sFriendList, tempFriendList;
        size_t friendLen;
        char tempFriendArray[1000];

        char originalName[1000];

        //get name and email and convert to char*
        QString qOriginalName = shrFrEditList->currentText();
        qOriginalName.remove(QChar('\n'));
        QByteArray originalNameBA = qOriginalName.toLocal8Bit();
        char* tmpOriginalName = originalNameBA.data();
        strcpy(originalName, tmpOriginalName);



        //find which line matches
#ifdef macosx
    #ifdef freeVersion
        friendList = fopen("vTar Lite.app/Contents/Resources/friendlist.vtar", "r");
    #else
        friendList = fopen("vTar.app/Contents/Resources/friendlist.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        friendList = fopen("/usr/share/vTar Lite/Data/friendlist.vtar", "r");
    #else
        friendList = fopen("/usr/share/vTar/Data/friendlist.vtar", "r");
    #endif
#else
        friendList = fopen("friendlist.vtar", "r");
#endif

        while(!feof(friendList)){
            fgets(thisLine, sizeof(thisLine), friendList);
            totalLines++;
            pch = strtok(thisLine, ",");
            if (strcmp(pch, originalName) == 0){
                thisLineNum = totalLines;
            }
        }
        fclose(friendList);

        //copy line by line into temp file until you get the line to edit, then write in the new line
#ifdef macosx
    #ifdef freeVersion
            sFriendList.open("vTar Lite.app/Contents/Resources/friendlist.vtar", fstream::in);
            tempFriendList.open("vTar Lite.app/Contents/Resources/tempfriends.vtar", fstream::out);
    #else
            sFriendList.open("vTar.app/Contents/Resources/friendlist.vtar", fstream::in);
            tempFriendList.open("vTar.app/Contents/Resources/tempfriends.vtar", fstream::out);
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            sFriendList.open("/usr/share/vTar Lite/Data/friendlist.vtar", fstream::in);
            tempFriendList.open("/usr/share/vTar Lite/Data/tempfriends.vtar", fstream::out);
    #else
            sFriendList.open("/usr/share/vTar/Data/friendlist.vtar", fstream::in);
            tempFriendList.open("/usr/share/vTar/Data/tempfriends.vtar", fstream::out);
    #endif
#else
        sFriendList.open("friendlist.vtar", fstream::in);
        tempFriendList.open("tempfriends.vtar", fstream::out);
#endif

        for (int lnCnt = 1; lnCnt <= totalLines; lnCnt++){
            if (thisLineNum != totalLines){
                if (lnCnt != thisLineNum){
                    sFriendList.getline(tempFriendArray, 1000);
                    friendLen = strlen(tempFriendArray);
                    tempFriendList.write(tempFriendArray, friendLen);
                    if (lnCnt != totalLines){
                        tempFriendList.put('\n');
                    }
                } else if (lnCnt == thisLineNum){
                    sFriendList.getline(tempFriendArray, 1000);
                }
            } else {
                if (lnCnt != thisLineNum){
                    sFriendList.getline(tempFriendArray, 1000);
                    friendLen = strlen(tempFriendArray);
                    tempFriendList.write(tempFriendArray, friendLen);
                    if (lnCnt != (totalLines - 1)){
                        tempFriendList.put('\n');
                    }
                } else if (lnCnt == thisLineNum){
                    sFriendList.getline(tempFriendArray, 1000);
                }
            }
        }

        sFriendList.close();
        tempFriendList.close();

        //remove old friendlist and rename temp friend list
#ifdef macosx
    #ifdef freeVersion
            remove("vTar Lite.app/Contents/Resources/friendlist.vtar");
            rename("vTar Lite.app/Contents/Resources/tempfriends.vtar", "vTar Lite.app/Contents/Resources/friendlist.vtar");
    #else
            remove("vTar.app/Contents/Resources/friendlist.vtar");
            rename("vTar.app/Contents/Resources/tempfriends.vtar", "vTar.app/Contents/Resources/friendlist.vtar");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            remove("/usr/share/vTar Lite/Data/friendlist.vtar");
            rename("/usr/share/vTar Lite/Data/tempfriends.vtar", "/usr/share/vTar Lite/Data/friendlist.vtar");
    #else
            remove("/usr/share/vTar/Data/friendlist.vtar");
            rename("/usr/share/vTar/Data/tempfriends.vtar", "/usr/share/vTar/Data/friendlist.vtar");
    #endif
#else
        remove("friendlist.vtar");
        rename("tempfriends.vtar", "friendlist.vtar");
#endif

        if (isGroupListEmpty() == false){
            deleteFriendFromGroups(qOriginalName);
        }

        //update the friend list
        updateFriendList();
        if (thisLineNum != totalLines){
            shrFrEditList->setCurrentIndex(thisLineNum - 1);
            shrFriendToEdit(shrFrEditList->currentText());
        } else if (totalLines == 1){
            shrFrEditList->setCurrentIndex(0);
            shrFrEditNameBox->clear();
            shrFrEditEmailBox->clear();
        } else if (thisLineNum == totalLines) {
            shrFrEditList->setCurrentIndex(thisLineNum - 2);
            shrFriendToEdit(shrFrEditList->currentText());
        }
        if (isListGroups() == true){
            updateGroupList();
        }
    }
}
