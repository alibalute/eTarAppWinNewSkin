#include "StdAfx.h"
#include "sharewindow.h"
#include "virtual.h"
#include "conversion.h"
#include "mainwindowimpl.h"
#include <fstream>


/****************************************************************************************\
* Sharing User Info Functions								 *
\****************************************************************************************/
/***************************************************************\
* Name: void updateUserInfo()       				*
* Parameters: N/A						*
* Description:  						*
\***************************************************************/
void sharewindow::updateUserInfo(){
    FILE *userInfoFile;
    QString saveFromName = getFromName();
    QString saveFromEmail = getFromEmail();
    QByteArray tempFromBA;
    char* tempFromName;
    char* tempFromEmail;
    char fromArray[1000];

    tempFromBA = saveFromName.toLocal8Bit();
    tempFromName = tempFromBA.data();
    strcpy(fromArray, tempFromName);
    strcat(fromArray, ",");

    tempFromBA.clear();
    tempFromBA = saveFromEmail.toLocal8Bit();
    tempFromEmail = tempFromBA.data();
    strcat(fromArray, tempFromEmail);

#ifdef macosx
    #ifdef freeVersion
        remove("vTar Lite.app/Contents/Resources/userinfo.vtar");
        userInfoFile = fopen("vTar Lite.app/Contents/Resources/userinfo.vtar", "w");
    #else
        remove("vTar.app/Contents/Resources/userinfo.vtar");
        userInfoFile = fopen("vTar.app/Contents/Resources/userinfo.vtar", "w");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
        remove("/usr/share/vTar Lite/Data/userinfo.vtar");
        userInfoFile = fopen("/usr/share/vTar Lite/Data/userinfo.vtar", "w");
    #else
        remove("/usr/share/vTar/Data/userinfo.vtar");
        userInfoFile = fopen("/usr/share/vTar/Data/userinfo.vtar", "w");
    #endif
#else
    remove("userinfo.vtar");
    userInfoFile = fopen("userinfo.vtar", "w");
#endif


    fwrite(fromArray, strlen(fromArray), 1, userInfoFile);
    fclose(userInfoFile);
}

/***************************************************************\
* Name: void checkUserInfo()           				*
* Parameters: N/A						*
* Description:  						*
\***************************************************************/
void sharewindow::checkUserInfo(){
    FILE *tempUserInfo;
    long fileSize;
    char userInfo[1000];
    char* pth;
    QString fileFromName, fileFromEmail;

    if (isGroupListEmpty() == true){
#ifdef withConsole
        cout << "No stored user info\n";
#endif
    } else {
#ifdef withConsole
        cout << "Stored user info found\n";
#endif

#ifdef macosx
    #ifdef freeVersion
            tempUserInfo = fopen("vTar Lite.app/Contents/Resources/userinfo.vtar", "r");
    #else
            tempUserInfo = fopen("vTar.app/Contents/Resources/userinfo.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            tempUserInfo = fopen("/usr/share/vTar Lite/Data/userinfo.vtar", "r");
    #else
            tempUserInfo = fopen("/usr/share/vTar/Data/userinfo.vtar", "r");
    #endif
#else
        tempUserInfo = fopen("userinfo.vtar", "r");
#endif
        fgets(userInfo, sizeof(userInfo), tempUserInfo);
        pth = strtok(userInfo, ",");
        fileFromName = pth;
        pth = strtok(NULL, ",");
        fileFromEmail = pth;
        shrFromName->setText(fileFromName);
        shrFromEmail->setText(fileFromEmail);
        fclose(tempUserInfo);
    }
}

/****************************************************************************************\
* Sharing Email Data Functions          						 *
\****************************************************************************************/
/***************************************************************\
* Name: QString getFriendEmail()            			*
* Parameters: N/A						*
* Description:  						*
\***************************************************************/
QString sharewindow::getFriendEmail(){
    if (isFriendListEmpty() == false){
        FILE* friendList;
        char* pch;
        char thisLine[1000];
        int nameCount = 0;
        int lineCount = 0;
        int selectedFriend;
        QString friendEmail;

        selectedFriend = shrFriendList->currentIndex();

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
            lineCount++;
            if (lineCount == (selectedFriend + 1)){
                pch = strtok(thisLine, ",");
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
            }
        }
        fclose(friendList);

        return friendEmail;
    } else {
        return NULL;
    }
}

/***************************************************************\
* Name: QString getFriendName()        				*
* Parameters: N/A						*
* Description:  						*
\***************************************************************/
QString sharewindow::getFriendName(){
    if (isFriendListEmpty() == false){
        FILE* friendList;
        char* pch;
        char thisLine[1000];
        int nameCount = 0;
        int lineCount = 0;
        int selectedFriend;
        QString friendName;

        selectedFriend = shrFriendList->currentIndex();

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
            lineCount++;
            if (lineCount == (selectedFriend + 1)){
                pch = strtok(thisLine, ",");
                friendName = pch;
                nameCount++;
                while (pch != NULL){
                    pch = strtok(NULL, ",");
                    if (pch == NULL){
#ifdef withConsole
                        cout << "pch is null at namecount == " << nameCount << "\n";
#endif
                    } else {
                        nameCount++;
                    }

                    if (nameCount == 2){
                        nameCount = 0;
                        break;
                    }
                }
            }
        }
        fclose(friendList);

        return friendName;
    } else {
        return NULL;
    }
}

/***************************************************************\
* Name: QString getFromName()          				*
* Parameters: N/A						*
* Description:  						*
\***************************************************************/
QString sharewindow::getFromName(){
    QString tempFromName = shrFromName->text();
    if (tempFromName != "" && tempFromName.startsWith(" ") == false){
        return tempFromName;
    } else {
        return NULL;
    }
}

/***************************************************************\
* Name: QString getFromEmail()         				*
* Parameters: N/A						*
* Description:  						*
\***************************************************************/
QString sharewindow::getFromEmail(){
    QString tempFromEmail = shrFromEmail->text();
    if (tempFromEmail != "" && tempFromEmail.startsWith(" ") == false){
        return tempFromEmail;
    } else {
        return NULL;
    }
}

/***************************************************************\
* Name: QString getMessageBody()      				*
* Parameters: N/A						*
* Description:  						*
\***************************************************************/
QString sharewindow::getMessageBody(){
    QString tempMessageBody = shrBodyEdit->toPlainText();
    if (tempMessageBody != ""){
        return tempMessageBody;
    } else {
        return NULL;
    }
}

