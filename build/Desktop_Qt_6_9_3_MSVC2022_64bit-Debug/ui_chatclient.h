/********************************************************************************
** Form generated from reading UI file 'chatclient.ui'
**
** Created by: Qt User Interface Compiler version 6.9.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_CHATCLIENT_H
#define UI_CHATCLIENT_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ChatClient
{
public:
    QVBoxLayout *verticalLayout;
    QTextEdit *txtMessageDisplay;
    QHBoxLayout *horizontalLayout_Connect;
    QLineEdit *txtServerIP;
    QLineEdit *txtServerPort;
    QPushButton *btnConnect;
    QHBoxLayout *horizontalLayout_Message;
    QLineEdit *txtMessageInput;
    QPushButton *btnSendMessage;
    QHBoxLayout *horizontalLayout_File;
    QListWidget *listFileList;
    QVBoxLayout *verticalLayout_FileBtn;
    QPushButton *btnUploadFile;
    QPushButton *btnGetFileList;
    QPushButton *btnDownloadFile;
    QSpacerItem *verticalSpacer;
    QLabel *labelStatus;

    void setupUi(QWidget *ChatClient)
    {
        if (ChatClient->objectName().isEmpty())
            ChatClient->setObjectName("ChatClient");
        ChatClient->resize(700, 550);
        verticalLayout = new QVBoxLayout(ChatClient);
        verticalLayout->setObjectName("verticalLayout");
        txtMessageDisplay = new QTextEdit(ChatClient);
        txtMessageDisplay->setObjectName("txtMessageDisplay");
        txtMessageDisplay->setReadOnly(true);

        verticalLayout->addWidget(txtMessageDisplay);

        horizontalLayout_Connect = new QHBoxLayout();
        horizontalLayout_Connect->setObjectName("horizontalLayout_Connect");
        txtServerIP = new QLineEdit(ChatClient);
        txtServerIP->setObjectName("txtServerIP");

        horizontalLayout_Connect->addWidget(txtServerIP);

        txtServerPort = new QLineEdit(ChatClient);
        txtServerPort->setObjectName("txtServerPort");
        txtServerPort->setMaxLength(5);

        horizontalLayout_Connect->addWidget(txtServerPort);

        btnConnect = new QPushButton(ChatClient);
        btnConnect->setObjectName("btnConnect");

        horizontalLayout_Connect->addWidget(btnConnect);


        verticalLayout->addLayout(horizontalLayout_Connect);

        horizontalLayout_Message = new QHBoxLayout();
        horizontalLayout_Message->setObjectName("horizontalLayout_Message");
        txtMessageInput = new QLineEdit(ChatClient);
        txtMessageInput->setObjectName("txtMessageInput");

        horizontalLayout_Message->addWidget(txtMessageInput);

        btnSendMessage = new QPushButton(ChatClient);
        btnSendMessage->setObjectName("btnSendMessage");
        btnSendMessage->setEnabled(false);

        horizontalLayout_Message->addWidget(btnSendMessage);


        verticalLayout->addLayout(horizontalLayout_Message);

        horizontalLayout_File = new QHBoxLayout();
        horizontalLayout_File->setObjectName("horizontalLayout_File");
        listFileList = new QListWidget(ChatClient);
        listFileList->setObjectName("listFileList");
        listFileList->setSelectionMode(QAbstractItemView::SingleSelection);

        horizontalLayout_File->addWidget(listFileList);

        verticalLayout_FileBtn = new QVBoxLayout();
        verticalLayout_FileBtn->setObjectName("verticalLayout_FileBtn");
        btnUploadFile = new QPushButton(ChatClient);
        btnUploadFile->setObjectName("btnUploadFile");
        btnUploadFile->setEnabled(false);

        verticalLayout_FileBtn->addWidget(btnUploadFile);

        btnGetFileList = new QPushButton(ChatClient);
        btnGetFileList->setObjectName("btnGetFileList");
        btnGetFileList->setEnabled(false);

        verticalLayout_FileBtn->addWidget(btnGetFileList);

        btnDownloadFile = new QPushButton(ChatClient);
        btnDownloadFile->setObjectName("btnDownloadFile");
        btnDownloadFile->setEnabled(false);

        verticalLayout_FileBtn->addWidget(btnDownloadFile);

        verticalSpacer = new QSpacerItem(20, 40, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout_FileBtn->addItem(verticalSpacer);


        horizontalLayout_File->addLayout(verticalLayout_FileBtn);


        verticalLayout->addLayout(horizontalLayout_File);

        labelStatus = new QLabel(ChatClient);
        labelStatus->setObjectName("labelStatus");

        verticalLayout->addWidget(labelStatus);


        retranslateUi(ChatClient);

        QMetaObject::connectSlotsByName(ChatClient);
    } // setupUi

    void retranslateUi(QWidget *ChatClient)
    {
        ChatClient->setWindowTitle(QCoreApplication::translate("ChatClient", "Qt\346\226\207\344\273\266\344\274\240\350\276\223\350\201\212\345\244\251\345\256\242\346\210\267\347\253\257", nullptr));
        txtMessageDisplay->setPlaceholderText(QCoreApplication::translate("ChatClient", "\350\201\212\345\244\251\350\256\260\345\275\225/\347\263\273\347\273\237\346\217\220\347\244\272\346\230\276\347\244\272\345\214\272\345\237\237...", nullptr));
        txtServerIP->setText(QCoreApplication::translate("ChatClient", "127.0.0.1", nullptr));
        txtServerIP->setPlaceholderText(QCoreApplication::translate("ChatClient", "\346\234\215\345\212\241\345\231\250IP", nullptr));
        txtServerPort->setText(QCoreApplication::translate("ChatClient", "8888", nullptr));
        txtServerPort->setPlaceholderText(QCoreApplication::translate("ChatClient", "\346\234\215\345\212\241\345\231\250\347\253\257\345\217\243", nullptr));
        btnConnect->setText(QCoreApplication::translate("ChatClient", "\350\277\236\346\216\245\346\234\215\345\212\241\345\231\250", nullptr));
        txtMessageInput->setPlaceholderText(QCoreApplication::translate("ChatClient", "\350\276\223\345\205\245\350\201\212\345\244\251\346\266\210\346\201\257...", nullptr));
        btnSendMessage->setText(QCoreApplication::translate("ChatClient", "\345\217\221\351\200\201\346\266\210\346\201\257", nullptr));
        btnUploadFile->setText(QCoreApplication::translate("ChatClient", "\344\270\212\344\274\240\346\226\207\344\273\266", nullptr));
        btnGetFileList->setText(QCoreApplication::translate("ChatClient", "\350\216\267\345\217\226\346\226\207\344\273\266\345\210\227\350\241\250", nullptr));
        btnDownloadFile->setText(QCoreApplication::translate("ChatClient", "\344\270\213\350\275\275\351\200\211\344\270\255\346\226\207\344\273\266", nullptr));
        labelStatus->setText(QCoreApplication::translate("ChatClient", "\347\212\266\346\200\201\357\274\232\346\234\252\350\277\236\346\216\245\346\234\215\345\212\241\345\231\250", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ChatClient: public Ui_ChatClient {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_CHATCLIENT_H
