/********************************************************************************
** Form generated from reading UI file 'votingpage.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_VOTINGPAGE_H
#define UI_VOTINGPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_VotingPage
{
public:
    QLabel *runningVoteLabel;

    void setupUi(QWidget *VotingPage)
    {
        if (VotingPage->objectName().isEmpty())
            VotingPage->setObjectName("VotingPage");
        VotingPage->resize(400, 300);
        runningVoteLabel = new QLabel(VotingPage);
        runningVoteLabel->setObjectName("runningVoteLabel");
        runningVoteLabel->setGeometry(QRect(40, 100, 321, 51));
        QFont font;
        font.setPointSize(20);
        runningVoteLabel->setFont(font);

        retranslateUi(VotingPage);

        QMetaObject::connectSlotsByName(VotingPage);
    } // setupUi

    void retranslateUi(QWidget *VotingPage)
    {
        VotingPage->setWindowTitle(QCoreApplication::translate("VotingPage", "VotingPage", nullptr));
        runningVoteLabel->setText(QCoreApplication::translate("VotingPage", "Running Voting Algorithm", nullptr));
    } // retranslateUi

};

namespace Ui {
    class VotingPage: public Ui_VotingPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_VOTINGPAGE_H
