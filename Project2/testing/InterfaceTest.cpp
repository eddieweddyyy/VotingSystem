#include <QtTest/QtTest>
#include <QSignalSpy>
#include <QStackedWidget>
#include <QPushButton>
#include <QTextEdit>
#include <QStackedWidget>
#include "../src/Interface.h"
#include <vector>
#include <algorithm>

//Test that initial page is mainwindow
//Test that pressing help page sets page to help page
//Test that return from help page returns the page to whatever it was before, regardless of what it was
//Test that it runs election when it receives begin voting from main window
//Test that before running election, it changes page to voting page
//Test that after running election, it changes page to results page
//Test that results page received what it was supposed to and was given the right string value (test for both stvvoting and plurality voting)
//Test that when it receives vote again signal, it returns to main page
//Test that when it receives quit signal, it quits application

class InterfaceTest : public QObject {
    Q_OBJECT
private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();

    /**
     * @brief Tests that the initial page is the Main Window
     */
    void testInitialPageIsMainWindow();
    /**
     * @brief Tests that pressing the help button opens the Help Page
     */
    void testPressingHelpPageSetsPageToHelpPage();
    /**
     * @brief Tests that, when intially opened from the Main Window, return button in Help Page will reopen Main Window
     */
    void testReturnFromHelpPageReturnsToMainWindow();
    /**
     * @brief Tests that, when intially opened from the Results Page, return button in Help Page will reopen Results Page
     */
    void testReturnFromHelpPageReturnsToResultsPage();
    /**
     * @brief Tests that, when intially opened from the Voting Page, return button in Help Page will reopen Voting Page
     */
    void testReturnFromHelpPageReturnsToVotingPage();
    /**
     * @brief Tests that when an election starts, the Voting Page will open
     */
    void testBeforeRunningElectionChangesToVotingPage();
    /**
     * @brief Tests that when an election finishes, the Results Page will open
     */
    void testAfterRunningElectionChangesToResultsPage();
    /**
     * @brief Tests that the Results Page will correctly recieve STV results
     */
    void testResultsPageReceivesSTVResults();
    /**
     * @brief Tests that the Results Page will correctly receive Plurality results
     */
    void testResultsPageReceivesPluralityResults();
    /**
     * @brief Tests that the Results Page will correctly receive Municipal results
     */
    void testResultsPageReceivesMVResults();
    /**
     * @brief Tests that when receives the vote again signal from Results Page, that Main Window opens
     */
    void testVoteAgainSignalReturnsToMainWindow();
    /**
     * @brief Tests that when receives the quit signal from Results Page, the application is told to quit
     */
    void testQuitSignalQuitsApplication();

private:
    Interface *interface;
};

void InterfaceTest::initTestCase()
{
}

void InterfaceTest::cleanupTestCase()
{
}

void InterfaceTest::init()
{
    interface = new Interface();
    interface->show();
    QCoreApplication::processEvents();
    QTest::qWait(100);
}

void InterfaceTest::cleanup()
{
    for (int i = 0; i < 10; i++) {
        QCoreApplication::processEvents();
        QTest::qWait(10);
    }
    
    // Reset to main window
    if (interface) {
        interface->goToMainWindow();
        QCoreApplication::processEvents();
    }
    
    // Wait for any async operations to complete
    QTest::qWait(200);  // Longer wait to ensure timers complete
    delete interface;
    interface = nullptr;
}

void InterfaceTest::testInitialPageIsMainWindow()
{
    // Test that initial page is mainwindow
    QStackedWidget* stackedWidget = interface->findChild<QStackedWidget*>("stackedWidget");
    QVERIFY(stackedWidget != nullptr);
    QCOMPARE(stackedWidget->currentIndex(), 0);
    QVERIFY(qobject_cast<MainWindow*>(stackedWidget->currentWidget()) != nullptr);
}

void InterfaceTest::testPressingHelpPageSetsPageToHelpPage()
{
    // Test that pressing help page sets page to help page
    QStackedWidget* stackedWidget = interface->findChild<QStackedWidget*>("stackedWidget");
    QPushButton* helpButton = interface->findChild<QPushButton*>("helpButton");
    QSignalSpy spyHelp(interface, &Interface::accessHelp);
    QVERIFY(helpButton != nullptr);
    QCOMPARE(stackedWidget->currentIndex(), 0); // Start at main window
    
    helpButton->click();
    QVERIFY(QTest::qWaitFor([&spyHelp]() { return spyHelp.count() > 0; }, 1000));

    QCOMPARE(stackedWidget->currentIndex(), 3); // Help page index
    QVERIFY(qobject_cast<HelpPage*>(stackedWidget->currentWidget()) != nullptr);
}

void InterfaceTest::testReturnFromHelpPageReturnsToMainWindow()
{
    // Test that when Interface receives returnToPage signal from HelpPage,
    // it returns to the page it was on before (main window in this case)
    QStackedWidget* stackedWidget = interface->findChild<QStackedWidget*>("stackedWidget");
    QPushButton* helpButton = interface->findChild<QPushButton*>("helpButton");
    
    // Start at main window
    interface->goToMainWindow();
    QCOMPARE(stackedWidget->currentIndex(), 0);
    
    // Go to help page
    helpButton->click();
    QCoreApplication::processEvents();
    QCOMPARE(stackedWidget->currentIndex(), 3);
    
    // Get HelpPage and manually emit returnToPage signal
    HelpPage* helpPage = qobject_cast<HelpPage*>(stackedWidget->widget(3));
    QVERIFY(helpPage != nullptr);
    emit helpPage->returnToPage();
    
    // Process events to handle signal
    QCoreApplication::processEvents();
    
    QCOMPARE(stackedWidget->currentIndex(), 0); // Should return to main window
}

void InterfaceTest::testReturnFromHelpPageReturnsToResultsPage()
{
    // Test that when Interface receives returnToPage signal from HelpPage,
    // it returns to results page if that's where we came from
    QStackedWidget* stackedWidget = interface->findChild<QStackedWidget*>("stackedWidget");
    QPushButton* helpButton = interface->findChild<QPushButton*>("helpButton");
    
    // Go to results page
    interface->goToResultsPage();
    QCoreApplication::processEvents();
    QCOMPARE(stackedWidget->currentIndex(), 1);
    
    // Go to help page
    helpButton->click();
    QCoreApplication::processEvents();
    QCOMPARE(stackedWidget->currentIndex(), 3);
    
    // Get HelpPage and manually emit returnToPage signal
    HelpPage* helpPage = qobject_cast<HelpPage*>(stackedWidget->widget(3));
    emit helpPage->returnToPage();
    
    // Process events to handle signal
    QCoreApplication::processEvents();
    
    QCOMPARE(stackedWidget->currentIndex(), 1); // Should return to results page
}

void InterfaceTest::testReturnFromHelpPageReturnsToVotingPage()
{
    // Test that when Interface receives returnToPage signal from HelpPage,
    // it returns to voting page if that's where we came from
    QStackedWidget* stackedWidget = interface->findChild<QStackedWidget*>("stackedWidget");
    QPushButton* helpButton = interface->findChild<QPushButton*>("helpButton");
    
    // Go to voting page
    interface->goToVoting();
    QCoreApplication::processEvents();
    QCOMPARE(stackedWidget->currentIndex(), 2);
    
    // Go to help page
    helpButton->click();
    QCoreApplication::processEvents();
    QCOMPARE(stackedWidget->currentIndex(), 3);
    
    // Get HelpPage and manually emit returnToPage signal
    HelpPage* helpPage = qobject_cast<HelpPage*>(stackedWidget->widget(3));
    emit helpPage->returnToPage();
    
    // Process events to handle signal
    QCoreApplication::processEvents();
    
    QCOMPARE(stackedWidget->currentIndex(), 2); // Should return to voting page
}

void InterfaceTest::testBeforeRunningElectionChangesToVotingPage()
{
    // Test that when Interface receives beginVotingSignal from MainWindow,
    // it changes page to voting page before running election
    QStackedWidget* stackedWidget = interface->findChild<QStackedWidget*>("stackedWidget");
    MainWindow* mainWindow = qobject_cast<MainWindow*>(stackedWidget->widget(0));
    QVERIFY(mainWindow != nullptr);
    
    QCOMPARE(stackedWidget->currentIndex(), 0); // Start at main window

    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);

    
    // Manually emit the signal from MainWindow to trigger Interface's slot
    std::vector<std::string> ballotFiles = {"test_plurality_ballot.csv"};
    emit mainWindow->beginVotingSignal(ballotFiles, false);

    QVERIFY(QTest::qWaitFor([&spy]() { return spy.count() > 0; }, 1000));
    
    // Should immediately change to voting page
    QCOMPARE(stackedWidget->currentIndex(), 2);
}

void InterfaceTest::testAfterRunningElectionChangesToResultsPage()
{
    // Test that when Interface receives beginVotingSignal from MainWindow,
    // after running election, it changes page to results page
    QStackedWidget* stackedWidget = interface->findChild<QStackedWidget*>("stackedWidget");
    MainWindow* mainWindow = qobject_cast<MainWindow*>(stackedWidget->widget(0));
    QVERIFY(mainWindow != nullptr);
    
    QCOMPARE(stackedWidget->currentIndex(), 0);

    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);

    // Manually emit the signal from MainWindow to trigger Interface's slot
    std::vector<std::string> ballotFiles = {"test_plurality_ballot.csv"};
    emit mainWindow->beginVotingSignal(ballotFiles, false);
    
    QVERIFY(QTest::qWaitFor([&spy]() { return spy.count() > 0; }, 1000));

    
    // Should be at results page after election completes
    QCOMPARE(stackedWidget->currentIndex(), 2);
    QTest::qWait(500);
    QCOMPARE(stackedWidget->currentIndex(), 1);
}

void InterfaceTest::testResultsPageReceivesSTVResults()
{
    // Test that when Interface receives beginVotingSignal with "STV",
    // the results page receives correct string value for STV voting
    QDir dir(".");
    QSet<QString> preExistingLogs;
    QStringList existingLogs = dir.entryList(QStringList() << "SRSElection*", QDir::Files);
    for (const QString &log : existingLogs) {
        preExistingLogs.insert(log);
    }
    QStackedWidget* stackedWidget = interface->findChild<QStackedWidget*>("stackedWidget");
    MainWindow* mainWindow = qobject_cast<MainWindow*>(stackedWidget->widget(0));
    ResultsPage* resultsPage = qobject_cast<ResultsPage*>(stackedWidget->widget(1));
    QVERIFY(mainWindow != nullptr);
    QVERIFY(resultsPage != nullptr);
    
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);

    // Manually emit beginVotingSignal from MainWindow with STV type
    std::vector<std::string> ballotFiles = {"test_stv_ballot.csv"};
    emit mainWindow->beginVotingSignal(ballotFiles, false);
    
    QVERIFY(QTest::qWaitFor([&spy]() { return spy.count() > 0; }, 1000));
    QCoreApplication::processEvents();
    
    // Wait for QTimer to complete
    QTest::qWait(500);
    
    QTextEdit* resultsText = resultsPage->findChild<QTextEdit*>("resultsText");
    QVERIFY(resultsText != nullptr);
    QVERIFY(!resultsText->toPlainText().isEmpty());

    QStringList currentLogs = dir.entryList(QStringList() << "SRSElection*", QDir::Files);
    QStringList createdFiles;
    for (const QString &log : currentLogs) {
        if (!preExistingLogs.contains(log)){
            createdFiles.append(log);
            QFile::remove(log);
        }
    }
    QVERIFY(createdFiles.size() == 1);
}

void InterfaceTest::testResultsPageReceivesPluralityResults()
{
    // Test that when Interface receives beginVotingSignal with "Plurality",
    // the results page receives correct string value for Plurality voting
    QStackedWidget* stackedWidget = interface->findChild<QStackedWidget*>("stackedWidget");
    MainWindow* mainWindow = qobject_cast<MainWindow*>(stackedWidget->widget(0));
    ResultsPage* resultsPage = qobject_cast<ResultsPage*>(stackedWidget->widget(1));
    QVERIFY(mainWindow != nullptr);
    QVERIFY(resultsPage != nullptr);
    
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);

    // Manually emit beginVotingSignal from MainWindow with Plurality type
    std::vector<std::string> ballotFiles = {"test_plurality_ballot.csv"};
    emit mainWindow->beginVotingSignal(ballotFiles, false);
    
    // Process events
    QVERIFY(QTest::qWaitFor([&spy]() { return spy.count() > 0; }, 1000));
    QCoreApplication::processEvents();
    
    // Wait for QTimer to complete
    QTest::qWait(500);
    
    QTextEdit* resultsText = resultsPage->findChild<QTextEdit*>("resultsText");
    QVERIFY(resultsText != nullptr);
    QVERIFY(!resultsText->toPlainText().isEmpty());
}

void InterfaceTest::testResultsPageReceivesMVResults(){
    // Test that when Interface receives beginVotingSignal with "Plurality",
    // the results page receives correct string value for Plurality voting
    QStackedWidget* stackedWidget = interface->findChild<QStackedWidget*>("stackedWidget");
    MainWindow* mainWindow = qobject_cast<MainWindow*>(stackedWidget->widget(0));
    ResultsPage* resultsPage = qobject_cast<ResultsPage*>(stackedWidget->widget(1));
    QVERIFY(mainWindow != nullptr);
    QVERIFY(resultsPage != nullptr);

    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    // Manually emit beginVotingSignal from MainWindow with mv type
    std::vector<std::string> ballotFiles = {"test_mv_ballot.csv"};
    emit mainWindow->beginVotingSignal(ballotFiles, false);
    
    // Process events
    QVERIFY(QTest::qWaitFor([&spy]() { return spy.count() > 0; }, 1000));
    QCoreApplication::processEvents();
    
    // Wait for QTimer to complete
    QTest::qWait(500);
    
    QTextEdit* resultsText = resultsPage->findChild<QTextEdit*>("resultsText");
    QVERIFY(resultsText != nullptr);
    QVERIFY(!resultsText->toPlainText().isEmpty());
}

void InterfaceTest::testVoteAgainSignalReturnsToMainWindow()
{
    // Test that when Interface receives voteAgain signal from ResultsPage,
    // it returns to main page
    QStackedWidget* stackedWidget = interface->findChild<QStackedWidget*>("stackedWidget");
    ResultsPage* resultsPage = qobject_cast<ResultsPage*>(stackedWidget->widget(1));
    QVERIFY(resultsPage != nullptr);
    
    // Go to results page first
    interface->goToResultsPage();
    QCoreApplication::processEvents();
    QCOMPARE(stackedWidget->currentIndex(), 1);
    
    // Manually emit voteAgain signal from ResultsPage
    emit resultsPage->voteAgain();
    
    // Process events to handle signal
    QCoreApplication::processEvents();
    
    QCOMPARE(stackedWidget->currentIndex(), 0); // Should return to main window
}

void InterfaceTest::testQuitSignalQuitsApplication()
{
    // Test that when it receives quit signal, it quits application
    ResultsPage* resultsPage = qobject_cast<ResultsPage*>(
    interface->findChild<QStackedWidget*>("stackedWidget")->widget(1));
    QVERIFY(resultsPage != nullptr);
    QSignalSpy spy(resultsPage, &ResultsPage::quit);
    QPushButton *quitButton = resultsPage->findChild<QPushButton*>("quitButton");
    quitButton->clicked();

    QCoreApplication::processEvents();
    QCOMPARE(spy.count(), 1);
}

QTEST_MAIN(InterfaceTest)
#include "InterfaceTest.moc"
