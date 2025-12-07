/********************************************************************************
** Form generated from reading UI file 'resultspage.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_RESULTSPAGE_H
#define UI_RESULTSPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_ResultsPage
{
public:
    QTextBrowser *resultsText;
    QLabel *resultsLabel;
    QPushButton *returnButton;
    QPushButton *quitButton;

    void setupUi(QWidget *ResultsPage)
    {
        if (ResultsPage->objectName().isEmpty())
            ResultsPage->setObjectName("ResultsPage");
        ResultsPage->resize(400, 300);
        resultsText = new QTextBrowser(ResultsPage);
        resultsText->setObjectName("resultsText");
        resultsText->setGeometry(QRect(10, 40, 371, 221));
        resultsLabel = new QLabel(ResultsPage);
        resultsLabel->setObjectName("resultsLabel");
        resultsLabel->setGeometry(QRect(10, 10, 49, 16));
        returnButton = new QPushButton(ResultsPage);
        returnButton->setObjectName("returnButton");
        returnButton->setGeometry(QRect(210, 270, 79, 24));
        quitButton = new QPushButton(ResultsPage);
        quitButton->setObjectName("quitButton");
        quitButton->setGeometry(QRect(310, 270, 79, 24));

        retranslateUi(ResultsPage);

        QMetaObject::connectSlotsByName(ResultsPage);
    } // setupUi

    void retranslateUi(QWidget *ResultsPage)
    {
        ResultsPage->setWindowTitle(QCoreApplication::translate("ResultsPage", "ResultsPage", nullptr));
        resultsLabel->setText(QCoreApplication::translate("ResultsPage", "Results:", nullptr));
        returnButton->setText(QCoreApplication::translate("ResultsPage", "Vote Again", nullptr));
        quitButton->setText(QCoreApplication::translate("ResultsPage", "Quit", nullptr));
    } // retranslateUi

};

namespace Ui {
    class ResultsPage: public Ui_ResultsPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_RESULTSPAGE_H
