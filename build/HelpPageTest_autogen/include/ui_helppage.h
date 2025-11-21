/********************************************************************************
** Form generated from reading UI file 'helppage.ui'
**
** Created by: Qt User Interface Compiler version 6.4.2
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
        helpText->setHtml(QCoreApplication::translate("HelpPage", "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.0//EN\" \"http://www.w3.org/TR/REC-html40/strict.dtd\">\n"
"<html><head><meta name=\"qrichtext\" content=\"1\" /><meta charset=\"utf-8\" /><style type=\"text/css\">\n"
"p, li { white-space: pre-wrap; }\n"
"hr { height: 1px; border-width: 0; }\n"
"li.unchecked::marker { content: \"\\2610\"; }\n"
"li.checked::marker { content: \"\\2612\"; }\n"
"</style></head><body style=\" font-family:'Segoe UI'; font-size:9pt; font-weight:400; font-style:normal;\">\n"
"<p style=\" margin-top:0px; margin-bottom:0px; margin-left:0px; margin-right:0px; -qt-block-indent:0; text-indent:0px;\"><span style=\" font-family:'gg sans','Noto Sans','Helvetica Neue','Helvetica','Arial','sans-serif'; font-size:16px; color:#000000;\">Seat Number. This drop-down menu is used to select the number of seats candidates are competing for. Ballot File(s): Before entering anything in this text box, ensure that all files containing ballots are in the same directory as the executable binary used to run this pr"
                        "ogram. For each file containing ballots to be inputted, in the text box to the right of &quot;Ballot File(s):&quot;, type the full name of each file containing ballots to be counted for this election. Ensure that this ends with &quot;.csv&quot;! (For example, a ballot file in the correct csv format with the name &quot;BALLOTS&quot; would be entered as &quot;BALLOTS.csv&quot;). Once you have inputted an individual ballot file name, press the &quot;+&quot; icon to the right of the text box to submit it. Then, repeat this process (writing the name of the next ballot file and then pressing &quot;+&quot; again) until all ballot files are listed in the display below this text box. Plurality and STV Voting: To run an election, select &quot;Plurality Voting&quot; or &quot;STV Voting&quot; to run the corresponding election. To shuffle the ballots for STV, ensure the &quot;Shuffle Enabled&quot; checkbox is enabled (checked) before clicking &quot;STV Voting&quot; to run the election. If &quot;Shuffle Enabled&quot; is not"
                        " checked, then the ballots will not be shuffled.</span></p></body></html>", nullptr));
    } // retranslateUi

};

namespace Ui {
    class HelpPage: public Ui_HelpPage {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_HELPPAGE_H
