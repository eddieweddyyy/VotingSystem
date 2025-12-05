/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QCheckBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListView>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QLabel *ballotFileLabel;
    QLineEdit *ballotFileInput;
    QListView *ballotFileList;
    QPushButton *beginVotingButton;
    QCheckBox *shuffleEnabled;
    QPushButton *addBallotButton;
    QPushButton *removeBallotButton;

    void setupUi(QWidget *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(434, 347);
        ballotFileLabel = new QLabel(MainWindow);
        ballotFileLabel->setObjectName("ballotFileLabel");
        ballotFileLabel->setGeometry(QRect(60, 30, 71, 16));
        ballotFileInput = new QLineEdit(MainWindow);
        ballotFileInput->setObjectName("ballotFileInput");
        ballotFileInput->setGeometry(QRect(130, 30, 141, 22));
        ballotFileList = new QListView(MainWindow);
        ballotFileList->setObjectName("ballotFileList");
        ballotFileList->setGeometry(QRect(60, 60, 211, 161));
        beginVotingButton = new QPushButton(MainWindow);
        beginVotingButton->setObjectName("beginVotingButton");
        beginVotingButton->setGeometry(QRect(300, 260, 101, 24));
        shuffleEnabled = new QCheckBox(MainWindow);
        shuffleEnabled->setObjectName("shuffleEnabled");
        shuffleEnabled->setGeometry(QRect(300, 290, 111, 20));
        addBallotButton = new QPushButton(MainWindow);
        addBallotButton->setObjectName("addBallotButton");
        addBallotButton->setGeometry(QRect(280, 30, 31, 24));
        removeBallotButton = new QPushButton(MainWindow);
        removeBallotButton->setObjectName("removeBallotButton");
        removeBallotButton->setGeometry(QRect(280, 200, 31, 24));

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QWidget *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        ballotFileLabel->setText(QCoreApplication::translate("MainWindow", "Ballot File(s):", nullptr));
        beginVotingButton->setText(QCoreApplication::translate("MainWindow", "Begin Voting", nullptr));
        shuffleEnabled->setText(QCoreApplication::translate("MainWindow", "Shuffle Enabled", nullptr));
        addBallotButton->setText(QCoreApplication::translate("MainWindow", "+", nullptr));
        removeBallotButton->setText(QCoreApplication::translate("MainWindow", "-", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
