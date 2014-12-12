#ifndef SHAREWINDOW_H
#define SHAREWINDOW_H

#include "config.h"
#include "ui_sharewindow.h"

#ifdef win_smtp
    #include "StdAfx.h"
    #include "PJNSmtp.h"
    //#include <cstring>
#endif


class sharewindow : public QWidget, public Ui::sharewindow
{
    Q_OBJECT

public:
    sharewindow(QWidget *parent = 0,  Qt::WFlags f = 0);
    ~sharewindow();

    void updateFriendList();
#ifdef smtp_en
    void updateFileList();
#endif
    void updateUserInfo();
    void checkUserInfo();

    void updateGroupList();
    int getGroupLength();
    QString getGroupNameAt(int);
    QString getEmailFor(QString);

    QString getFriendEmail();
    QString getFriendName();
    QString getFromName();
    QString getFromEmail();
    QString getMessageBody();

    void setAttachment(QString);

    bool isListGroups();

    bool isFriendListEmpty();
    bool isGroupListEmpty();

    void deleteFriendFromGroups(QString);
    void editFriendInGroups(QString, QString);

public slots:

#ifdef smtp_en
    void shrFileSelected();
	void shrSendMessage();
	void shrOtherFile();
    void shrSelectFile();
#endif

    //page switching
    void shrReturn();
    void shrFriendMenu();
    void shrAddFriend();
    void shrFriendEditPage();
    void shrCreateGroupPage();
    void shrEditGroupPage();

    //friend functions
    void shrUpdateOtherMenu(int);
    void shrGroupFriendSwitch();
    void shrFriendAdd();

    //edit friend functions
    void shrFriendToEdit(QString);
    void shrSaveEditedFriend();
    void shrDeleteFriend();

    //group functions
    void shrAddFriendToGroup();
    void shrRemoveFriendFromGroup();
    void shrCreateGroup();

    //edit group functions
    void shrEditGroupSelected(QString);
    void shrAddFriendToEditGrp();
    void shrRmvFriendFromEditGrp();
    void shrGrpEditDelete();
    void shrGrpEditSave();

};

sharewindow *getSharePtr();
void *shr_check_thread(void *);
void *shr_group_thread(void *);

#ifdef mac_smtp
int authinteract (auth_client_request_t request, char **result, int fields,
                  void *arg);
int tlsinteract (char *buf, int buflen, int rwflag, void *arg);
void event_cb (smtp_session_t session, int event_no, void *arg, ...);
void monitor_cb (const char *buf, int buflen, int writing, void *arg);
int handle_invalid_peer_certificate(long vfy_result);
#endif


#endif // SHAREWINDOW_H
