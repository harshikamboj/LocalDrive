/********************************************************************************
** Form generated from reading UI file 'LoginWindow.ui'
**
** Created by: Qt User Interface Compiler version 6.8.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_LOGINWINDOW_H
#define UI_LOGINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_LoginWindow
{
public:
    QWidget *centralwidget;
    QStackedWidget *stackedWidget;
    QWidget *page1;
    QPushButton *helpButton;
    QLabel *label;
    QPushButton *loginButton;
    QLabel *label_6;
    QLabel *label_3;
    QFrame *frame;
    QLineEdit *NameLineEdit;
    QPushButton *forgotButton;
    QLabel *label_5;
    QLineEdit *usernameLineEdit;
    QLineEdit *passwordLineEdit;
    QPushButton *signupPageButton;
    QLabel *label_2;
    QLabel *label_31;
    QWidget *page3;
    QLabel *label_11;
    QPushButton *backButton;
    QLabel *label_13;
    QWidget *page2;
    QLabel *label_7;
    QLabel *label_8;
    QPushButton *backButton_2;
    QLabel *label_9;
    QLabel *label_10;
    QWidget *page4;
    QLabel *label_12;
    QPushButton *backButton_3;
    QLabel *label_14;
    QLineEdit *NameLineEdit_2;
    QPushButton *retrieveButton;
    QWidget *page5;
    QFrame *frame_3;
    QLineEdit *NameLineEdit_signup;
    QLabel *label_27;
    QLineEdit *usernameLineEdit_signup;
    QLineEdit *passwordLineEdit_signup;
    QPushButton *signupButton;
    QPushButton *backButton_7;
    QLabel *label_28;
    QLabel *label_29;
    QLabel *label_30;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *LoginWindow)
    {
        if (LoginWindow->objectName().isEmpty())
            LoginWindow->setObjectName("LoginWindow");
        LoginWindow->resize(1027, 690);
        QFont font;
        font.setFamilies({QString::fromUtf8(".AppleSystemUIFont")});
        LoginWindow->setFont(font);
        LoginWindow->setStyleSheet(QString::fromUtf8("QWidget {\n"
"    background-color: #2D2D2D;\n"
"}\n"
""));
        centralwidget = new QWidget(LoginWindow);
        centralwidget->setObjectName("centralwidget");
        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        stackedWidget->setGeometry(QRect(20, 10, 991, 621));
        page1 = new QWidget();
        page1->setObjectName("page1");
        helpButton = new QPushButton(page1);
        helpButton->setObjectName("helpButton");
        helpButton->setGeometry(QRect(689, 490, 51, 41));
        helpButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: white;\n"
"    color: #2D2D2D;\n"
"    border-radius: 17px; \n"
"	font-family: \"Century Gothic\", sans-serif;\n"
"	font-size: 20px;\n"
"}\n"
"\n"
"\n"
"\n"
"\n"
""));
        label = new QLabel(page1);
        label->setObjectName("label");
        label->setGeometry(QRect(370, 310, 71, 16));
        label->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background: transparent;\n"
"    color: gray;\n"
"	font-size: 11px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"}\n"
""));
        loginButton = new QPushButton(page1);
        loginButton->setObjectName("loginButton");
        loginButton->setGeometry(QRect(370, 460, 261, 32));
        loginButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #57B9FF;\n"
"    color: white;\n"
"    border-radius: 15px;\n"
"    font-family: \"Century Gothic\", sans-serif;\n"
"}\n"
""));
        label_6 = new QLabel(page1);
        label_6->setObjectName("label_6");
        label_6->setGeometry(QRect(420, 86, 151, 51));
        QFont font1;
        font1.setFamilies({QString::fromUtf8("Impact")});
        font1.setBold(true);
        label_6->setFont(font1);
        label_6->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background-color: none;\n"
"    color: white;\n"
"    border: 0px solid gray;\n"
"    border-radius: 10px;\n"
"    padding: 5px;\n"
"    font-size: 40px;\n"
"font-family: \"Impact\", sans-serif;\n"
"    font-weight: bold;\n"
"}"));
        label_3 = new QLabel(page1);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(370, 250, 71, 16));
        label_3->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background: transparent;\n"
"    color: gray;\n"
"	font-size: 11px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"}\n"
""));
        frame = new QFrame(page1);
        frame->setObjectName("frame");
        frame->setGeometry(QRect(330, 160, 341, 371));
        frame->setStyleSheet(QString::fromUtf8("QFrame {\n"
"    background-color: white; \n"
"    border: 0px solid lightgray; \n"
"    border-radius: 50px; \n"
"    padding: 10px; \n"
"}\n"
""));
        frame->setFrameShape(QFrame::Shape::StyledPanel);
        frame->setFrameShadow(QFrame::Shadow::Raised);
        NameLineEdit = new QLineEdit(frame);
        NameLineEdit->setObjectName("NameLineEdit");
        NameLineEdit->setGeometry(QRect(40, 110, 261, 31));
        NameLineEdit->setStyleSheet(QString::fromUtf8("QLineEdit {\n"
"background-color: white; \n"
"color: black; \n"
"border: 2px solid lightgray;\n"
"border-radius: 15px; \n"
"padding: 5px;\n"
"\n"
"}\n"
"\n"
"\n"
"\n"
""));
        forgotButton = new QPushButton(frame);
        forgotButton->setObjectName("forgotButton");
        forgotButton->setGeometry(QRect(193, 264, 121, 32));
        forgotButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: none; \n"
"    color: grey; \n"
"	font-size: 10px;\n"
"    border-radius: 15px; \n"
" font-family: \"Century Gothic\", sans-serif;\n"
"\n"
"}\n"
""));
        label_5 = new QLabel(frame);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(100, 30, 151, 51));
        label_5->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background-color: none;\n"
"    color:  #2D2D2D;\n"
"    border: 0px solid gray;\n"
"    border-radius: 10px;\n"
"    padding: 5px;\n"
"    font-size: 25px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"    font-weight: bold;\n"
"}\n"
""));
        usernameLineEdit = new QLineEdit(frame);
        usernameLineEdit->setObjectName("usernameLineEdit");
        usernameLineEdit->setGeometry(QRect(40, 170, 261, 31));
        usernameLineEdit->setStyleSheet(QString::fromUtf8("QLineEdit {\n"
"background-color: white; \n"
"color: black; \n"
"border: 2px solid lightgray;\n"
"border-radius: 15px; \n"
"padding: 5px;\n"
"}\n"
"\n"
""));
        passwordLineEdit = new QLineEdit(frame);
        passwordLineEdit->setObjectName("passwordLineEdit");
        passwordLineEdit->setGeometry(QRect(40, 230, 261, 31));
        passwordLineEdit->setStyleSheet(QString::fromUtf8("QLineEdit {\n"
"background-color: white; \n"
"color: black; \n"
"border: 2px solid lightgray;\n"
"border-radius: 15px; \n"
"padding: 5px;\n"
"}\n"
"\n"
""));
        passwordLineEdit->setEchoMode(QLineEdit::EchoMode::Password);
        signupPageButton = new QPushButton(frame);
        signupPageButton->setObjectName("signupPageButton");
        signupPageButton->setGeometry(QRect(90, 330, 161, 32));
        signupPageButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: white;\n"
"    color: #57B9FF;\n"
"    border-radius: 15px;\n"
"    font-family: \"Century Gothic\", sans-serif;\n"
"}\n"
""));
        label_2 = new QLabel(page1);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(370, 370, 60, 16));
        label_2->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background: transparent;\n"
"    color: gray;\n"
"	font-size: 11px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"}\n"
""));
        label_31 = new QLabel(page1);
        label_31->setObjectName("label_31");
        label_31->setGeometry(QRect(420, 90, 151, 51));
        label_31->setFont(font1);
        label_31->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background-color: none;\n"
"    color: #57B9FF;;\n"
"    border: 0px solid gray;\n"
"    border-radius: 10px;\n"
"    padding: 5px;\n"
"    font-size: 40px;\n"
"font-family: \"Impact\", sans-serif;\n"
"    font-weight: bold;\n"
"}"));
        stackedWidget->addWidget(page1);
        label_31->raise();
        frame->raise();
        helpButton->raise();
        label->raise();
        loginButton->raise();
        label_6->raise();
        label_3->raise();
        label_2->raise();
        page3 = new QWidget();
        page3->setObjectName("page3");
        label_11 = new QLabel(page3);
        label_11->setObjectName("label_11");
        label_11->setGeometry(QRect(380, 220, 261, 51));
        label_11->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background-color: none;\n"
"    color:  white;\n"
"    border: 0px solid gray;\n"
"    border-radius: 10px;\n"
"    padding: 5px;\n"
"    font-size: 25px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"    font-weight: bold;\n"
"}\n"
""));
        backButton = new QPushButton(page3);
        backButton->setObjectName("backButton");
        backButton->setGeometry(QRect(420, 370, 151, 41));
        backButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: white;\n"
"    color: #2D2D2D;\n"
"    border-radius: 17px; \n"
"	font-family: \"Century Gothic\", sans-serif;\n"
"	font-size: 15px;\n"
"}\n"
"\n"
"\n"
"\n"
"\n"
""));
        label_13 = new QLabel(page3);
        label_13->setObjectName("label_13");
        label_13->setGeometry(QRect(392, 270, 261, 51));
        label_13->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background-color: none;\n"
"    color:  white;\n"
"    border: 0px solid gray;\n"
"    border-radius: 10px;\n"
"    padding: 5px;\n"
"    font-size: 15px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"    font-weight: bold;\n"
"}\n"
""));
        stackedWidget->addWidget(page3);
        page2 = new QWidget();
        page2->setObjectName("page2");
        label_7 = new QLabel(page2);
        label_7->setObjectName("label_7");
        label_7->setGeometry(QRect(420, 110, 151, 51));
        label_7->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background-color: none;\n"
"    color:  white;\n"
"    border: 0px solid gray;\n"
"    border-radius: 10px;\n"
"    padding: 5px;\n"
"    font-size: 25px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"    font-weight: bold;\n"
"}\n"
""));
        label_8 = new QLabel(page2);
        label_8->setObjectName("label_8");
        label_8->setGeometry(QRect(220, 130, 731, 131));
        label_8->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background-color: none;\n"
"    color:  white;\n"
"    border: 0px solid gray;\n"
"    border-radius: 10px;\n"
"    padding: 5px;\n"
"    font-size: 15px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"    font-weight: bold;\n"
"}\n"
""));
        backButton_2 = new QPushButton(page2);
        backButton_2->setObjectName("backButton_2");
        backButton_2->setGeometry(QRect(440, 380, 121, 41));
        backButton_2->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: white;\n"
"    color: #2D2D2D;\n"
"    border-radius: 17px; \n"
"	font-family: \"Century Gothic\", sans-serif;\n"
"	font-size: 15px;\n"
"}\n"
"\n"
"\n"
"\n"
"\n"
""));
        label_9 = new QLabel(page2);
        label_9->setObjectName("label_9");
        label_9->setGeometry(QRect(230, 160, 581, 131));
        label_9->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background-color: none;\n"
"    color:  white;\n"
"    border: 0px solid gray;\n"
"    border-radius: 10px;\n"
"    padding: 5px;\n"
"    font-size: 15px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"    font-weight: bold;\n"
"}\n"
""));
        label_10 = new QLabel(page2);
        label_10->setObjectName("label_10");
        label_10->setGeometry(QRect(398, 190, 581, 131));
        label_10->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background-color: none;\n"
"    color:  white;\n"
"    border: 0px solid gray;\n"
"    border-radius: 10px;\n"
"    padding: 5px;\n"
"    font-size: 15px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"    font-weight: bold;\n"
"}\n"
""));
        stackedWidget->addWidget(page2);
        page4 = new QWidget();
        page4->setObjectName("page4");
        label_12 = new QLabel(page4);
        label_12->setObjectName("label_12");
        label_12->setGeometry(QRect(390, 180, 261, 51));
        label_12->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background-color: none;\n"
"    color:  white;\n"
"    border: 0px solid gray;\n"
"    border-radius: 10px;\n"
"    padding: 5px;\n"
"    font-size: 25px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"    font-weight: bold;\n"
"}\n"
""));
        backButton_3 = new QPushButton(page4);
        backButton_3->setObjectName("backButton_3");
        backButton_3->setGeometry(QRect(340, 380, 151, 41));
        backButton_3->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: white;\n"
"    color: #2D2D2D;\n"
"    border-radius: 17px; \n"
"	font-family: \"Century Gothic\", sans-serif;\n"
"	font-size: 15px;\n"
"}\n"
"\n"
"\n"
"\n"
"\n"
""));
        label_14 = new QLabel(page4);
        label_14->setObjectName("label_14");
        label_14->setGeometry(QRect(300, 250, 431, 51));
        label_14->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background-color: none;\n"
"    color:  white;\n"
"    border: 0px solid gray;\n"
"    border-radius: 10px;\n"
"    padding: 5px;\n"
"    font-size: 15px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"    font-weight: bold;\n"
"}\n"
""));
        NameLineEdit_2 = new QLineEdit(page4);
        NameLineEdit_2->setObjectName("NameLineEdit_2");
        NameLineEdit_2->setGeometry(QRect(370, 310, 261, 31));
        NameLineEdit_2->setStyleSheet(QString::fromUtf8("QLineEdit {\n"
"background-color: white; \n"
"color: black; \n"
"border: 2px solid lightgray;\n"
"border-radius: 15px; \n"
"padding: 5px;\n"
"\n"
"}\n"
"\n"
"\n"
"\n"
""));
        retrieveButton = new QPushButton(page4);
        retrieveButton->setObjectName("retrieveButton");
        retrieveButton->setGeometry(QRect(510, 380, 151, 41));
        retrieveButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: white;\n"
"    color: #2D2D2D;\n"
"    border-radius: 17px; \n"
"	font-family: \"Century Gothic\", sans-serif;\n"
"	font-size: 15px;\n"
"}\n"
"\n"
"\n"
"\n"
"\n"
""));
        stackedWidget->addWidget(page4);
        page5 = new QWidget();
        page5->setObjectName("page5");
        frame_3 = new QFrame(page5);
        frame_3->setObjectName("frame_3");
        frame_3->setGeometry(QRect(350, 190, 341, 351));
        frame_3->setStyleSheet(QString::fromUtf8("QFrame {\n"
"    background-color: white; \n"
"    border: 0px solid lightgray; \n"
"    border-radius: 50px; \n"
"    padding: 10px; \n"
"}\n"
""));
        frame_3->setFrameShape(QFrame::Shape::StyledPanel);
        frame_3->setFrameShadow(QFrame::Shadow::Raised);
        NameLineEdit_signup = new QLineEdit(frame_3);
        NameLineEdit_signup->setObjectName("NameLineEdit_signup");
        NameLineEdit_signup->setGeometry(QRect(40, 110, 261, 31));
        NameLineEdit_signup->setStyleSheet(QString::fromUtf8("QLineEdit {\n"
"background-color: white; \n"
"color: black; \n"
"border: 2px solid lightgray;\n"
"border-radius: 15px; \n"
"padding: 5px;\n"
"\n"
"}\n"
"\n"
"\n"
"\n"
""));
        label_27 = new QLabel(frame_3);
        label_27->setObjectName("label_27");
        label_27->setGeometry(QRect(110, 20, 151, 51));
        label_27->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background-color: none;\n"
"    color:  #2D2D2D;\n"
"    border: 0px solid gray;\n"
"    border-radius: 10px;\n"
"    padding: 5px;\n"
"    font-size: 25px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
" \n"
"}\n"
""));
        usernameLineEdit_signup = new QLineEdit(frame_3);
        usernameLineEdit_signup->setObjectName("usernameLineEdit_signup");
        usernameLineEdit_signup->setGeometry(QRect(40, 170, 261, 31));
        usernameLineEdit_signup->setStyleSheet(QString::fromUtf8("QLineEdit {\n"
"background-color: white; \n"
"color: black; \n"
"border: 2px solid lightgray;\n"
"border-radius: 15px; \n"
"padding: 5px;\n"
"}\n"
"\n"
""));
        passwordLineEdit_signup = new QLineEdit(frame_3);
        passwordLineEdit_signup->setObjectName("passwordLineEdit_signup");
        passwordLineEdit_signup->setGeometry(QRect(40, 230, 261, 31));
        passwordLineEdit_signup->setStyleSheet(QString::fromUtf8("QLineEdit {\n"
"background-color: white; \n"
"color: black; \n"
"border: 2px solid lightgray;\n"
"border-radius: 15px; \n"
"padding: 5px;\n"
"}\n"
"\n"
""));
        passwordLineEdit_signup->setEchoMode(QLineEdit::EchoMode::Password);
        signupButton = new QPushButton(frame_3);
        signupButton->setObjectName("signupButton");
        signupButton->setGeometry(QRect(40, 280, 261, 32));
        signupButton->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: #57B9FF;\n"
"    color: white;\n"
"    border-radius: 15px;\n"
"    font-family: \"Century Gothic\", sans-serif;\n"
"}\n"
""));
        backButton_7 = new QPushButton(frame_3);
        backButton_7->setObjectName("backButton_7");
        backButton_7->setGeometry(QRect(98, 320, 151, 31));
        backButton_7->setStyleSheet(QString::fromUtf8("QPushButton {\n"
"    background-color: white;\n"
"    color: grey;\n"
"    border-radius: 17px; \n"
"	font-family: \"Century Gothic\", sans-serif;\n"
"	font-size: 10px;\n"
"}\n"
"\n"
"\n"
"\n"
"\n"
""));
        label_28 = new QLabel(page5);
        label_28->setObjectName("label_28");
        label_28->setGeometry(QRect(390, 280, 71, 16));
        label_28->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background: transparent;\n"
"    color: gray;\n"
"	font-size: 11px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"}\n"
""));
        label_29 = new QLabel(page5);
        label_29->setObjectName("label_29");
        label_29->setGeometry(QRect(390, 340, 71, 16));
        label_29->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background: transparent;\n"
"    color: gray;\n"
"	font-size: 11px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"}\n"
""));
        label_30 = new QLabel(page5);
        label_30->setObjectName("label_30");
        label_30->setGeometry(QRect(390, 400, 50, 10));
        label_30->setStyleSheet(QString::fromUtf8("QLabel {\n"
"    background: transparent;\n"
"    color: gray;\n"
"	font-size: 11px;\n"
" font-family: \"Century Gothic\", sans-serif;\n"
"}\n"
""));
        stackedWidget->addWidget(page5);
        LoginWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(LoginWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1027, 24));
        LoginWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(LoginWindow);
        statusbar->setObjectName("statusbar");
        LoginWindow->setStatusBar(statusbar);

        retranslateUi(LoginWindow);

        stackedWidget->setCurrentIndex(0);


        QMetaObject::connectSlotsByName(LoginWindow);
    } // setupUi

    void retranslateUi(QMainWindow *LoginWindow)
    {
        LoginWindow->setWindowTitle(QCoreApplication::translate("LoginWindow", "MainWindow", nullptr));
        helpButton->setText(QCoreApplication::translate("LoginWindow", "?", nullptr));
        label->setText(QCoreApplication::translate("LoginWindow", "Username", nullptr));
        loginButton->setText(QCoreApplication::translate("LoginWindow", "Log In", nullptr));
        label_6->setText(QCoreApplication::translate("LoginWindow", "NAS APP", nullptr));
        label_3->setText(QCoreApplication::translate("LoginWindow", "Name", nullptr));
        forgotButton->setText(QCoreApplication::translate("LoginWindow", "Forgot Password", nullptr));
        label_5->setText(QCoreApplication::translate("LoginWindow", "Welcome", nullptr));
        signupPageButton->setText(QCoreApplication::translate("LoginWindow", "Sign Up", nullptr));
        label_2->setText(QCoreApplication::translate("LoginWindow", "Password", nullptr));
        label_31->setText(QCoreApplication::translate("LoginWindow", "NAS APP", nullptr));
        label_11->setText(QCoreApplication::translate("LoginWindow", "Log in Successful", nullptr));
        backButton->setText(QCoreApplication::translate("LoginWindow", "Back to Log In", nullptr));
        label_13->setText(QCoreApplication::translate("LoginWindow", "<connect to home page>", nullptr));
        label_7->setText(QCoreApplication::translate("LoginWindow", "Help page", nullptr));
        label_8->setText(QCoreApplication::translate("LoginWindow", "This project creates a local file storage system using a Raspberry Pi with a", nullptr));
        backButton_2->setText(QCoreApplication::translate("LoginWindow", "Back", nullptr));
        label_9->setText(QCoreApplication::translate("LoginWindow", "desktop app for uploading, downloading, and managing files securely.", nullptr));
        label_10->setText(QCoreApplication::translate("LoginWindow", "<insert more instructions>", nullptr));
        label_12->setText(QCoreApplication::translate("LoginWindow", "Forgot Password", nullptr));
        backButton_3->setText(QCoreApplication::translate("LoginWindow", "Back to Log In", nullptr));
        label_14->setText(QCoreApplication::translate("LoginWindow", "Enter your username and we will retrieve your password:", nullptr));
        retrieveButton->setText(QCoreApplication::translate("LoginWindow", "Retrieve Password", nullptr));
        label_27->setText(QCoreApplication::translate("LoginWindow", "Sign Up", nullptr));
        signupButton->setText(QCoreApplication::translate("LoginWindow", "Sign Up", nullptr));
        backButton_7->setText(QCoreApplication::translate("LoginWindow", "Back to Log In", nullptr));
        label_28->setText(QCoreApplication::translate("LoginWindow", "Name", nullptr));
        label_29->setText(QCoreApplication::translate("LoginWindow", "Username", nullptr));
        label_30->setText(QCoreApplication::translate("LoginWindow", "Password", nullptr));
    } // retranslateUi

};

namespace Ui {
    class LoginWindow: public Ui_LoginWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_LOGINWINDOW_H
