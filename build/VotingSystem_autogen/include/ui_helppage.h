/********************************************************************************
** Form generated from reading UI file 'helppage.ui'
**
** Created by: Qt User Interface Compiler version 6.9.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_HELPPAGE_H
#define UI_HELPPAGE_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QTextBrowser>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_HelpPage
{
public:
    QPushButton *returnButton;
    QTextBrowser *helpText;

    void setupUi(QWidget *HelpPage)
    {
        if (HelpPage->objectName().isEmpty())
            HelpPage->setObjectName("HelpPage");
        HelpPage->resize(400, 331);
        returnButton = new QPushButton(HelpPage);
        returnButton->setObjectName("returnButton");
        returnButton->setGeometry(QRect(310, 270, 71, 21));
        helpText = new QTextBrowser(HelpPage);
        helpText->setObjectName("helpText");
        helpText->setGeometry(QRect(10, 20, 371, 241));

        retranslateUi(HelpPage);

        QMetaObject::connectSlotsByName(HelpPage);
    } // setupUi

    void retranslateUi(QWidget *HelpPage)
    {
        HelpPage->setWindowTitle(QCoreApplication::translate("HelpPage", "HelpPage", nullptr));
        returnButton->setText(QCoreApplication::translate("HelpPage", "Return", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HelpPage: public Ui_HelpPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HELPPAGE_H
