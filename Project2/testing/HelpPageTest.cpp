#include <QtTest/QtTest>
#include <QSignalSpy>
#include <QPushButton>
#include <QTextBrowser>
#include "../src/HelpPage.h"

class HelpPageTest : public QObject
{
    Q_OBJECT

private slots:
    void init();
    void cleanup();
    
    /**
     * @brief Tests that the text is what it is supposed to be
     */
    void testHelpTextContent();
    /**
     * @brief Tests that the return button emits the signal correctly
     */
    void testReturnButtonEmitsSignal();

private:
    HelpPage *helpPage;
};

void HelpPageTest::init()
{
    helpPage = new HelpPage();
    helpPage->show();
    QTest::qWaitForWindowExposed(helpPage);
}

void HelpPageTest::cleanup()
{
    delete helpPage;
    helpPage = nullptr;
}


void HelpPageTest::testHelpTextContent()
{
    QTextBrowser *helpText = helpPage->findChild<QTextBrowser*>("helpText");
    QVERIFY(helpText != nullptr);
    
    QString actualText = helpText->toPlainText();
    
    QString expectedText = "Seat Number. This drop-down menu is used to select the number of seats candidates are competing for. Ballot File(s): Before entering anything in this text box, ensure that all files containing ballots are in the same directory as the executable binary used to run this program. For each file containing ballots to be inputted, in the text box to the right of \"Ballot File(s):\", type the full name of each file containing ballots to be counted for this election. Ensure that this ends with \".csv\"! (For example, a ballot file in the correct csv format with the name \"BALLOTS\" would be entered as \"BALLOTS.csv\"). Once you have inputted an individual ballot file name, press the \"+\" icon to the right of the text box to submit it. Then, repeat this process (writing the name of the next ballot file and then pressing \"+\" again) until all ballot files are listed in the display below this text box. Plurality and STV Voting: To run an election, select \"Plurality Voting\" or \"STV Voting\" to run the corresponding election. To shuffle the ballots for STV, ensure the \"Shuffle Enabled\" checkbox is enabled (checked) before clicking \"STV Voting\" to run the election. If \"Shuffle Enabled\" is not checked, then the ballots will not be shuffled.";
        
    QVERIFY(!actualText.isEmpty());
    
    QCOMPARE(actualText, expectedText);
    
    qDebug() << "Help text content is correct";
    qDebug() << "Help text:" << actualText;
}


void HelpPageTest::testReturnButtonEmitsSignal()
{
    QSignalSpy spy(helpPage, &HelpPage::returnToPage);
    
    QPushButton *returnButton = helpPage->findChild<QPushButton*>("returnButton");
    QVERIFY(returnButton != nullptr);
    
    QTest::mouseClick(returnButton, Qt::LeftButton);
    
    QCOMPARE(spy.count(), 1);
    
    qDebug() << "Return button emits returnToPage signal";
}

QTEST_MAIN(HelpPageTest)
#include "HelpPageTest.moc"