#include <QtTest/QtTest>
#include <QSignalSpy>
#include <QPushButton>
#include <QTextEdit>
#include "../src/ResultsPage.h"

class ResultsPageTest : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    /**
     * @brief Tests that the setResults sets the results to the given string
     */
    void testSetResultsSetsResultsText();
    /**
     * @brief Tests that pressing the "Vote Again" button sends the vote again signal
     */
    void testVoteAgainSendsVoteAgainSignal();
    /**
     * @brief Tests that pressing the "Quit" button sends the quit signal
     */
    void testQuitSendsQuitSignal();

private:
    ResultsPage* resultsPage;
};

void ResultsPageTest::initTestCase()
{
}

void ResultsPageTest::cleanupTestCase()
{
}

void ResultsPageTest::init()
{
    resultsPage = new ResultsPage();
    resultsPage->show();
}

void ResultsPageTest::cleanup()
{
    delete resultsPage;
    resultsPage = nullptr;
}

void ResultsPageTest::testSetResultsSetsResultsText()
{
    std::string testResults = "Election Results\n"
                              "Winner: Candidate A\n"
                              "Votes: 150\n"
                              "Runner-up: Candidate B\n"
                              "Votes: 120";
    
    resultsPage->setResults(testResults);
    
    QTextEdit* resultsText = resultsPage->findChild<QTextEdit*>("resultsText");
    QVERIFY(resultsText != nullptr);
    QCOMPARE(resultsText->toPlainText().toStdString(), testResults);
}

void ResultsPageTest::testVoteAgainSendsVoteAgainSignal()
{
    QSignalSpy spy(resultsPage, &ResultsPage::voteAgain);
    QPushButton* returnButton = resultsPage->findChild<QPushButton*>("returnButton");
    
    QVERIFY(returnButton != nullptr);
    returnButton->click();
    
    QCOMPARE(spy.count(), 1);
}

void ResultsPageTest::testQuitSendsQuitSignal()
{
    QSignalSpy spy(resultsPage, &ResultsPage::quit);
    QPushButton* quitButton = resultsPage->findChild<QPushButton*>("quitButton");
    
    QVERIFY(quitButton != nullptr);
    quitButton->click();
    
    QCOMPARE(spy.count(), 1);
}

QTEST_MAIN(ResultsPageTest)
#include "ResultsPageTest.moc"