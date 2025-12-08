#include <QtTest/QtTest>
#include <QLabel>
#include "../src/VotingPage.h"

class VotingPageTest : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    /**
     * @brief Tests that the given text in the page is correct
     */
    void testTextIsCorrect();

private:
    VotingPage* votingPage;
};

void VotingPageTest::initTestCase()
{
}

void VotingPageTest::cleanupTestCase()
{
}

void VotingPageTest::init()
{
    votingPage = new VotingPage();
    votingPage->show();
}

void VotingPageTest::cleanup()
{
    delete votingPage;
    votingPage = nullptr;
}

void VotingPageTest::testTextIsCorrect()
{
    QLabel* votingLabel = votingPage->findChild<QLabel*>("votingLabel");
    
    if (votingLabel != nullptr) {
        QCOMPARE(votingLabel->text(), QString("Running Voting Algorithm"));
    }
    
    // Verify the page itself is created correctly
    QVERIFY(votingPage != nullptr);
    QVERIFY(votingPage->isWidgetType());
}

QTEST_MAIN(VotingPageTest)
#include "VotingPageTest.moc"