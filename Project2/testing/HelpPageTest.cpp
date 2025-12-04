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
    
    QString expectedText = "Main Window:"+
"Ballot File(s): Input relative path to Ballot file. The ballot file must include:"+
"	Voting Algorithm (STV, PV, or MV)"+
"	Number of Seats"+
"	Candidates ([Name, Party])"+
"	Ballots (at least 1)"+
"The \"+\" button is to add the ballot file inputted (if the given file is not a valid csv file it will not input)."+
"If you want to remove a ballot file from the list, select the ballot file in the list and click the \"-\" button."+
"Once all of the wanted ballot files have been inputted, select Begin Voting to begin voting.\n"+
"VotingPage:"+
"Is open when the voting algorithm is running.\n"+
"ResultsPage:"+
"Shows the results of the given voting algorithm. It lists the:"+
"	Election type"+
"	Candidates in election"+
"	Winning candidates"+
"	Eliminated candidates"+
"	Statistics on the election"+
"Able to Vote Again to return to the main page and run another election."+
"Able to Quit to close the application";
        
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