#include "StdAfx.h"
#include "conversion.h"
#include "mainwindowimpl.h"
#include <fstream>

#ifdef windows
    #include "sharewindow.h"
#endif

/***************************************************************\
* Name: bool isGroupEmpty() 									*
* Parameters: N/A												*
* Description: This function will open the groups file and check*
* to see if there are any groups created. If there are no groups*
* this function will return TRUE. If there are groups this      *
* function will return FALSE.                                   *
\***************************************************************/
bool MainWindowImpl::shaIsGroupListEmpty(){
    FILE* groupFile;
    long fileSize;

#ifdef macosx
    #ifdef freeVersion
        groupFile = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "rb");
    #else
        groupFile = fopen("eTarApp.app/Contents/Resources/groups.vtar", "rb");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        groupFile = fopen("/usr/share/vTar Lite/Data/groups.vtar", "rb");
    #else
        groupFile = fopen("/usr/share/vTar/Data/groups.vtar", "rb");
    #endif
#else
    groupFile = fopen("/home/balute/groups.vtar", "rb");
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
void MainWindowImpl::shaCreateGroupPage(){
    shaUpdateFriendList();
    currentGroupList->clear();
    shareStack->setCurrentIndex(4);
}

/***************************************************************\
* Name: void shrAddFriendToGroup()           					*
* Parameters: N/A												*
* Description: This function is called when the user selects a  *
* friend to add to the new group. It takes the item from the    *
* friends list and adds it to the group list.                   *
\***************************************************************/
void MainWindowImpl::shaAddFriendToGroup(){
    QListWidgetItem *myItem = groupFriendList->takeItem(groupFriendList->currentRow());
    currentGroupList->addItem(myItem);
}

/***************************************************************\
* Name: void shrRemoveFriendFromGroup()             			*
* Parameters: N/A												*
* Description: This function is called when the user selects a  *
* friend to remove from the group to create. It takes the item  *
* from the group list and re-adds it to the friend list.        *
\***************************************************************/
void MainWindowImpl::shaRemoveFriendFromGroup(){
    QListWidgetItem *myItem = currentGroupList->takeItem(currentGroupList->currentRow());
    groupFriendList->addItem(myItem);
}

/***************************************************************\
* Name: void shrCreateGroup()                 					*
* Parameters: N/A												*
* Description: This function is called when the user presses    *
* the create button on the group page. It checks if the group is*
* named and there is at least 1 friend added. It will then      *
* write the group into the groups file on a new line.           *
\***************************************************************/
void MainWindowImpl::shaCreateGroup(){
    QString myGrpName = groupName->text();
    if (currentGroupList->count() != 0){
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

            if (shaIsGroupListEmpty() == true){
#ifdef macosx
            #ifdef freeVersion
                groupFile = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "w");
            #else
                groupFile = fopen("eTarApp.app/Contents/Resources/groups.vtar", "w");
            #endif
#elif defined ubuntu
            #ifdef freeVersion
                groupFile = fopen("/usr/share/vTar Lite/Data/groups.vtar", "w");
            #else
                groupFile = fopen("/usr/share/vTar/Data/groups.vtar", "w");
            #endif
#else
                groupFile = fopen("/home/balute/groups.vtar", "w");
#endif
            } else {
#ifdef macosx
            #ifdef freeVersion
                groupFile = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "a");
            #else
                groupFile = fopen("eTarApp.app/Contents/Resources/groups.vtar", "a");
            #endif
#elif defined ubuntu
            #ifdef freeVersion
                groupFile = fopen("/usr/share/vTar Lite/Data/groups.vtar", "a");
            #else
                groupFile = fopen("/usr/share/vTar/Data/groups.vtar", "a");
            #endif
#else
                groupFile = fopen("/home/balute/groups.vtar", "a");
#endif
                fwrite("\n", 1, 1, groupFile);
            }

            fwrite(grpName, strlen(grpName), 1, groupFile);

            for (int grpCount = 0; grpCount < currentGroupList->count(); grpCount++){
                currentGrpItem = currentGroupList->item(grpCount)->text();
                tempGrpItemBA = currentGrpItem.toLocal8Bit();
                tempGrpItem = tempGrpItemBA.data();
                strcpy(grpItem, tempGrpItem);
                if ((grpCount + 1) != currentGroupList->count()){
                    strcat(grpItem, ",");
                }
                fwrite(grpItem, strlen(grpItem), 1, groupFile);
            }

            fclose(groupFile);

            if (shaIsListGroups() == true){
                shaUpdateGroupList();
            }

            groupName->clear();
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
void MainWindowImpl::shaUpdateGroupList(){
    FILE* groupList;
    char thisLine[1000];
    char* pch;
    QString groupName;

    shaFriendList->clear();
    groupEditList->clear();

    if (shaIsGroupListEmpty() == false){
#ifdef macosx
    #ifdef freeVersion
            groupList = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "r");
    #else
            groupList = fopen("eTarApp.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
        groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
        groupList = fopen("/home/balute/groups.vtar", "r");
#endif
        while(!feof(groupList)){
            fgets(thisLine, sizeof(thisLine), groupList);
            pch = strtok(thisLine, ",");
            groupName = pch;
            shaFriendList->addItem(groupName);
            groupEditList->addItem(groupName);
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
int MainWindowImpl::shaGetGroupLength(){
    if (shaIsGroupListEmpty() == false){
        FILE* groupList;
        char* pch;
        char thisLine[1000];
        int lineCount = 0;
        int tokenCount = 0;

        int currentGroup = shaFriendList->currentIndex();

#ifdef macosx
    #ifdef freeVersion
        groupList = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "r");
    #else
        groupList = fopen("eTarApp.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
        groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
        groupList = fopen("/home/balute/groups.vtar", "r");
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
QString MainWindowImpl::shaGetGroupNameAt(int grpNameIndex){
    if (shaIsGroupListEmpty() == false){
        FILE* groupList;
        char* pch;
        char thisLine[1000];
        int grpTokCount = 0;
        int lineCount = 0;
        QString friendName;

        int selectedGroup = shaFriendList->currentIndex();

#ifdef macosx
    #ifdef freeVersion
        groupList = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "r");
    #else
        groupList = fopen("eTarApp.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
        groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
        groupList = fopen("/home/balute/groups.vtar", "r");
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
QString MainWindowImpl::shaGetEmailFor(QString thisFriendName){
    if (shaIsFriendListEmpty() == false){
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
        groupList = fopen("eTarApp.app/Contents/Resources/friendlist.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        groupList = fopen("/usr/share/vTar Lite/Data/friendlist.vtar", "r");
    #else
        groupList = fopen("/usr/share/vTar/Data/friendlist.vtar", "r");
    #endif
#else
        groupList = fopen("/home/balute/friendlist.vtar", "r");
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
void MainWindowImpl::shaEditGroupPage(){
    shaUpdateGroupList();
    if (shaIsListGroups() == false){
        shaUpdateFriendList();
    }
    shaEditGroupSelected(groupEditList->currentText());
    shareStack->setCurrentIndex(5);
}

/***************************************************************\
* Name: void shrAddFriendToEditGrp()             				*
* Parameters: N/A												*
* Description:  												*
\***************************************************************/
void MainWindowImpl::shaAddFriendToEditGrp(){
    QListWidgetItem *myItem = friendsToAdd->takeItem(friendsToAdd->currentRow());
    curFriendsInGroup->addItem(myItem);
}

/***************************************************************\
* Name: void shrRmvFriendFromEditGrp()             				*
* Parameters: N/A												*
* Description:  												*
\***************************************************************/
void MainWindowImpl::shaRmvFriendFromEditGrp(){
    QListWidgetItem *myItem = curFriendsInGroup->takeItem(curFriendsInGroup->currentRow());
    friendsToAdd->addItem(myItem);
}

/***************************************************************\
* Name: void shrEditGroupSelected(QString)         				*
* Parameters: QString thisGroup - name of group to edit			*
* Description:  												*
\***************************************************************/
void MainWindowImpl::shaEditGroupSelected(QString thisGroup){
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

    curFriendsInGroup->clear();
    friendsToAdd->clear();

    if (shaIsGroupListEmpty() == false){
        //find which line matches
#ifdef macosx
    #ifdef freeVersion
        groupList = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "r");
    #else
        groupList = fopen("eTarApp.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
        groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
        groupList = fopen("/home/balute/groups.vtar", "r");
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
                    curFriendsInGroup->addItem(groupFriendName);
                    pch = strtok(NULL, ",");
                }
                break;
            }
        }
        fclose(groupList);

        if (shaIsFriendListEmpty() == false){
            //find which line matches
#ifdef macosx
    #ifdef freeVersion
        friendList = fopen("vTar Lite.app/Contents/Resources/friendlist.vtar", "r");
    #else
        friendList = fopen("eTarApp.app/Contents/Resources/friendlist.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        friendList = fopen("/usr/share/vTar Lite/Data/friendlist.vtar", "r");
    #else
        friendList = fopen("/usr/share/vTar/Data/friendlist.vtar", "r");
    #endif
#else
            friendList = fopen("/home/balute/friendlist.vtar", "r");
#endif

            while(!feof(friendList)){
                fgets(thisLine, sizeof(thisLine), friendList);
                pch = strtok(thisLine, ",");
                thisFriendName = pch;
                for (int gCnt = 0; gCnt < curFriendsInGroup->count(); gCnt++){
                    nameFromList = curFriendsInGroup->item(gCnt)->text();
                    nameFromList.remove(QChar('\n'));
                    if (thisFriendName.compare(nameFromList) == 0){
                        isPartOfGroup = true;
                    }
                }

                if (isPartOfGroup != true){
                    friendsToAdd->addItem(thisFriendName);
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
void MainWindowImpl::shaGrpEditSave(){
    if (shaIsGroupListEmpty() == false){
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
        QString currentGroupName = groupEditList->currentText();
        QByteArray grpNameBA = currentGroupName.toLocal8Bit();
        char* tmpGrpName = grpNameBA.data();
        strcpy(thisGroupName, tmpGrpName);

        //compose new string for edited group
        strcpy(grpItem, thisGroupName);
        strcat(grpItem, ",");

        for (int grpCount = 0; grpCount < curFriendsInGroup->count(); grpCount++){
            currentGrpItem = curFriendsInGroup->item(grpCount)->text();
            tempGrpItemBA = currentGrpItem.toLocal8Bit();
            tempGrpItem = tempGrpItemBA.data();
            strcat(grpItem, tempGrpItem);
            if ((grpCount + 1) != curFriendsInGroup->count()){
                strcat(grpItem, ",");
            }
        }

        //find which line matches
#ifdef macosx
    #ifdef freeVersion
        groupList = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "r");
    #else
        groupList = fopen("eTarApp.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
            groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
        groupList = fopen("/home/balute/groups.vtar", "r");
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
        sGrpList.open("eTarApp.app/Contents/Resources/groups.vtar", fstream::in);
        tempGrpList.open("eTarApp.app/Contents/Resources/tempgroups.vtar", fstream::out);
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
        sGrpList.open("/home/balute/groups.vtar", fstream::in);
        tempGrpList.open("/home/balute/tempgroups.vtar", fstream::out);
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
            remove("eTarApp.app/Contents/Resources/groups.vtar");
            rename("eTarApp.app/Contents/Resources/tempgroups.vtar", "eTarApp.app/Contents/Resources/groups.vtar");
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
        remove("/home/balute/groups.vtar");
        rename("/home/balute/tempgroups.vtar", "/home/balute/groups.vtar");
#endif
    }
}

/***************************************************************\
* Name: void shrGrpEditDelete()                  				*
* Parameters: N/A												*
* Description:  												*
\***************************************************************/
void MainWindowImpl::shaGrpEditDelete(){
    if (shaIsGroupListEmpty() == false){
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
        QString currentGroupName = groupEditList->currentText();
        QByteArray grpNameBA = currentGroupName.toLocal8Bit();
        char* tmpGrpName = grpNameBA.data();
        strcpy(thisGroupName, tmpGrpName);

        //find which line matches
#ifdef macosx
    #ifdef freeVersion
        groupList = fopen("vTar Lite.app/Contents/Resources/groups.vtar", "r");
    #else
        groupList = fopen("eTarApp.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
            groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
        groupList = fopen("/home/balute/groups.vtar", "r");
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
        sGrpList.open("eTarApp.app/Contents/Resources/groups.vtar", fstream::in);
        tempGrpList.open("eTarApp.app/Contents/Resources/tempgroups.vtar", fstream::out);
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
        sGrpList.open("/home/balute/groups.vtar", fstream::in);
        tempGrpList.open("/home/balute/tempgroups.vtar", fstream::out);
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
            remove("eTarApp.app/Contents/Resources/groups.vtar");
            rename("eTarApp.app/Contents/Resources/tempgroups.vtar", "eTarApp.app/Contents/Resources/groups.vtar");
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
        remove("/home/balute/groups.vtar");
        rename("/home/balute/tempgroups.vtar", "/home/balute/groups.vtar");
#endif

        //update the friend list
        shaUpdateGroupList();
        if (groupLine != totalLines){
            groupEditList->setCurrentIndex(groupLine - 1);
            shaEditGroupSelected(groupEditList->currentText());
        } else if (totalLines == 1){
            groupEditList->setCurrentIndex(0);
            friendsToAdd->clear();
            curFriendsInGroup->clear();
        } else if (groupLine == totalLines) {
            groupEditList->setCurrentIndex(groupLine - 2);
            shaEditGroupSelected(groupEditList->currentText());
        }
        if (shaIsListGroups() == false){
            shaUpdateFriendList();
        }
    }
}

void MainWindowImpl::shaDeleteFriendFromGroups(QString friendToDel){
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
        groupList = fopen("eTarApp.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
            groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
    groupList = fopen("/home/balute/groups.vtar", "r");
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
        sGrpList.open("eTarApp.app/Contents/Resources/groups.vtar", fstream::in);
        tempGrpList.open("eTarApp.app/Contents/Resources/tempgroups.vtar", fstream::out);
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
    sGrpList.open("/home/balute/groups.vtar", fstream::in);
    tempGrpList.open("/home/balute/tempgroups.vtar", fstream::out);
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
            remove("eTarApp.app/Contents/Resources/groups.vtar");
            rename("eTarApp.app/Contents/Resources/tempgroups.vtar", "eTarApp.app/Contents/Resources/groups.vtar");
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
    remove("/home/balute/groups.vtar");
    rename("/home/balute/tempgroups.vtar", "/home/balute/groups.vtar");
#endif
}

void MainWindowImpl::shaEditFriendInGroups(QString friendToEdit, QString editedName){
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
        groupList = fopen("eTarApp.app/Contents/Resources/groups.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            groupList = fopen("/usr/share/vTar Lite/Data/groups.vtar", "r");
    #else
            groupList = fopen("/usr/share/vTar/Data/groups.vtar", "r");
    #endif
#else
    groupList = fopen("/home/balute/groups.vtar", "r");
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
        sGrpList.open("eTarApp.app/Contents/Resources/groups.vtar", fstream::in);
        tempGrpList.open("eTarApp.app/Contents/Resources/tempgroups.vtar", fstream::out);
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
    sGrpList.open("/home/balute/groups.vtar", fstream::in);
    tempGrpList.open("/home/balute/tempgroups.vtar", fstream::out);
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
            remove("eTarApp.app/Contents/Resources/groups.vtar");
            rename("eTarApp.app/Contents/Resources/tempgroups.vtar", "eTarApp.app/Contents/Resources/groups.vtar");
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
    remove("/home/balute/groups.vtar");
    rename("/home/balute/tempgroups.vtar", "/home/balute/groups.vtar");
#endif
}
