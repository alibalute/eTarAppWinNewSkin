#include "StdAfx.h"
#include "conversion.h"
#include "mainwindowimpl.h"
#include <fstream>

#ifdef windows
    #include "sharewindow.h"
#endif

/****************************************************************************************\
* Sharing User Info Functions								 *
\****************************************************************************************/
/***************************************************************\
* Name: void updateUserInfo()       				*
* Parameters: N/A						*
* Description:  						*
\***************************************************************/
void MainWindowImpl::shaUpdateUserInfo(){
    FILE *userInfoFile;
    QString saveFromName = shaGetFromName();
    QString saveFromEmail = shaGetFromEmail();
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
        remove("eTarApp.app/Contents/Resources/userinfo.vtar");
        userInfoFile = fopen("eTarApp.app/Contents/Resources/userinfo.vtar", "w");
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
    remove("/home/balute/userinfo.vtar");
    userInfoFile = fopen("/home/balute/userinfo.vtar", "w");
#endif


    fwrite(fromArray, strlen(fromArray), 1, userInfoFile);
    fclose(userInfoFile);
}

/***************************************************************\
* Name: void checkUserInfo()           				*
* Parameters: N/A						*
* Description:  						*
\***************************************************************/
void MainWindowImpl::shaCheckUserInfo(){
    FILE *tempUserInfo;
    long fileSize;
    char userInfo[1000];
    char* pth;
    QString fileFromName, fileFromEmail;

    if (shaIsGroupListEmpty() == true){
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
            tempUserInfo = fopen("eTarApp.app/Contents/Resources/userinfo.vtar", "r");
    #endif
#elif defined ubuntu
    #ifdef freeVersion
            tempUserInfo = fopen("/usr/share/vTar Lite/Data/userinfo.vtar", "r");
    #else
            tempUserInfo = fopen("/usr/share/vTar/Data/userinfo.vtar", "r");
    #endif
#else
        tempUserInfo = fopen("/home/balute/userinfo.vtar", "r");
#endif
        fgets(userInfo, sizeof(userInfo), tempUserInfo);
        pth = strtok(userInfo, ",");
        fileFromName = pth;
        pth = strtok(NULL, ",");
        fileFromEmail = pth;
        shaFromName->setText(fileFromName);
        shaFromEmail->setText(fileFromEmail);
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
QString MainWindowImpl::shaGetFriendEmail(){
    if (shaIsFriendListEmpty() == false){
        FILE* friendList;
        char* pch;
        char thisLine[1000];
        int nameCount = 0;
        int lineCount = 0;
        int selectedFriend;
        QString friendEmail;

        selectedFriend = shaFriendList->currentIndex();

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
QString MainWindowImpl::shaGetFriendName(){
    if (shaIsFriendListEmpty() == false){
        FILE* friendList;
        char* pch;
        char thisLine[1000];
        int nameCount = 0;
        int lineCount = 0;
        int selectedFriend;
        QString friendName;

        selectedFriend = shaFriendList->currentIndex();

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
QString MainWindowImpl::shaGetFromName(){
    QString tempFromName = shaFromName->text();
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
QString MainWindowImpl::shaGetFromEmail(){
    QString tempFromEmail = shaFromEmail->text();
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
QString MainWindowImpl::shaGetMessageBody(){
    QString tempMessageBody = shaBodyEdit->toPlainText();
    if (tempMessageBody != ""){
        return tempMessageBody;
    } else {
        return NULL;
    }
}

