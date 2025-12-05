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
    QString expectedText = (QString)"Main Window:\nBallot File(s): Input relative path to Ballot file. The ballot file must include:\n\tVoting Algorithm (STV, PV, or MV)\n\tNumber of Seats\n\tCandidates ([Name, Party])\n\tBallots (at least 1)\nThe \"+\" button is to add the ballot file inputted (if the given file is not a valid csv file it will not input).\nIf you want to remove a ballot file from the list, select the ballot file in the list and click the \"-\" button.\nOnce all of the wanted ballot files have been inputted, select Begin Voting to begin voting.\n\nVotingPage:\nIs open when the voting algorithm is running.\n\nResultsPage:\nShows the results of the given voting algorithm. It lists the:\n\tElection type\n\tCandidates in election\n\tWinning candidates\n\tEliminated candidates\n\tStatistics on the election\nAble to Vote Again to return to the main page and run another election.\nAble to Quit to close the application";
        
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
