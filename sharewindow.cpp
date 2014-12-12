#include "StdAfx.h"
#include "sharewindow.h"
#include "virtual.h"
#include "conversion.h"
#include "mainwindowimpl.h"
#include <fstream>

#ifdef win_smtp
#include <cstring>
#endif

/****************************************************************************************\
* Sharing Variables									*
\****************************************************************************************/
sharewindow *myShare;
Virtual *shareVirtual;
pthread_t shr_thread;
bool listGroups = false;

#ifdef win_smtp
CString attach;
#endif

#ifdef linux_smtp
char attachFilePath[1000];
#endif

/****************************************************************************************\
* Sharing Constructor and Destructor							 *
\****************************************************************************************/
//Constructor
sharewindow::sharewindow(QWidget *parent, Qt::WFlags f)
    : QWidget(parent, f)
{
    setupUi(this);
    myShare = this;

    shareVirtual = getVirtualPointer();
//    shareVirtual->shareQuickSendBtn->setEnabled(false);
    shareStack->setCurrentIndex(0);
    updateFriendList();
#ifdef smtp_en
    updateFileList();
#endif
    fileList->setCurrentRow(0);
    checkUserInfo();
}

//Destructor
sharewindow::~sharewindow()
{

}

/****************************************************************************************\
* Sharing Functions																		 *
\****************************************************************************************/
/***************************************************************\
* Name: sharewindow* getSharePtr()								*
* Parameters: N/A												*
* Description: This function returns a pointer to the share		*
* window GUI so it can be maniuplated outside of the class		*
* functions.													*
\***************************************************************/
sharewindow* getSharePtr(){
    return myShare;
}

#ifdef windows
/***************************************************************\
* Name: void virOpenShare()										*
* Parameters: N/A												*
* Description: This function will set the Share window to		*
* its main page and then call the show() function.				*
\***************************************************************/
void Virtual::virOpenShare(){
    myShare->shareStack->setCurrentIndex(0);
    myShare->show();
}

/***************************************************************\
* Name: void virUpdateShareMenu(int)							*
* Parameters: int vIndex - friend list index					*
* Description: This function updates the friend list on the		*
* share windowGUI when a friend is selected in the main window.	*
\***************************************************************/
void Virtual::virUpdateShareMenu(int vIndex){
    myShare->shrFriendList->setCurrentIndex(vIndex);
}

/***************************************************************\
* Name: void virQuickSend()           							*
* Parameters: N/A												*
* Description: When this function is called it calls the        *
* send message function from the Virtaul GUI                    *
\***************************************************************/
void Virtual::virQuickSend(){
#ifdef smtp_en
    myShare->shrSendMessage();
#endif
}
#endif

/***************************************************************\
* Name: void shrUpdateOtherMenu(int)							*
* Parameters: int sIndex - friend list index					*
* Description: This function updates the friend list on the		*
* main GUI when a friend is selected in the share window.		*
\***************************************************************/
void sharewindow::shrUpdateOtherMenu(int sIndex){
    shareVirtual = getVirtualPointer();
//    shareVirtual->virShareBox->setCurrentIndex(sIndex);
}

/***************************************************************\
* Name: void shrReturn()            							*
* Parameters: N/A												*
* Description: When this function is called it sets the         *
* share window to its main page                                 *
\***************************************************************/
void sharewindow::shrReturn(){
    shareStack->setCurrentIndex(0);
}

/***************************************************************\
* Name: void shrFriendMenu()           							*
* Parameters: N/A												*
* Description: When this function is called it sets the share   *
* window to the friend menu page                                *
\***************************************************************/
void sharewindow::shrFriendMenu(){
    shareStack->setCurrentIndex(1);
}



/***************************************************************\
* Name: void shrGroupFriendSwitch()    							*
* Parameters: N/A												*
* Description: This function will switch the recipient list     *
* between friends and groups                                    *
\***************************************************************/
void sharewindow::shrGroupFriendSwitch(){
    listGroups = !listGroups;
    if (listGroups == false){
        updateFriendList();
        shrGroupToggleBtn->setText("Switch to Groups");
    } else {
        updateGroupList();
        if (shrFriendList->count() != 0){
            shrGroupToggleBtn->setText("Switch to Friends");
        } else {
            listGroups = !listGroups;
            updateFriendList();
            QMessageBox::information(0, "No Groups", "Please create a group first");
        }
    }
}

/***************************************************************\
* Name: void isListGroups                   					*
* Parameters: N/A												*
* Description: This functions returns the status of the         *
* recipient list. If groups are listed, it will return true.    *
\***************************************************************/
bool sharewindow::isListGroups(){
    if (listGroups == true){
        return true;
    } else {
        return false;
    }
}

#ifdef win_smtp
/****************************************************************************************\
* Sharing Attachment Functions															 *
\****************************************************************************************/
void sharewindow::setAttachment(QString attachPath){
    QFileInfo attachFileInfo(attachPath);
    QString attachFileName = attachFileInfo.fileName();
    shrAttachNameLbl->setText(attachFileName);

    QByteArray attachBA = attachPath.toLocal8Bit();
    char * myAttachPath = attachBA.data();
    CString tempAttachString(myAttachPath);
    attach = tempAttachString;
}

void sharewindow::shrSelectFile(){
    shareStack->setCurrentIndex(6);
}

void sharewindow::shrFileSelected(){
    shareVirtual = getVirtualPointer();
    QListWidgetItem *myItem = fileList->currentItem();
    QString itemStr = myItem->text();
    shrAttachNameLbl->setText(itemStr);
    itemStr.prepend("./midi/");
    QByteArray itemBA = itemStr.toLocal8Bit();
    char * itemName = itemBA.data();
    cout << itemName << "\n";
    CString tempCString(itemName);
    attach = tempCString;
//    shareVirtual->shareQuickSendBtn->setEnabled(true);
    shareStack->setCurrentIndex(0);
}

void sharewindow::shrOtherFile(){
    QString sendFilePath;
    QByteArray sendFileBA;
    sendFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), "./midi", tr("MIDI File (*.mid)"));

    if (sendFilePath != NULL){
        QFileInfo sendFileInfo(sendFilePath);
        QString sendFileName = sendFileInfo.fileName();
        shrAttachNameLbl->setText(sendFileName);

        sendFileBA = sendFilePath.toLocal8Bit();
        char * saveFilePath = sendFileBA.data();
        cout << saveFilePath << "\n";
        CString tempCString(saveFilePath);
        attach = tempCString;
        shareStack->setCurrentIndex(0);
    } else {
        cout << "NULL FILE PATH\n";
        shareStack->setCurrentIndex(0);
    }
}

void sharewindow::updateFileList(){
    WIN32_FIND_DATA MidiFileData;
    HANDLE midiFind;
    QString tempFileName;
    const size_t newsize = 100;
    char *nstring = new char[newsize];
    size_t convertedChars = 0;
    size_t origsize;

    fileList->clear();

    midiFind = FindFirstFile(L"./midi/*.mid", &MidiFileData);
    origsize = wcslen(MidiFileData.cFileName) + 1;
    wcstombs_s(&convertedChars, nstring, origsize, MidiFileData.cFileName, _TRUNCATE);
    tempFileName = nstring;
    fileList->addItem(tempFileName);

    while (FindNextFile(midiFind, &MidiFileData) != FALSE){
        convertedChars = 0;
        origsize = wcslen(MidiFileData.cFileName) + 1;
        wcstombs_s(&convertedChars, nstring, origsize, MidiFileData.cFileName, _TRUNCATE);
        tempFileName = nstring;
        fileList->addItem(tempFileName);
    }

}

/****************************************************************************************\
* Sharing Message Functions																 *
\****************************************************************************************/
void sharewindow::shrSendMessage(){
    int createRet = pthread_create(&shr_thread, NULL, shr_check_thread, NULL);
    if (createRet == 0){
        cout << "email thread.\n";
    }
}

void *shr_check_thread(void *ptr){
    CPJNSMTPConnection smtp;
    CPJNSMTPMessage m;
    CPJNSMTPBodyPart b;

    QString tempSendStr;
    QByteArray tempSendBA;

    bool isCustomMessage = false;

    char fromHeader[1000] = "From: ";
    char replyHeader[1000] = "reply-to: ";
    char returnHeader[1000] = "Return-Path: <";
    char tempSubject[1000];
    char tempBodyMessage[1000];
    char tempCustomMessage[1000];

    char* tempToAddress;
    char* tempToName;
    char* tempFromAddress;
    char* tempFromName;
    char* tempBody;

    wchar_t* selectedToAddress;
    wchar_t* selectedToName;
    wchar_t* selectedFromAddress;
    wchar_t* selectedFromName;
    wchar_t* messageSubject;
    wchar_t* messageBody;
    wchar_t* messageOne;
    wchar_t* messageCustom;
    wchar_t* newFromHeader;
    wchar_t* newReplyHeader;
    wchar_t* newReturnHeader;

    int groupLen = myShare->getGroupLength();
    QString friendGrpName;
    QString friendGrpEmail;
    int numberOfGroups;

    shareVirtual = getVirtualPointer();

    myShare->shrStatus->clear();
//    shareVirtual->virEmailStatus->clear();

    myShare->shrStatus->setText("Preparing to send..");
//    shareVirtual->virEmailStatus->setText("Preparing to send..");

    //Friends Email
    tempSendStr = myShare->getFriendEmail();
    if (tempSendStr != NULL){
        tempSendBA = tempSendStr.toLocal8Bit();
        tempToAddress = tempSendBA.data();
        selectedToAddress = convertCharToWchar(tempToAddress);
        wcout << "Sending to: " << selectedToAddress << "\n";

        //Friends Name
        tempSendStr.clear();
        tempSendBA.clear();
        tempSendStr = myShare->getFriendName();
        if (tempSendStr != NULL){
            tempSendBA = tempSendStr.toLocal8Bit();
            tempToName = tempSendBA.data();
            selectedToName = convertCharToWchar(tempToName);

            //Sender Email
            tempSendStr.clear();
            tempSendBA.clear();
            tempSendStr = myShare->getFromEmail();
            if (tempSendStr != NULL){
                tempSendBA = tempSendStr.toLocal8Bit();
                tempFromAddress = tempSendBA.data();
                selectedFromAddress = convertCharToWchar(tempFromAddress);

                //from header
                strcat(fromHeader, tempFromAddress);
                newFromHeader = convertCharToWchar(fromHeader);
                CString myFromHeader = newFromHeader;

                //returnHeader
                strcat(returnHeader, tempFromAddress);
                strcat(returnHeader, ">");
                newReturnHeader = convertCharToWchar(returnHeader);
                CString myReturnHeader = newReturnHeader;

                //Sender Name
                tempSendStr.clear();
                tempSendBA.clear();
                tempSendStr = myShare->getFromName();
                if (tempSendStr != NULL){
                    tempSendBA = tempSendStr.toLocal8Bit();
                    tempFromName = tempSendBA.data();
                    selectedFromName = convertCharToWchar(tempFromName);

                    //message subject
                    strcpy(tempSubject, tempFromName);
                    strcat(tempSubject, " has sent you a song!");
                    messageSubject = convertCharToWchar(tempSubject);

                    //a line of the message body
                    strcpy(tempBodyMessage, tempFromName);
                    strcat(tempBodyMessage, " has composed this musical message for you using the vTar.");
                    messageOne = convertCharToWchar(tempBodyMessage);

                    strcpy(tempCustomMessage, tempFromName);
                    strcat(tempCustomMessage, " left you this message:");
                    messageCustom = convertCharToWchar(tempCustomMessage);

                    //get custom message body
                    tempSendStr.clear();
                    tempSendBA.clear();
                    tempSendStr = myShare->getMessageBody();
                    if (tempSendStr != NULL){
                        tempSendBA = tempSendStr.toLocal8Bit();
                        tempBody = tempSendBA.data();
                        messageBody = convertCharToWchar(tempBody);
                        isCustomMessage = true;
                    } else {
                        isCustomMessage = false;
                    }

                    myShare->shrStatus->setText("Connecting..");
//                    shareVirtual->virEmailStatus->setText("Connecting..");

                    //connect to smtp server
                    smtp.ConnectToInternet();
                    smtp.Connect(_T("smtp.gmail.com"), CPJNSMTPConnection::AUTH_LOGIN, _T("balutesongs@gmail.com"), _T("etareman88"), 587, CPJNSMTPConnection::STARTTLS);

                    myShare->shrStatus->setText("Connected.");
//                    shareVirtual->virEmailStatus->setText("Connected.");

                    if (myShare->isListGroups() == false){
                        //set addresses and headers
                        CPJNSMTPAddress toAddress(selectedToAddress);
                        m.m_To.Add(toAddress);

                    } else {
                        numberOfGroups = myShare->shrFriendList->count();
                        CPJNSMTPAddress toAddress(selectedFromAddress);
                        m.m_To.Add(toAddress);
                        if (numberOfGroups != 0){
                            for (int grpNameCnt = 0; grpNameCnt < groupLen; grpNameCnt++){
                                friendGrpName = myShare->getGroupNameAt(grpNameCnt);
                                friendGrpEmail = myShare->getEmailFor(friendGrpName);

                                friendGrpName.remove(QChar('\n'));
                                friendGrpEmail.remove(QChar('\n'));

                                tempSendBA = friendGrpEmail.toLocal8Bit();
                                tempToAddress = tempSendBA.data();
                                selectedToAddress = convertCharToWchar(tempToAddress);
                                CPJNSMTPAddress bccAddress(selectedToAddress);
                                m.m_BCC.Add(bccAddress);
                            }
                        }
                    }

                    m.m_From = CPJNSMTPAddress(selectedFromAddress);
                    m.m_ReplyTo = CPJNSMTPAddress(selectedFromAddress);
                    m.AddCustomHeader(myFromHeader);

                    //Subject
                    m.m_sSubject = messageSubject;

                    //Message Body
                    m.AddTextBody(messageOne);

                    b.SetText(_T("You can also easily compose a piece of music and send it to your friends."));
                    m.AddBodyPart(b);

                    b.SetText(_T("Download the vTar from here:"));
                    m.AddBodyPart(b);

                    b.SetText(_T(""));
                    m.AddBodyPart(b);

                    b.SetText(_T("Balute, Inc."));
                    m.AddBodyPart(b);

                    b.SetText(_T("http://www.balute.com/download"));
                    m.AddBodyPart(b);

                    if (isCustomMessage == true){
                        b.SetText(_T(""));
                        m.AddBodyPart(b);

                        b.SetText(messageCustom);
                        m.AddBodyPart(b);

                        b.SetText(messageBody);
                        m.AddBodyPart(b);
                    }

                    //attachment
                    if (attach.IsEmpty() == false){
                        m.AddMultipleAttachments(attach);

                        myShare->shrStatus->setText("Sending..");
//                        shareVirtual->virEmailStatus->setText("Sending..");

                        //send message
                        smtp.SendMessage(m);
                        myShare->updateUserInfo();

                        m.m_To.RemoveAll();
                        smtp.Disconnect();

                        myShare->shrStatus->setText("Successfully sent.");
//                        shareVirtual->virEmailStatus->setText("Successfully sent.");
                    } else {
                        QMessageBox::information(0, "Error", "Please select an attachment");
                    }
                } else {
                    QMessageBox::information(0, "Error", "Please enter valid 'From Name'");
                }
            } else {
                QMessageBox::information(0, "Error", "Please enter valid 'From E-Mail'");
            }
        } else {
            QMessageBox::information(0, "Error", "Could not get Friend Name");
        }
    } else {
        QMessageBox::information(0, "Error", "Could not get Friend E-Mail");
    }

    return NULL;
}

#elif defined linux_smtp
// Certificate verifier (TLS/SSL)
// This class implements the ability to verify certificates from SMTP servers, specifically X.509. It accepts all certificates
class interactiveCertificateVerifier : public vmime::security::cert::defaultCertificateVerifier
{
public:

    void verify(vmime::ref <vmime::security::cert::certificateChain> chain)
    {
        try
        {
            setX509TrustedCerts(m_trustedCerts);

            defaultCertificateVerifier::verify(chain);
        }
        catch (vmime::exceptions::certificate_verification_exception&)
        {
            // Obtain subject's certificate
            vmime::ref <vmime::security::cert::certificate> cert = chain->getAt(0);

            // Accept it, and remember user's choice for later
            if (cert->getType() == "X.509")
            {
                m_trustedCerts.push_back(cert.dynamicCast <vmime::security::cert::X509Certificate>());
            }
            return;
        }
    }

private:

    static std::vector <vmime::ref <vmime::security::cert::X509Certificate> > m_trustedCerts;
};


std::vector <vmime::ref <vmime::security::cert::X509Certificate> >
        interactiveCertificateVerifier::m_trustedCerts;

/****************************************************************************************\
* Sharing Attachment Functions															 *
\****************************************************************************************/
/***************************************************************\
* Name: void setAttachment(QString)                   			*
* Parameters: QString attachPath - path to attachment			*
* Description: This function is passed a path to a file and sets*
* it as the file attachment for sent emails                     *
\***************************************************************/
void sharewindow::setAttachment(QString attachPath){
    QFileInfo attachFileInfo(attachPath);
    QString attachFileName = attachFileInfo.fileName();
    shrAttachNameLbl->setText(attachFileName);

    QByteArray attachBA = attachPath.toLocal8Bit();
    char * myAttachPath = attachBA.data();
    strcpy(attachFilePath, myAttachPath);
}

/***************************************************************\
* Name: void shrSelectFile()                 					*
* Parameters: N/A												*
* Description: This function will switch the share window to its*
* attachment page.                                              *
\***************************************************************/
void sharewindow::shrSelectFile(){
    shareStack->setCurrentIndex(6);
}

void sharewindow::shrFileSelected(){
    char fileSavePath[1000];
#ifdef macosx
    char* envHome = getenv("HOME");
    strcpy(fileSavePath, envHome);
    strcat(fileSavePath, "/Documents/vTar MIDI/");
#elif defined ubuntu
    #ifdef freeVersion
        strcpy(fileSavePath, "/usr/share/vTar Lite/Data/midi/");
    #else
        strcpy(fileSavePath, "/usr/share/vTar/Data/midi/");
    #endif
#else
    strcpy(fileSavePath, "./midi/");
#endif

    shareVirtual = getVirtualPointer();
    QListWidgetItem *myItem = fileList->currentItem();
    QString itemStr = myItem->text();
    shrAttachNameLbl->setText(itemStr);
    itemStr.prepend(fileSavePath);
    QByteArray itemBA = itemStr.toLocal8Bit();
    char * itemName = itemBA.data();
    cout << itemName << "\n";
    strcpy(attachFilePath, itemName);
    //shareVirtual->shareQuickSendBtn->setEnabled(true);
    shareStack->setCurrentIndex(0);
}

void sharewindow::shrOtherFile(){
    QString sendFilePath;
    QByteArray sendFileBA;

    char fileSavePath[1000];
#ifdef macosx
    char* envHome = getenv("HOME");
    strcpy(fileSavePath, envHome);
    strcat(fileSavePath, "/Documents/vTar MIDI/");
#elif defined ubuntu
    #ifdef freeVersion
        strcpy(fileSavePath, "/usr/share/vTar Lite/Data/midi/");
    #else
        strcpy(fileSavePath, "/usr/share/vTar/Data/midi/");
    #endif
#else
    strcpy(fileSavePath, "./midi/");
#endif

    sendFilePath = QFileDialog::getOpenFileName(this, tr("Open Midi File"), fileSavePath, tr("MIDI File (*.mid)"));

    if (sendFilePath != NULL){
        QFileInfo sendFileInfo(sendFilePath);
        QString sendFileName = sendFileInfo.fileName();
        shrAttachNameLbl->setText(sendFileName);

        sendFileBA = sendFilePath.toLocal8Bit();
        char * saveFilePath = sendFileBA.data();
        cout << saveFilePath << "\n";
        strcpy(attachFilePath, saveFilePath);
        shareStack->setCurrentIndex(0);
    } else {
        cout << "NULL FILE PATH\n";
        shareStack->setCurrentIndex(0);
    }
}

void sharewindow::updateFileList(){
    DIR *dpdf;
    struct dirent *epdf;
    QString tempFileNameStr;

    char fileSavePath[1000];
#ifdef macosx
    char* envHome = getenv("HOME");
    strcpy(fileSavePath, envHome);
    strcat(fileSavePath, "/Documents/vTar MIDI/");
#elif defined ubuntu
    #ifdef freeVersion
        strcpy(fileSavePath, "/usr/share/vTar Lite/Data/midi/");
    #else
        strcpy(fileSavePath, "/usr/share/vTar/Data/midi/");
    #endif
#else
    strcpy(fileSavePath, "./midi/");
#endif

    fileList->clear();

    dpdf = opendir(fileSavePath);
    if (dpdf != NULL){
        while (epdf = readdir(dpdf)){
            tempFileNameStr = epdf->d_name;
            if (tempFileNameStr.startsWith(".") != (true)){
                fileList->addItem(tempFileNameStr);
            }
        }
    }
}

/****************************************************************************************\
* Sharing Message Functions																 *
\****************************************************************************************/
void sharewindow::shrSendMessage(){
    int createRet;
    if (listGroups == false){
        createRet = pthread_create(&shr_thread, NULL, shr_check_thread, NULL);
    } else if (listGroups == true){
        createRet = pthread_create(&shr_thread, NULL, shr_group_thread, NULL);
    }
    if (createRet == 0){
#ifdef withConsole
        cout << "email thread created.\n";
#endif
    }
}

void *shr_check_thread(void *ptr){
    char* tempToAddress;
    char toAddress[1000];
    char* tempToName;
    char toName[1000];
    char* tempFromAddress;
    char fromAddress[1000];
    char* tempFromName;
    char fromName[1000];
    char* tempCustom;

    char localPart[1000];
    char domainPart[1000];
    bool localPartDone = false;
    int localPartLen = 0;

    char mailMsg[1000];
    char msgBody[1000];
    char subject[1000];

    QString tempSendStr;
    QByteArray tempSendBA;

    int friendCount = myShare->shrFriendList->count();

    shareVirtual = getVirtualPointer();

    vmime::platform::setHandler<vmime::platforms::posix::posixHandler>();

    if (friendCount != 0){

        //Friends Email
        tempSendStr = myShare->getFriendEmail();
        if (tempSendStr != NULL){
            tempSendStr.remove(QChar('\n'));
            tempSendBA = tempSendStr.toLocal8Bit();
            tempToAddress = tempSendBA.data();
            strcpy(toAddress, tempToAddress);

            //Friends Name
            tempSendStr.clear();
            tempSendBA.clear();
            tempSendStr = myShare->getFriendName();
            if (tempSendStr != NULL){
                tempSendStr.remove(QChar('\n'));
                tempSendBA = tempSendStr.toLocal8Bit();
                tempToName = tempSendBA.data();
                strcpy(toName, tempToName);

                //Sender Email
                tempSendStr.clear();
                tempSendBA.clear();
                tempSendStr = myShare->getFromEmail();
                if (tempSendStr != NULL){
                    tempSendStr.remove(QChar('\n'));
                    tempSendBA = tempSendStr.toLocal8Bit();
                    tempFromAddress = tempSendBA.data();
                    strcpy(fromAddress, tempFromAddress);

                    //Sender Name
                    tempSendStr.clear();
                    tempSendBA.clear();
                    tempSendStr = myShare->getFromName();
                    if (tempSendStr != NULL){
                        tempSendStr.remove(QChar('\n'));
                        tempSendBA = tempSendStr.toLocal8Bit();
                        tempFromName = tempSendBA.data();
                        strcpy(fromName, tempFromName);

                        //message subject
                        strcpy(subject, tempFromName);
                        strcat(subject, " has sent you a song!");

                        //a line of the message body
                        strcpy(msgBody, tempFromName);
                        strcat(msgBody, " has composed this musical message for you using the vTar.\n");
                        strcat(msgBody, "You can also easily compose a piece of music and send it to your friends.\n");
                        strcat(msgBody, "Download the vTar from here:\n");
                        strcat(msgBody, "Balute, Inc.\n");
                        strcat(msgBody, "http://www.balute.com/download");

                        strcpy(mailMsg, tempFromName);
                        strcat(mailMsg, " left you this message:\n");

                        //get custom message body
                        tempSendStr.clear();
                        tempSendBA.clear();
                        tempSendStr = myShare->getMessageBody();
                        if (tempSendStr != NULL){
                            tempSendBA = tempSendStr.toLocal8Bit();
                            tempCustom = tempSendBA.data();

                            strcat(msgBody, "\n\n");
                            strcat(msgBody, mailMsg);
                            strcat(msgBody, tempCustom);
                        }

                        if (attachFilePath[0] != '\0'){
                            //shareVirtual->virEmailStatus->setText("Preparing Message..");
                            myShare->shrStatus->setText("Preparing Message..");

                            //message builder
                            vmime::messageBuilder mb;

                            vmime::text textFromName(fromName);
                            vmime::text textToName(toName);

                            mb.setExpeditor(vmime::mailbox(textFromName, fromAddress));  //from
                            vmime::addressList to2;

                            to2.appendAddress(vmime::create <vmime::mailbox>(textToName, toAddress)); //to
                            mb.setRecipients(to2);
                            mb.setSubject(vmime::text(subject)); //Subject

                            mb.getTextPart()->setText(vmime::create <vmime::stringContentHandler>(msgBody)); //body


                            vmime::ref <vmime::fileAttachment> a = vmime::create <vmime::fileAttachment>
                                                                   (attachFilePath, vmime::mediaType("application/octet-stream"), vmime::text("MIDI File"));


                            mb.attach(a);

                            vmime::ref <vmime::message> msg = mb.construct();

                            //Change Headers
                            vmime::ref <vmime::header> hdr = msg->getHeader();
                            vmime::headerFieldFactory* hfFactory = vmime::headerFieldFactory::getInstance();

                            //From Header
                            vmime::ref <vmime::headerField> fromField = hfFactory->create(vmime::fields::FROM);
                            fromField->setValue(vmime::create<vmime::mailbox>(textFromName, fromAddress));
                            hdr->appendField(fromField);

                            //Sender Header
                            vmime::ref <vmime::headerField> senderField = hfFactory->create(vmime::fields::SENDER);
                            senderField->setValue(vmime::create<vmime::mailbox>(textFromName, fromAddress));
                            hdr->appendField(senderField);

                            //Reply To Header
                            vmime::ref <vmime::headerField> replyToField = hfFactory->create(vmime::fields::REPLY_TO);
                            replyToField->setValue(vmime::create<vmime::mailbox>(fromAddress));
                            hdr->appendField(replyToField);

                            //Split from address into local and domain parts
                            for(int i = 0; fromAddress[i] != '\0'; i++){
                                if (fromAddress[i] != '@'){
                                    if (localPartDone == false){
                                        localPart[i] = fromAddress[i];
                                        localPartLen++;
                                    } else {
                                        domainPart[i - (localPartLen + 1)] = fromAddress[i];
                                    }
                                } else {
                                    localPartDone = true;
                                }
                            }

                            string fromLocalPart(localPart);
                            string fromDomainPart(domainPart);

                            //Return-Path Header
                            vmime::ref <vmime::headerField> returnPathField = hfFactory->create(vmime::fields::RETURN_PATH);
                            returnPathField->setValue(vmime::path(fromLocalPart, fromDomainPart));
                            hdr->appendField(returnPathField);

                            //Connect and Send
                            //shareVirtual->virEmailStatus->setText("Connecting..");
                            myShare->shrStatus->setText("Connecting..");
                            vmime::utility::url url("smtp://smtp.gmail.com");
                            vmime::ref <vmime::net::session> sess = vmime::create <vmime::net::session>();
                            vmime::ref <vmime::net::transport> tr = sess->getTransport(url) ;
                            tr->setProperty("connection.tls", true);
                            tr->setCertificateVerifier(vmime::create <interactiveCertificateVerifier>());
                            tr->setProperty("options.need-authentication", true);
                            tr->setProperty("server.port", 587);
                            tr->setProperty("auth.username", "balutesongs@gmail.com");
                            tr->setProperty("auth.password", "etareman88");
                            tr->connect();
                            //shareVirtual->virEmailStatus->setText("Sending..");
                            myShare->shrStatus->setText("Sending..");
                            tr->send(msg);
                            tr->disconnect();
                            myShare->updateUserInfo();
                            //shareVirtual->virEmailStatus->setText("Message Sent Successfully");
                            myShare->shrStatus->setText("Message Sent Successfully");
                        } else {
                            //shareVirtual->virEmailStatus->setText("Please select an attachment");
                            myShare->shrStatus->setText("Please select an attachment");
                        }
                    } else {
                        //shareVirtual->virEmailStatus->setText("Please enter valid 'From Name'");
                        myShare->shrStatus->setText("Please enter a valid 'From Name'");
                    }
                } else {
                    //shareVirtual->virEmailStatus->setText("Please enter valid 'From E-Mail'");
                    myShare->shrStatus->setText("Please enter a valid 'From E-Mail'");
                }
            } else {
                //shareVirtual->virEmailStatus->setText("Could not get 'Friend Name'");
                myShare->shrStatus->setText("Could not get 'Friend Name'");
            }
        } else {
            //shareVirtual->virEmailStatus->setText("Could not get 'Friend E-Mail'");
            myShare->shrStatus->setText("Could not get 'Friend E-Mail'");
        }
    } else {
        //shareVirtual->virEmailStatus->setText("Please add a friend");
        myShare->shrStatus->setText("Please add a friend");
    }
    return NULL;
}

void *shr_group_thread(void *ptr){
    int groupLen = myShare->getGroupLength();
    QString friendGrpName;
    QString friendGrpEmail;

    QByteArray grpBA;
    char* tempGrpNamePtr;
    char* tempGrpEmailPtr;
    char curToAddress[1000];
    char curToName[1000];

    char* tempFromAddress;
    char fromAddress[1000];
    char* tempFromName;
    char fromName[1000];
    char* tempCustom;

    char localPart[1000];
    char domainPart[1000];
    bool localPartDone = false;
    int localPartLen = 0;

    char mailMsg[1000];
    char msgBody[1000];
    char subject[1000];

    int numberOfGroups;

    QString tempSendStr;
    QByteArray tempSendBA;

    shareVirtual = getVirtualPointer();

    vmime::platform::setHandler<vmime::platforms::posix::posixHandler>();

    vmime::addressList toBCC;
    vmime::addressList to2;

    numberOfGroups = myShare->shrFriendList->count();

    if (numberOfGroups != 0){

        for (int grpNameCnt = 0; grpNameCnt < groupLen; grpNameCnt++){
            friendGrpName = myShare->getGroupNameAt(grpNameCnt);
            friendGrpEmail = myShare->getEmailFor(friendGrpName);

            friendGrpName.remove(QChar('\n'));
            friendGrpEmail.remove(QChar('\n'));

            grpBA = friendGrpName.toLocal8Bit();
            tempGrpNamePtr = grpBA.data();
            strcpy(curToName, tempGrpNamePtr);

            grpBA.clear();

            grpBA = friendGrpEmail.toLocal8Bit();
            tempGrpEmailPtr = grpBA.data();
            strcpy(curToAddress, tempGrpEmailPtr);

            vmime::text vTextToName(curToName);

            toBCC.appendAddress(vmime::create <vmime::mailbox>(vTextToName, curToAddress));
        }

        tempSendStr = myShare->getFromEmail();
        if (tempSendStr != NULL){
            tempSendStr.remove(QChar('\n'));
            tempSendBA = tempSendStr.toLocal8Bit();
            tempFromAddress = tempSendBA.data();
            strcpy(fromAddress, tempFromAddress);

            //Sender Name
            tempSendStr.clear();
            tempSendBA.clear();
            tempSendStr = myShare->getFromName();
            if (tempSendStr != NULL){
                tempSendStr.remove(QChar('\n'));
                tempSendBA = tempSendStr.toLocal8Bit();
                tempFromName = tempSendBA.data();
                strcpy(fromName, tempFromName);

                //message subject
                strcpy(subject, tempFromName);
                strcat(subject, " has sent you a song!");

                //a line of the message body
                strcpy(msgBody, tempFromName);
                strcat(msgBody, " has composed this musical message for you using the vTar.\n");
                strcat(msgBody, "You can also easily compose a piece of music and send it to your friends.\n");
                strcat(msgBody, "Download the vTar from here:\n");
                strcat(msgBody, "Balute, Inc.\n");
                strcat(msgBody, "http://www.balute.com/download");

                strcpy(mailMsg, tempFromName);
                strcat(mailMsg, " left you this message:\n");

                //get custom message body
                tempSendStr.clear();
                tempSendBA.clear();
                tempSendStr = myShare->getMessageBody();
                if (tempSendStr != NULL){
                    tempSendBA = tempSendStr.toLocal8Bit();
                    tempCustom = tempSendBA.data();

                    strcat(msgBody, "\n\n");
                    strcat(msgBody, mailMsg);
                    strcat(msgBody, tempCustom);
                }

                if (attachFilePath[0] != '\0'){
                    //shareVirtual->virEmailStatus->setText("Preparing Message..");
                    myShare->shrStatus->setText("Preparing Message..");

                    //message builder
                    vmime::messageBuilder mb;

                    vmime::text textFromName(fromName);

                    mb.setExpeditor(vmime::mailbox(textFromName, fromAddress));  //from

                    to2.appendAddress(vmime::create <vmime::mailbox>(textFromName, fromAddress));
                    mb.setRecipients(to2);

                    mb.setBlindCopyRecipients(toBCC);

                    mb.setSubject(vmime::text(subject)); //Subject

                    mb.getTextPart()->setText(vmime::create <vmime::stringContentHandler>(msgBody)); //body

                    vmime::ref <vmime::fileAttachment> a = vmime::create <vmime::fileAttachment>
                                                           (attachFilePath, vmime::mediaType("application/octet-stream"), vmime::text("MIDI File"));

                    mb.attach(a);

                    vmime::ref <vmime::message> msg = mb.construct();

                    //Change Headers
                    vmime::ref <vmime::header> hdr = msg->getHeader();
                    vmime::headerFieldFactory* hfFactory = vmime::headerFieldFactory::getInstance();

                    //From Header
                    vmime::ref <vmime::headerField> fromField = hfFactory->create(vmime::fields::FROM);
                    fromField->setValue(vmime::create<vmime::mailbox>(textFromName, fromAddress));
                    hdr->appendField(fromField);

                    //Sender Header
                    vmime::ref <vmime::headerField> senderField = hfFactory->create(vmime::fields::SENDER);
                    senderField->setValue(vmime::create<vmime::mailbox>(textFromName, fromAddress));
                    hdr->appendField(senderField);

                    //Reply To Header
                    vmime::ref <vmime::headerField> replyToField = hfFactory->create(vmime::fields::REPLY_TO);
                    replyToField->setValue(vmime::create<vmime::mailbox>(fromAddress));
                    hdr->appendField(replyToField);

                    //Split from address into local and domain parts
                    for(int i = 0; fromAddress[i] != '\0'; i++){
                        if (fromAddress[i] != '@'){
                            if (localPartDone == false){
                                localPart[i] = fromAddress[i];
                                localPartLen++;
                            } else {
                                domainPart[i - (localPartLen + 1)] = fromAddress[i];
                            }
                        } else {
                            localPartDone = true;
                        }
                    }

                    string fromLocalPart(localPart);
                    string fromDomainPart(domainPart);

                    //Return-Path Header
                    vmime::ref <vmime::headerField> returnPathField = hfFactory->create(vmime::fields::RETURN_PATH);
                    returnPathField->setValue(vmime::path(fromLocalPart, fromDomainPart));
                    hdr->appendField(returnPathField);

                    //Connect and Send
                    //shareVirtual->virEmailStatus->setText("Connecting..");
                    myShare->shrStatus->setText("Connecting..");
                    vmime::utility::url url("smtp://smtp.gmail.com");
                    vmime::ref <vmime::net::session> sess = vmime::create <vmime::net::session>();
                    vmime::ref <vmime::net::transport> tr = sess->getTransport(url) ;
                    tr->setProperty("connection.tls", true);
                    tr->setCertificateVerifier(vmime::create <interactiveCertificateVerifier>());
                    tr->setProperty("options.need-authentication", true);
                    tr->setProperty("server.port", 587);
                    tr->setProperty("auth.username", "balutesongs@gmail.com");
                    tr->setProperty("auth.password", "etareman88");
                    tr->connect();
                    //shareVirtual->virEmailStatus->setText("Sending..");
                    myShare->shrStatus->setText("Sending..");
                    tr->send(msg);
                    tr->disconnect();
                    myShare->updateUserInfo();
                    //shareVirtual->virEmailStatus->setText("Message Sent Successfully");
                    myShare->shrStatus->setText("Message Sent Successfully");
                } else {
                    //shareVirtual->virEmailStatus->setText("Please select an attachment");
                    myShare->shrStatus->setText("Please select an attachment");
                }
            } else {
                //shareVirtual->virEmailStatus->setText("Please enter valid 'From Name'");
                myShare->shrStatus->setText("Please enter a valid 'From Name'");
            }
        } else {
            //shareVirtual->virEmailStatus->setText("Please enter valid 'From E-Mail'");
            myShare->shrStatus->setText("Please enter a valid 'From E-Mail'");
        }
    } else {
        //shareVirtual->virEmailStatus->setText("Please create a group");
        myShare->shrStatus->setText("Please create a group");
    }
    return NULL;
}


#endif
