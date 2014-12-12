#include "StdAfx.h"
#include "sharewindow.h"
#include "virtual.h"
#include "conversion.h"
#include "mainwindowimpl.h"
#include <fstream>


Virtual *shrGroupVir;

/***************************************************************\
* Name: bool isGroupEmpty() 									*
* Parameters: N/A												*
* Description: This function will open the groups file and check*
* to see if there are any groups created. If there are no groups*
* this function will return TRUE. If there are groups this      *
* function will return FALSE.                                   *
\***************************************************************/
bool sharewindow::isGroupListEmpty(){
    FILE* groupFile;
    long fileSize;

#ifdef macosx
    #ifdef freeVersion
        groupFile = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "rb");
    #else
        groupFile = fopen("vTar.app/Contents/Resources/groups.vtar", "rb");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        groupFile = fopen("/usr/share/vTar Lite/Data/groups.vtar", "rb");
    #else
        groupFile = fopen("/usr/share/vTar/Data/groups.vtar", "rb");
    #endif
#else
    groupFile = fopen("groups.vtar", "rb");
#endif

    fseek(groupFile, 0, SEEK_END);
    fileSize = ftell(groupFile);
    rewind(groupFile);
    fclose(groupFile);

    if (fileSize == 0){
        return true;
    } else if (fileSize != 0){
        return false;
    }
}

/****************************************************************************************\
* Sharing Group Functions															 *
\****************************************************************************************/
/***************************************************************\
* Name: void shrCreateGroupPage()           					*
* Parameters: N/A												*
* Description: This function is called when the user presses    *
* create group from the friend menu page. It will change the    *
* page to the create group gui.                                 *
\***************************************************************/
void sharewindow::shrCreateGroupPage(){
    updateFriendList();
    curGrpList->clear();
    shareStack->setCurrentIndex(4);
}

/***************************************************************\
* Name: void shrAddFriendToGroup()           					*
* Parameters: N/A												*
* Description: This function is called when the user selects a  *
* friend to add to the new group. It takes the item from the    *
* friends list and adds it to the group list.                   *
\***************************************************************/
void sharewindow::shrAddFriendToGroup(){
    QListWidgetItem *myItem = shrGrpFriendList->takeItem(shrGrpFriendList->currentRow());
    curGrpList->addItem(myItem);
}

/***************************************************************\
* Name: void shrRemoveFriendFromGroup()             			*
* Parameters: N/A												*
* Description: This function is called when the user selects a  *
* friend to remove from the group to create. It takes the item  *
* from the group list and re-adds it to the friend list.        *
\***************************************************************/
void sharewindow::shrRemoveFriendFromGroup(){
    QListWidgetItem *myItem = curGrpList->takeItem(curGrpList->currentRow());
    shrGrpFriendList->addItem(myItem);
}

/***************************************************************\
* Name: void shrCreateGroup()                 					*
* Parameters: N/A												*
* Description: This function is called when the user presses    *
* the create button on the group page. It checks if the group is*
* named and there is at least 1 friend added. It will then      *
* write the group into the groups file on a new line.           *
\***************************************************************/
void sharewindow::shrCreateGroup(){
    QString myGrpName = shrGrpNameEdit->text();
    if (curGrpList->count() != 0){
        if (myGrpName != "" && myGrpName.startsWith(" ") == false){
            FILE* groupFile;
            QString currentGrpItem;
            QByteArray tempGrpItemBA;
            char * tempGrpItem;
            char grpItem[1000];

            QByteArray tempGrpBA = myGrpName.toLocal8Bit();
            char * tempGrpName = tempGrpBA.data();
            char grpName[1000];
            strcpy(grpName, tempGrpName);
            strcat(grpName, ",");

            if (isGroupListEmpty() == true){
#ifdef macosx
            #ifdef freeVersion
                groupFile = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "w");
            #else
                groupFile = fopen("vTar.app/Contents/Resources/groups.vtar", "w");
            #endif
#elif defined ubuntu
            #ifdef freeVersion
                groupFile = fopen("/usr/share/vTar Lite/Data/groups.vtar", "w");
            #else
                groupFile = fopen("/usr/share/vTar/Data/groups.vtar", "w");
            #endif
#else
                groupFile = fopen("groups.vtar", "w");
#endif
            } else {
#ifdef macosx
            #ifdef freeVersion
                groupFile = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "a");
            #else
                groupFile = fopen("vTar.app/Contents/Resources/groups.vtar", "a");
            #endif
#elif defined ubuntu
            #ifdef freeVersion
                groupFile = fopen("/usr/share/vTar Lite/Data/groups.vtar", "a");
            #else
                groupFile = fopen("/usr/share/vTar/Data/groups.vtar", "a");
            #endif
#else
                groupFile = fopen("groups.vtar", "a");
#endif
                fwrite("\n", 1, 1, groupFile);
            }

            fwrite(grpName, strlen(grpName), 1, groupFile);

            for (int grpCount = 0; grpCount < curGrpList->count(); grpCount++){
                currentGrpItem = curGrpList->item(grpCount)->text();
                tempGrpItemBA = currentGrpItem.toLocal8Bit();
                tempGrpItem = tempGrpItemBA.data();
                strcpy(grpItem, tempGrpItem);
                if ((grpCount + 1) != curGrpList->count()){
                    strcat(grpItem, ",");
                }
                fwrite(grpItem, strlen(grpItem), 1, groupFile);
            }

            fclose(groupFile);

            if (isListGroups() == true){
                updateGroupList();
            }

            shrGrpNameEdit->clear();
            shareStack->setCurrentIndex(1);
        } else if (myGrpName == ""){
            QMessageBox::information(0, "Error", "Please enter a group name.");
        } else if (myGrpName.contains(" ") == true){
            QMessageBox::information(0, "Error", "Group names must not begin with a space.");
        } else {
            QMessageBox::information(0, "Error", "Please enter a valid group name.");
        }
    } else {
        QMessageBox::information(0, "Error", "Please add at least 1 friend to the group.");
    }
}

/***************************************************************\
* Name: void shrUpdateGroupList()               				*
* Parameters: N/A												*
* Description:  												*
\***************************************************************/
void sharewindow::updateGroupList(){
    FILE* groupList;
    char thisLine[1000];
    char* pch;
    QString groupName;

    shrGroupVir = getVirtualPointer();

    shrFriendList->clear();
//    shrGroupVir->virShareBox->clear();
    shrGroupList->clear();

    if (isGroupListEmpty() == false){
#ifdef macosx
    #ifdef freeVersion
            groupList = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "r");
    #else
            groupList = fopen("vTar.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
        groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
        groupList = fopen("groups.vtar", "r");
#endif
        while(!feof(groupList)){
            fgets(thisLine, sizeof(thisLine), groupList);
            pch = strtok(thisLine, ",");
            groupName = pch;
//            shrGroupVir->virShareBox->addItem(groupName);
            shrFriendList->addItem(groupName);
            shrGroupList->addItem(groupName);
            groupName.clear();
        }
        fclose(groupList);
    }
}

/***************************************************************\
* Name: int getGroupLength()                 					*
* Parameters: N/A												*
* Description:  												*
\***************************************************************/
int sharewindow::getGroupLength(){
    if (isGroupListEmpty() == false){
        FILE* groupList;
        char* pch;
        char thisLine[1000];
        int lineCount = 0;
        int tokenCount = 0;

        int currentGroup = shrFriendList->currentIndex();

#ifdef macosx
    #ifdef freeVersion
        groupList = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "r");
    #else
        groupList = fopen("vTar.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
        groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
        groupList = fopen("groups.vtar", "r");
#endif
        while(!feof(groupList)){
            fgets(thisLine, sizeof(thisLine), groupList);
            if (lineCount == currentGroup){
                pch = strtok(thisLine, ","); //this is the group name
                while (pch != NULL){
                    pch = strtok(NULL, ",");
                    tokenCount++;
                }
                break;
            }
            lineCount++;
        }
        fclose(groupList);

        // -1 to account for group name
        return (tokenCount - 1);
    } else {
        return 0;
    }
}

/***************************************************************\
* Name: QString getGroupNameAt(int)           					*
* Parameters: int grpNameIndex - index of group         		*
* Description:  												*
\***************************************************************/
QString sharewindow::getGroupNameAt(int grpNameIndex){
    if (isGroupListEmpty() == false){
        FILE* groupList;
        char* pch;
        char thisLine[1000];
        int grpTokCount = 0;
        int lineCount = 0;
        QString friendName;

        int selectedGroup = shrFriendList->currentIndex();

#ifdef macosx
    #ifdef freeVersion
        groupList = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "r");
    #else
        groupList = fopen("vTar.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
        groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
        groupList = fopen("groups.vtar", "r");
#endif

        while(!feof(groupList)){
            fgets(thisLine, sizeof(thisLine), groupList);
            if (lineCount == selectedGroup){
                pch = strtok(thisLine, ",\n");
                while (pch != NULL){
                    pch = strtok(NULL, ",\n");
                    if (grpTokCount == grpNameIndex){
                        friendName = pch;
                        break;
                    }
                    grpTokCount++;
                }
                break;
            }
            lineCount++;
        }
        fclose(groupList);

        return friendName;
    } else {
        return NULL;
    }
}

/***************************************************************\
* Name: QString getEmailFor(QString)          					*
* Parameters: QString thisFriendName - name to get email for	*
* Description:  												*
\***************************************************************/
QString sharewindow::getEmailFor(QString thisFriendName){
    if (isFriendListEmpty() == false){
        FILE* groupList;
        char* pch;
        char thisLine[1000];
        int nameCount = 0;
        QString friendEmail;

        QByteArray tempGrpName = thisFriendName.toLocal8Bit();
        char* tmpGrpName = tempGrpName.data();

#ifdef macosx
    #ifdef freeVersion
        groupList = fopen("vTar Lite.app/Contents/Resources/friendlist.vtar", "r");
    #else
        groupList = fopen("vTar.app/Contents/Resources/friendlist.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        groupList = fopen("/usr/share/vTar Lite/Data/friendlist.vtar", "r");
    #else
        groupList = fopen("/usr/share/vTar/Data/friendlist.vtar", "r");
    #endif
#else
        groupList = fopen("friendlist.vtar", "r");
#endif

        while(!feof(groupList)){
            fgets(thisLine, sizeof(thisLine), groupList);
            pch = strtok(thisLine, ",");
            if (strcmp(pch, tmpGrpName) == 0){
                nameCount++;
                while (pch != NULL){
                    pch = strtok(NULL, ",");
                    if (pch == NULL){
                        cout << "pch is null at namecount == " << nameCount << "\n";
                    } else {
                        nameCount++;
                    }

                    if (nameCount == 2){
                        nameCount = 0;
                        friendEmail = pch;
                        break;
                    }
                }
                break;
            }
        }
        fclose(groupList);

        return friendEmail;
    } else {
        return NULL;
    }
}

/****************************************************************************************\
* Sharing Group Edit Functions															 *
\****************************************************************************************/
/***************************************************************\
* Name: void shrEditGroupPage()                    				*
* Parameters: N/A												*
* Description:  												*
\***************************************************************/
void sharewindow::shrEditGroupPage(){
    updateGroupList();
    if (isListGroups() == false){
        updateFriendList();
    }
    shrEditGroupSelected(shrGroupList->currentText());
    shareStack->setCurrentIndex(5);
}

/***************************************************************\
* Name: void shrAddFriendToEditGrp()             				*
* Parameters: N/A												*
* Description:  												*
\***************************************************************/
void sharewindow::shrAddFriendToEditGrp(){
    QListWidgetItem *myItem = shrGrpEditFrList->takeItem(shrGrpEditFrList->currentRow());
    shrGrpEditCurList->addItem(myItem);
}

/***************************************************************\
* Name: void shrRmvFriendFromEditGrp()             				*
* Parameters: N/A												*
* Description:  												*
\***************************************************************/
void sharewindow::shrRmvFriendFromEditGrp(){
    QListWidgetItem *myItem = shrGrpEditCurList->takeItem(shrGrpEditCurList->currentRow());
    shrGrpEditFrList->addItem(myItem);
}

/***************************************************************\
* Name: void shrEditGroupSelected(QString)         				*
* Parameters: QString thisGroup - name of group to edit			*
* Description:  												*
\***************************************************************/
void sharewindow::shrEditGroupSelected(QString thisGroup){
    FILE *groupList, *friendList;
    char* pch;
    char thisLine[1000];
    int totalLines = 0;

    char editGroup[1000];

    QString groupFriendName;
    QString thisFriendName;
    QString nameFromList;
    bool isPartOfGroup = false;

    QByteArray tempEditGrpBA = thisGroup.toLocal8Bit();
    char* tempEditGroup = tempEditGrpBA.data();
    strcpy(editGroup, tempEditGroup);

    shrGrpEditCurList->clear();
    shrGrpEditFrList->clear();

    if (isGroupListEmpty() == false){
        //find which line matches
#ifdef macosx
    #ifdef freeVersion
        groupList = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "r");
    #else
        groupList = fopen("vTar.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
        groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
        groupList = fopen("groups.vtar", "r");
#endif

        while(!feof(groupList)){
            fgets(thisLine, sizeof(thisLine), groupList);
            totalLines++;
            pch = strtok(thisLine, ",");
            if (strcmp(pch, editGroup) == 0){
                pch = strtok(NULL, ",");
                while (pch != NULL){
                    groupFriendName = pch;
                    groupFriendName.remove('\n');
                    shrGrpEditCurList->addItem(groupFriendName);
                    pch = strtok(NULL, ",");
                }
                break;
            }
        }
        fclose(groupList);

        if (isFriendListEmpty() == false){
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
                pch = strtok(thisLine, ",");
                thisFriendName = pch;
                for (int gCnt = 0; gCnt < shrGrpEditCurList->count(); gCnt++){
                    nameFromList = shrGrpEditCurList->item(gCnt)->text();
                    nameFromList.remove(QChar('\n'));
                    if (thisFriendName.compare(nameFromList) == 0){
                        isPartOfGroup = true;
                    }
                }

                if (isPartOfGroup != true){
                    shrGrpEditFrList->addItem(thisFriendName);
                } else {
                    isPartOfGroup = false;
                }
            }
            fclose(friendList);
        }
    }
}

/***************************************************************\
* Name: void shrGroupEditSave()                   				*
* Parameters: N/A												*
* Description:  												*
\***************************************************************/
void sharewindow::shrGrpEditSave(){
    if (isGroupListEmpty() == false){
        FILE *groupList;
        char* pch;
        char thisLine[1000];
        int totalLines = 0;
        int groupLine = 0;

        fstream sGrpList, tempGrpList;
        size_t grpLen;
        char tempGroupArray[1000];
        QString currentGrpItem;
        QByteArray tempGrpItemBA;
        char * tempGrpItem;
        char grpItem[1000];

        //get group name and convert to char array
        char thisGroupName[1000];
        QString currentGroupName = shrGroupList->currentText();
        QByteArray grpNameBA = currentGroupName.toLocal8Bit();
        char* tmpGrpName = grpNameBA.data();
        strcpy(thisGroupName, tmpGrpName);

        //compose new string for edited group
        strcpy(grpItem, thisGroupName);
        strcat(grpItem, ",");

        for (int grpCount = 0; grpCount < shrGrpEditCurList->count(); grpCount++){
            currentGrpItem = shrGrpEditCurList->item(grpCount)->text();
            tempGrpItemBA = currentGrpItem.toLocal8Bit();
            tempGrpItem = tempGrpItemBA.data();
            strcat(grpItem, tempGrpItem);
            if ((grpCount + 1) != shrGrpEditCurList->count()){
                strcat(grpItem, ",");
            }
        }

        //find which line matches
#ifdef macosx
    #ifdef freeVersion
        groupList = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "r");
    #else
        groupList = fopen("vTar.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
            groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
        groupList = fopen("groups.vtar", "r");
#endif

        while(!feof(groupList)){
            fgets(thisLine, sizeof(thisLine), groupList);
            totalLines++;
            pch = strtok(thisLine, ",");
            if (strcmp(pch, thisGroupName) == 0){
                groupLine = totalLines;
            }
        }
        fclose(groupList);

        //copy line by line into temp file until you get the line to edit, then write in the new line
#ifdef macosx
    #ifdef freeVersion
        sGrpList.open("vTar Lite.app/Contents/Resources/groups.vtar", fstream::in);
        tempGrpList.open("vTar Lite.app/Contents/Resources/tempgroups.vtar", fstream::out);
    #else
        sGrpList.open("vTar.app/Contents/Resources/groups.vtar", fstream::in);
        tempGrpList.open("vTar.app/Contents/Resources/tempgroups.vtar", fstream::out);
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            sGrpList.open("/usr/share/vTar Lite/Data/groups.vtar", fstream::in);
            tempGrpList.open("/usr/share/vTar Lite/Data/tempgroups.vtar", fstream::out);
    #else
            sGrpList.open("/usr/share/vTar/Data/groups.vtar", fstream::in);
            tempGrpList.open("/usr/share/vTar/Data/tempgroups.vtar", fstream::out);
    #endif
#else
        sGrpList.open("groups.vtar", fstream::in);
        tempGrpList.open("tempgroups.vtar", fstream::out);
#endif

        for (int lnCnt = 1; lnCnt <= totalLines; lnCnt++){
            if (lnCnt != groupLine){
                sGrpList.getline(tempGroupArray, 1000);
                grpLen = strlen(tempGroupArray);
                tempGrpList.write(tempGroupArray, grpLen);
                if (lnCnt != totalLines){
                    tempGrpList.put('\n');
                }
            } else if (lnCnt == groupLine){
                sGrpList.getline(tempGroupArray, 1000);
                grpLen = strlen(grpItem);
                tempGrpList.write(grpItem, grpLen);
                if (lnCnt != totalLines){
                    tempGrpList.put('\n');
                }
            }
        }

        sGrpList.close();
        tempGrpList.close();

        //remove old grouplist and rename temp friend list
#ifdef macosx
    #ifdef freeVersion
            remove("vTar Lite.app/Contents/Resources/groups.vtar");
            rename("vTar Lite.app/Contents/Resources/tempgroups.vtar", "vTar Lite.app/Contents/Resources/groups.vtar");
    #else
            remove("vTar.app/Contents/Resources/groups.vtar");
            rename("vTar.app/Contents/Resources/tempgroups.vtar", "vTar.app/Contents/Resources/groups.vtar");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            remove("/usr/share/vTar Lite/Data/groups.vtar");
            rename("/usr/share/vTar Lite/Data/tempgroups.vtar", "/usr/share/vTar Lite/Data/groups.vtar");
    #else
            remove("/usr/share/vTar/Data/groups.vtar");
            rename("/usr/share/vTar/Data/tempgroups.vtar", "/usr/share/vTar/Data/groups.vtar");
    #endif
#else
        remove("groups.vtar");
        rename("tempgroups.vtar", "groups.vtar");
#endif
    }
}

/***************************************************************\
* Name: void shrGrpEditDelete()                  				*
* Parameters: N/A												*
* Description:  												*
\***************************************************************/
void sharewindow::shrGrpEditDelete(){
    if (isGroupListEmpty() == false){
        FILE *groupList;
        char* pch;
        char thisLine[1000];
        int totalLines = 0;
        int groupLine = 0;

        fstream sGrpList, tempGrpList;
        size_t grpLen;
        char tempGroupArray[1000];

        //get group name and convert to char array
        char thisGroupName[1000];
        QString currentGroupName = shrGroupList->currentText();
        QByteArray grpNameBA = currentGroupName.toLocal8Bit();
        char* tmpGrpName = grpNameBA.data();
        strcpy(thisGroupName, tmpGrpName);

        //find which line matches
#ifdef macosx
    #ifdef freeVersion
        groupList = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "r");
    #else
        groupList = fopen("vTar.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
            groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
        groupList = fopen("groups.vtar", "r");
#endif

        while(!feof(groupList)){
            fgets(thisLine, sizeof(thisLine), groupList);
            totalLines++;
            pch = strtok(thisLine, ",");
            if (strcmp(pch, thisGroupName) == 0){
                groupLine = totalLines;
            }
        }
        fclose(groupList);

        //copy line by line into temp file until you get the line to edit, then write in the new line
#ifdef macosx
    #ifdef freeVersion
        sGrpList.open("vTar Lite.app/Contents/Resources/groups.vtar", fstream::in);
        tempGrpList.open("vTar Lite.app/Contents/Resources/tempgroups.vtar", fstream::out);
    #else
        sGrpList.open("vTar.app/Contents/Resources/groups.vtar", fstream::in);
        tempGrpList.open("vTar.app/Contents/Resources/tempgroups.vtar", fstream::out);
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            sGrpList.open("/usr/share/vTar Lite/Data/groups.vtar", fstream::in);
            tempGrpList.open("/usr/share/vTar Lite/Data/tempgroups.vtar", fstream::out);
    #else
            sGrpList.open("/usr/share/vTar/Data/groups.vtar", fstream::in);
            tempGrpList.open("/usr/share/vTar/Data/tempgroups.vtar", fstream::out);
    #endif
#else
        sGrpList.open("groups.vtar", fstream::in);
        tempGrpList.open("tempgroups.vtar", fstream::out);
#endif

        for (int lnCnt = 1; lnCnt <= totalLines; lnCnt++){
            if (groupLine != totalLines){
                if (lnCnt != groupLine){
                    sGrpList.getline(tempGroupArray, 1000);
                    grpLen = strlen(tempGroupArray);
                    tempGrpList.write(tempGroupArray, grpLen);
                    if (lnCnt != totalLines){
                        tempGrpList.put('\n');
                    }
                } else if (lnCnt == groupLine){
                    sGrpList.getline(tempGroupArray, 1000);
                }
            } else {
                if (lnCnt != groupLine){
                    sGrpList.getline(tempGroupArray, 1000);
                    grpLen = strlen(tempGroupArray);
                    tempGrpList.write(tempGroupArray, grpLen);
                    if (lnCnt != (totalLines - 1)){
                        tempGrpList.put('\n');
                    }
                } else if (lnCnt == groupLine){
                    sGrpList.getline(tempGroupArray, 1000);
                }
            }
        }

        sGrpList.close();
        tempGrpList.close();

        //remove old grouplist and rename temp friend list
#ifdef macosx
    #ifdef freeVersion
            remove("vTar Lite.app/Contents/Resources/groups.vtar");
            rename("vTar Lite.app/Contents/Resources/tempgroups.vtar", "vTar Lite.app/Contents/Resources/groups.vtar");
    #else
            remove("vTar.app/Contents/Resources/groups.vtar");
            rename("vTar.app/Contents/Resources/tempgroups.vtar", "vTar.app/Contents/Resources/groups.vtar");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            remove("/usr/share/vTar Lite/Data/groups.vtar");
            rename("/usr/share/vTar Lite/Data/tempgroups.vtar", "/usr/share/vTar Lite/Data/groups.vtar");
    #else
            remove("/usr/share/vTar/Data/groups.vtar");
            rename("/usr/share/vTar/Data/tempgroups.vtar", "/usr/share/vTar/Data/groups.vtar");
    #endif
#else
        remove("groups.vtar");
        rename("tempgroups.vtar", "groups.vtar");
#endif

        //update the friend list
        updateGroupList();
        if (groupLine != totalLines){
            shrGroupList->setCurrentIndex(groupLine - 1);
            shrEditGroupSelected(shrGroupList->currentText());
        } else if (totalLines == 1){
            shrGroupList->setCurrentIndex(0);
            shrGrpEditFrList->clear();
            shrGrpEditCurList->clear();
        } else if (groupLine == totalLines) {
            shrGroupList->setCurrentIndex(groupLine - 2);
            shrEditGroupSelected(shrGroupList->currentText());
        }
        if (isListGroups() == false){
            updateFriendList();
        }
    }
}

void sharewindow::deleteFriendFromGroups(QString friendToDel){
    FILE *groupList;
    char* pch;
    char thisLine[1000];
    char newGroupLine[1000];
    int totalLines = 0;
    bool isGroupName = false;

    fstream sGrpList, tempGrpList;
    size_t grpLineLen;

    char deleteFriend[1000];
    friendToDel.remove(QChar('\n'));
    friendToDel.remove(QChar('\0'));
    QByteArray delFriendBA = friendToDel.toLocal8Bit();
    char* tmpDelFriend = delFriendBA.data();
    strcpy(deleteFriend, tmpDelFriend);

    //find which line matches
#ifdef macosx
    #ifdef freeVersion
        groupList = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "r");
    #else
        groupList = fopen("vTar.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
            groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
    groupList = fopen("groups.vtar", "r");
#endif

    while(!feof(groupList)){
        fgets(thisLine, sizeof(thisLine), groupList);
        totalLines++;
    }
    fclose(groupList);

    //copy line by line into temp file until you get the line to edit, then write in the new line
#ifdef macosx
    #ifdef freeVersion
        sGrpList.open("vTar Lite.app/Contents/Resources/groups.vtar", fstream::in);
        tempGrpList.open("vTar Lite.app/Contents/Resources/tempgroups.vtar", fstream::out);
    #else
        sGrpList.open("vTar.app/Contents/Resources/groups.vtar", fstream::in);
        tempGrpList.open("vTar.app/Contents/Resources/tempgroups.vtar", fstream::out);
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            sGrpList.open("/usr/share/vTar Lite/Data/groups.vtar", fstream::in);
            tempGrpList.open("/usr/share/vTar Lite/Data/tempgroups.vtar", fstream::out);
    #else
            sGrpList.open("/usr/share/vTar/Data/groups.vtar", fstream::in);
            tempGrpList.open("/usr/share/vTar/Data/tempgroups.vtar", fstream::out);
    #endif
#else
    sGrpList.open("groups.vtar", fstream::in);
    tempGrpList.open("tempgroups.vtar", fstream::out);
#endif

    for (int grpLnCnt = 1; grpLnCnt <= totalLines; grpLnCnt++){
        sGrpList.getline(thisLine, 1000);
        pch = strtok(thisLine, ",");
        isGroupName = true;
        while (pch != NULL){
            if (strcmp(deleteFriend, pch) != 0){
                if (isGroupName == true){
                    strcpy(newGroupLine, pch);
                    isGroupName = false;
                } else {
                    strcat(newGroupLine, pch);
                }
                pch = strtok(NULL, ",");
                if (pch != NULL) {
                    strcat(newGroupLine, ",");
                }
            } else {
                pch = strtok(NULL, ",");
            }
        }
        grpLineLen = strlen(newGroupLine);
        tempGrpList.write(newGroupLine, grpLineLen);
        if (grpLnCnt != totalLines){
            tempGrpList.put('\n');
        }
    }

    sGrpList.close();
    tempGrpList.close();

    //remove old grouplist and rename temp friend list
#ifdef macosx
    #ifdef freeVersion
            remove("vTar Lite.app/Contents/Resources/groups.vtar");
            rename("vTar Lite.app/Contents/Resources/tempgroups.vtar", "vTar Lite.app/Contents/Resources/groups.vtar");
    #else
            remove("vTar.app/Contents/Resources/groups.vtar");
            rename("vTar.app/Contents/Resources/tempgroups.vtar", "vTar.app/Contents/Resources/groups.vtar");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            remove("/usr/share/vTar Lite/Data/groups.vtar");
            rename("/usr/share/vTar Lite/Data/tempgroups.vtar", "/usr/share/vTar Lite/Data/groups.vtar");
    #else
            remove("/usr/share/vTar/Data/groups.vtar");
            rename("/usr/share/vTar/Data/tempgroups.vtar", "/usr/share/vTar/Data/groups.vtar");
    #endif
#else
    remove("groups.vtar");
    rename("tempgroups.vtar", "groups.vtar");
#endif
}

void sharewindow::editFriendInGroups(QString friendToEdit, QString editedName){
    FILE *groupList;
    char* pch;
    char thisLine[1000];
    char newGroupLine[1000];
    int totalLines = 0;
    bool isGroupName = false;

    fstream sGrpList, tempGrpList;
    size_t grpLineLen;

    char editFriend[1000];
    friendToEdit.remove(QChar('\n'));
    friendToEdit.remove(QChar('\0'));
    QByteArray editFriendBA = friendToEdit.toLocal8Bit();
    char* tmpEditFriend = editFriendBA.data();
    strcpy(editFriend, tmpEditFriend);

    char editName[1000];
    editedName.remove(QChar('\n'));
    editedName.remove(QChar('\0'));
    QByteArray editNameBA = editedName.toLocal8Bit();
    char* tmpEditName = editNameBA.data();
    strcpy(editName, tmpEditName);

    //find which line matches
#ifdef macosx
    #ifdef freeVersion
        groupList = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "r");
    #else
        groupList = fopen("vTar.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
            groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
    groupList = fopen("groups.vtar", "r");
#endif

    while(!feof(groupList)){
        fgets(thisLine, sizeof(thisLine), groupList);
        totalLines++;
    }
    fclose(groupList);

    //copy line by line into temp file until you get the line to edit, then write in the new line
#ifdef macosx
    #ifdef freeVersion
        sGrpList.open("vTar Lite.app/Contents/Resources/groups.vtar", fstream::in);
        tempGrpList.open("vTar Lite.app/Contents/Resources/tempgroups.vtar", fstream::out);
    #else
        sGrpList.open("vTar.app/Contents/Resources/groups.vtar", fstream::in);
        tempGrpList.open("vTar.app/Contents/Resources/tempgroups.vtar", fstream::out);
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            sGrpList.open("/usr/share/vTar Lite/Data/groups.vtar", fstream::in);
            tempGrpList.open("/usr/share/vTar Lite/Data/tempgroups.vtar", fstream::out);
    #else
            sGrpList.open("/usr/share/vTar/Data/groups.vtar", fstream::in);
            tempGrpList.open("/usr/share/vTar/Data/tempgroups.vtar", fstream::out);
    #endif
#else
    sGrpList.open("groups.vtar", fstream::in);
    tempGrpList.open("tempgroups.vtar", fstream::out);
#endif

    for (int grpLnCnt = 1; grpLnCnt <= totalLines; grpLnCnt++){
        sGrpList.getline(thisLine, 1000);
        pch = strtok(thisLine, ",");
        isGroupName = true;
        while (pch != NULL){
            if (strcmp(editFriend, pch) != 0){
                if (isGroupName == true){
                    strcpy(newGroupLine, pch);
                    isGroupName = false;
                } else {
                    strcat(newGroupLine, pch);
                }
                pch = strtok(NULL, ",");
            } else {
                strcat(newGroupLine, editName);
                pch = strtok(NULL, ",");
            }

            if (pch != NULL) {
                strcat(newGroupLine, ",");
            }
        }
        grpLineLen = strlen(newGroupLine);
        tempGrpList.write(newGroupLine, grpLineLen);
        if (grpLnCnt != totalLines){
            tempGrpList.put('\n');
        }
    }

    sGrpList.close();
    tempGrpList.close();

    //remove old grouplist and rename temp friend list
#ifdef macosx
    #ifdef freeVersion
            remove("vTar Lite.app/Contents/Resources/groups.vtar");
            rename("vTar Lite.app/Contents/Resources/tempgroups.vtar", "vTar Lite.app/Contents/Resources/groups.vtar");
    #else
            remove("vTar.app/Contents/Resources/groups.vtar");
            rename("vTar.app/Contents/Resources/tempgroups.vtar", "vTar.app/Contents/Resources/groups.vtar");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            remove("/usr/share/vTar Lite/Data/groups.vtar");
            rename("/usr/share/vTar Lite/Data/tempgroups.vtar", "/usr/share/vTar Lite/Data/groups.vtar");
    #else
            remove("/usr/share/vTar/Data/groups.vtar");
            rename("/usr/share/vTar/Data/tempgroups.vtar", "/usr/share/vTar/Data/groups.vtar");
    #endif
#else
    remove("groups.vtar");
    rename("tempgroups.vtar", "groups.vtar");
#endif
}
