/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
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
#include <QtWidgets/QSpinBox>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QLabel *dateTime;
    QLabel *seatNumberLabel;
    QSpinBox *seatInput;
    QLabel *ballotFileLabel;
    QLineEdit *ballotFileInput;
    QListView *ballotFileList;
    QPushButton *pluralityButton;
    QPushButton *stvVotingButton;
    QCheckBox *shuffleEnabled;
    QPushButton *addBallotButton;
    QPushButton *removeBallotButton;

    void setupUi(QWidget *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(428, 331);
        dateTime = new QLabel(MainWindow);
        dateTime->setObjectName("dateTime");
        dateTime->setGeometry(QRect(10, 10, 71, 16));
        seatNumberLabel = new QLabel(MainWindow);
        seatNumberLabel->setObjectName("seatNumberLabel");
        seatNumberLabel->setGeometry(QRect(10, 30, 81, 16));
        seatInput = new QSpinBox(MainWindow);
        seatInput->setObjectName("seatInput");
        seatInput->setGeometry(QRect(90, 30, 51, 24));
        ballotFileLabel = new QLabel(MainWindow);
        ballotFileLabel->setObjectName("ballotFileLabel");
        ballotFileLabel->setGeometry(QRect(160, 30, 71, 16));
        ballotFileInput = new QLineEdit(MainWindow);
        ballotFileInput->setObjectName("ballotFileInput");
        ballotFileInput->setGeometry(QRect(240, 30, 141, 22));
        ballotFileList = new QListView(MainWindow);
        ballotFileList->setObjectName("ballotFileList");
        ballotFileList->setGeometry(QRect(160, 60, 221, 161));
        pluralityButton = new QPushButton(MainWindow);
        pluralityButton->setObjectName("pluralityButton");
        pluralityButton->setGeometry(QRect(50, 260, 101, 24));
        stvVotingButton = new QPushButton(MainWindow);
        stvVotingButton->setObjectName("stvVotingButton");
        stvVotingButton->setGeometry(QRect(190, 260, 101, 24));
        shuffleEnabled = new QCheckBox(MainWindow);
        shuffleEnabled->setObjectName("shuffleEnabled");
        shuffleEnabled->setGeometry(QRect(190, 290, 111, 20));
        addBallotButton = new QPushButton(MainWindow);
        addBallotButton->setObjectName("addBallotButton");
        addBallotButton->setGeometry(QRect(390, 30, 31, 24));
        removeBallotButton = new QPushButton(MainWindow);
        removeBallotButton->setObjectName("removeBallotButton");
        removeBallotButton->setGeometry(QRect(390, 200, 31, 24));

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QWidget *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        dateTime->setText(QCoreApplication::translate("MainWindow", "DateTime", nullptr));
        seatNumberLabel->setText(QCoreApplication::translate("MainWindow", "Seat Number:", nullptr));
        ballotFileLabel->setText(QCoreApplication::translate("MainWindow", "Ballot File(s):", nullptr));
        pluralityButton->setText(QCoreApplication::translate("MainWindow", "Plurality Voting", nullptr));
        stvVotingButton->setText(QCoreApplication::translate("MainWindow", "STV Voting", nullptr));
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
