#include <QtTest/QtTest>
#include <QSignalSpy>
#include <QApplication>
#include <QFile>
#include <QTextStream>
#include <QStackedWidget>
#include <QSpinBox>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QWidget>
#include <QCheckBox>
#include <QListView>
#include <QStringListModel>
#include "../src/Interface.h"
#include "../src/MainWindow.h"
#include "../src/ResultsPage.h"
#include "../src/VotingPage.h"
#include "../src/HelpPage.h"

/**
 * @brief used to test that message box warnings are correct
 */
class MessageBoxSpy : public QObject
{
    Q_OBJECT
public:
    MessageBoxSpy() : shown(false) {
        // Install event filter to catch message boxes
        qApp->installEventFilter(this);
    }
    
    ~MessageBoxSpy() {
        qApp->removeEventFilter(this);
    }
    
    bool eventFilter(QObject *obj, QEvent *event) override {
        if (event->type() == QEvent::Show) {
            QMessageBox *msgBox = qobject_cast<QMessageBox*>(obj);
            if (msgBox) {
                shown = true;
                lastTitle = msgBox->windowTitle();
                lastText = msgBox->text();
                
                // Auto-close the message box so test doesn't hang
                QTimer::singleShot(0, msgBox, &QMessageBox::close);
            }
        }
        return QObject::eventFilter(obj, event);
    }
    
    bool shown;
    QString lastTitle;
    QString lastText;
};

class SystemTest : public QObject
{
    Q_OBJECT

private slots:
    /**
     * @brief Initilizes test file before tests begin
     */
    void initTestCase();
    /**
     * @brief Cleans up tests after all tests finish
     */
    void cleanupTestCase();
    
    /**
     * @brief Test: Runs system from End-to-End using plurality voting
     */
    void testCompleteVotingWorkflowPlurality();
    /**
     * @brief Test: Runs system from End-to-End using STV voting without shuffle
     */
    void testCompleteVotingWorkflowSTV();
    /**
     * @brief Test: Runs system from End-to-End using STV voting with shuffle
     */
    void testCompleteVotingWorkflowSTVWithShuffle();
    /**
     * @brief Test: Ensures that user can switch between pages freely
     */
    void testHelpPageAccessibleFromAllPages();
    /**
     * @brief Test: Ensures user can run multiple rounds
     */
    void testMultipleVotingRounds();
    /**
     * @brief Test: Ensures user can recover from errors (input 0 seats, input no ballots, input nonexistant ballot, able to remove ballot)
     */
    void testErrorRecoveryWorkflow();

private:
    Interface* interface;
    MessageBoxSpy* boxSpy;
};

void SystemTest::initTestCase()
{
    interface = new Interface();
    interface->show();

    boxSpy = new MessageBoxSpy();

    qDebug() << "=== Starting System Tests ===";
    qDebug() << "Testing complete voting system integration";
}

void SystemTest::cleanupTestCase()
{
    delete interface;
    delete boxSpy;
    qDebug() << "=== Finished System Tests ===";
}

void SystemTest::testCompleteVotingWorkflowPlurality()
{
    QStackedWidget *stack = interface->findChild<QStackedWidget*>("stackedWidget");
    QVERIFY(stack != nullptr);
    MainWindow *mainWindow = qobject_cast<MainWindow*>(stack->widget(0));
    QVERIFY(mainWindow != nullptr);

    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(1);

    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    QVERIFY(ballotInput->text().isEmpty());


    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    QSignalSpy spyv(interface, &Interface::finishedVoting);


    QPushButton *pluralityButton = mainWindow->findChild<QPushButton*>("pluralityButton");
    QTest::mouseClick(pluralityButton, Qt::LeftButton);
    QCoreApplication::processEvents();

    QVERIFY(QTest::qWaitFor([&spy]() { return spy.count() > 0; }, 1000));

    QCOMPARE(stack->currentIndex(), 2);
    QVERIFY(QTest::qWaitFor([&spyv]() { return spyv.count() > 0; }, 1000));
    QCOMPARE(stack->currentIndex(), 1);

    ResultsPage *resultsPage = qobject_cast<ResultsPage*>(stack->widget(1));
    QVERIFY(resultsPage != nullptr);
    QTextEdit *resultsText = resultsPage->findChild<QTextEdit*>("resultsText");
    QVERIFY(resultsText != nullptr);
    QVERIFY(!resultsText->toPlainText().isEmpty());
    QVERIFY(resultsText->toPlainText().contains("Plurality"));

    

    QSignalSpy spy1(resultsPage, &ResultsPage::quit);

    QPushButton *quitButton = resultsPage->findChild<QPushButton*>("quitButton");
    QTest::mouseClick(quitButton, Qt::LeftButton);
    QCoreApplication::processEvents();

    QVERIFY(QTest::qWaitFor([&spy1]() { return spy1.count() > 0; }, 1000));
        
}


void SystemTest::testCompleteVotingWorkflowSTV()
{
    QStackedWidget *stack = interface->findChild<QStackedWidget*>("stackedWidget");
    QVERIFY(stack != nullptr);
    MainWindow *mainWindow = qobject_cast<MainWindow*>(stack->widget(0));
    QVERIFY(mainWindow != nullptr);

    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(1);

    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_stv_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    QVERIFY(ballotInput->text().isEmpty());

    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    QSignalSpy spyv(interface, &Interface::finishedVoting);

    QPushButton *stvButton = mainWindow->findChild<QPushButton*>("stvVotingButton");
    QTest::mouseClick(stvButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spy]() { return spy.count() > 0; }, 1000));


    QCOMPARE(stack->currentIndex(), 2);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spyv]() { return spyv.count() > 0; }, 1000));
    QCOMPARE(stack->currentIndex(), 1);

    ResultsPage *resultsPage = qobject_cast<ResultsPage*>(stack->widget(1));
    QVERIFY(resultsPage != nullptr);
    QTextEdit *resultsText = resultsPage->findChild<QTextEdit*>("resultsText");
    QVERIFY(resultsText != nullptr);
    QVERIFY(!resultsText->toPlainText().isEmpty());
    QVERIFY(resultsText->toPlainText().contains("STV"));

    

    QSignalSpy spy1(resultsPage, &ResultsPage::quit);

    QPushButton *quitButton = resultsPage->findChild<QPushButton*>("quitButton");
    QTest::mouseClick(quitButton, Qt::LeftButton);
    QCoreApplication::processEvents();

    QVERIFY(QTest::qWaitFor([&spy1]() { return spy1.count() > 0; }, 1000));
}


void SystemTest::testCompleteVotingWorkflowSTVWithShuffle()
{


    QStackedWidget *stack = interface->findChild<QStackedWidget*>("stackedWidget");
    QVERIFY(stack != nullptr);
    MainWindow *mainWindow = qobject_cast<MainWindow*>(stack->widget(0));
    QVERIFY(mainWindow != nullptr);

    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(1);

    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_stv_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    QVERIFY(ballotInput->text().isEmpty());

    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    QSignalSpy spyv(interface, &Interface::finishedVoting);

    QCheckBox *shuffleCheck = mainWindow->findChild<QCheckBox*>("shuffleEnabled");
    shuffleCheck->setChecked(true);

    QPushButton *stvButton = mainWindow->findChild<QPushButton*>("stvVotingButton");
    QTest::mouseClick(stvButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spy]() { return spy.count() > 0; }, 1000));


    QCOMPARE(stack->currentIndex(), 2);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spyv]() { return spyv.count() > 0; }, 1000));
    QCOMPARE(stack->currentIndex(), 1);

    ResultsPage *resultsPage = qobject_cast<ResultsPage*>(stack->widget(1));
    QVERIFY(resultsPage != nullptr);
    QTextEdit *resultsText = resultsPage->findChild<QTextEdit*>("resultsText");
    QVERIFY(resultsText != nullptr);
    QVERIFY(!resultsText->toPlainText().isEmpty());
    QVERIFY(resultsText->toPlainText().contains("STV"));

    

    QSignalSpy spy1(resultsPage, &ResultsPage::quit);

    QPushButton *quitButton = resultsPage->findChild<QPushButton*>("quitButton");
    QTest::mouseClick(quitButton, Qt::LeftButton);
    QCoreApplication::processEvents();

    QVERIFY(QTest::qWaitFor([&spy1]() { return spy1.count() > 0; }, 1000));
}

void SystemTest::testHelpPageAccessibleFromAllPages(){
    QStackedWidget *stack = interface->findChild<QStackedWidget*>("stackedWidget");
    QPushButton* helpButton = interface->findChild<QPushButton*>("helpButton");
    QVERIFY(stack != nullptr);
    MainWindow *mainWindow = qobject_cast<MainWindow*>(stack->widget(0));
    QVERIFY(mainWindow != nullptr);
    interface->goToMainWindow();

    // Test 1: Help from main window
    int startPage1 = stack->currentIndex();
    QCOMPARE(startPage1, 0); // Verify we start on main window
    
    QSignalSpy spyHelp1(interface, &Interface::accessHelp);
    helpButton->click();
    
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spyHelp1]() { return spyHelp1.count() > 0; }, 1000));
    QCOMPARE(stack->currentIndex(), 3);
    
    HelpPage* helpPage = qobject_cast<HelpPage*>(stack->widget(3));
    QVERIFY(helpPage != nullptr);
    
    QSignalSpy spyReturn1(helpPage, &HelpPage::returnToPage);
    QPushButton *returnButton = helpPage->findChild<QPushButton*>("returnButton");
    QVERIFY(returnButton != nullptr);
    QTest::mouseClick(returnButton, Qt::LeftButton);
    
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spyReturn1]() { return spyReturn1.count() > 0; }, 1000));
    
    // Should return to the page we came from (page 0)
    int returnPage1 = stack->currentIndex();
    QVERIFY2(returnPage1 == startPage1, 
             qPrintable(QString("Expected to return to page %1, got %2").arg(startPage1).arg(returnPage1)));

    // Test 2: Start voting
    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(1);

    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_stv_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);

    QCheckBox *shuffleCheck = mainWindow->findChild<QCheckBox*>("shuffleEnabled");
    shuffleCheck->setChecked(true);

    QSignalSpy spyBeginVoting(mainWindow, &MainWindow::beginVotingSignal);
    QSignalSpy spyFinishedVoting(interface, &Interface::finishedVoting);

    QPushButton *stvButton = mainWindow->findChild<QPushButton*>("stvVotingButton");
    QTest::mouseClick(stvButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spyBeginVoting]() { return spyBeginVoting.count() > 0; }, 1000));
    QCOMPARE(stack->currentIndex(), 2);
    
    // Test 3: Help from voting page (BEFORE voting finishes)
    VotingPage *votingPage = qobject_cast<VotingPage*>(stack->widget(2));
    QVERIFY(votingPage != nullptr);
    
    int startPage2 = stack->currentIndex();
    QCOMPARE(startPage2, 2); // Verify we're on voting page
    
    QSignalSpy spyHelp2(interface, &Interface::accessHelp);
    helpButton->click();
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spyHelp2]() { return spyHelp2.count() > 0; }, 1000));
    QCOMPARE(stack->currentIndex(), 3);
    
    QSignalSpy spyReturn2(helpPage, &HelpPage::returnToPage);
    QTest::mouseClick(returnButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spyReturn2]() { return spyReturn2.count() > 0; }, 1000));
    
    // Check if we're on voting (2) OR results (1)
    // Because voting might have completed while we were in help
    int returnPage2 = stack->currentIndex();
    QVERIFY2(returnPage2 == 2 || returnPage2 == 1, 
             qPrintable(QString("Expected page 2 or 1, got %1").arg(returnPage2)));
    
    if (returnPage2 == 2) {
        // Wait for voting to complete
        QVERIFY(QTest::qWaitFor([&spyFinishedVoting]() { return spyFinishedVoting.count() > 0; }, 5000));
        QCOMPARE(stack->currentIndex(), 1);
    }

    // Test 4: Help from results page
    ResultsPage *resultsPage = qobject_cast<ResultsPage*>(stack->widget(1));
    QVERIFY(resultsPage != nullptr);
    QTextEdit *resultsText = resultsPage->findChild<QTextEdit*>("resultsText");
    QVERIFY(resultsText != nullptr);
    QVERIFY(!resultsText->toPlainText().isEmpty());
    QVERIFY(resultsText->toPlainText().contains("STV"));

    int startPage3 = stack->currentIndex();
    QCOMPARE(startPage3, 1); // Verify we're on results page
    
    QSignalSpy spyHelp3(interface, &Interface::accessHelp);
    helpButton->click();
    
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spyHelp3]() { return spyHelp3.count() > 0; }, 1000));
    QCOMPARE(stack->currentIndex(), 3);
    
    QSignalSpy spyReturn3(helpPage, &HelpPage::returnToPage);
    QTest::mouseClick(returnButton, Qt::LeftButton);
    
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spyReturn3]() { return spyReturn3.count() > 0; }, 1000));
    
    int returnPage3 = stack->currentIndex();
    QVERIFY2(returnPage3 == startPage3, 
             qPrintable(QString("Expected to return to page %1, got %2").arg(startPage3).arg(returnPage3)));
    
    QSignalSpy spyQuit(resultsPage, &ResultsPage::quit);
    QPushButton *quitButton = resultsPage->findChild<QPushButton*>("quitButton");
    QTest::mouseClick(quitButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spyQuit]() { return spyQuit.count() > 0; }, 1000));
    
}

void SystemTest::testMultipleVotingRounds(){
    QStackedWidget *stack = interface->findChild<QStackedWidget*>("stackedWidget");
    QVERIFY(stack != nullptr);
    MainWindow *mainWindow = qobject_cast<MainWindow*>(stack->widget(0));
    QVERIFY(mainWindow != nullptr);

    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(1);

    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    QVERIFY(ballotInput->text().isEmpty());
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    QSignalSpy spyv(interface, &Interface::finishedVoting);

    QPushButton *pluralityButton = mainWindow->findChild<QPushButton*>("pluralityButton");
    QTest::mouseClick(pluralityButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spy]() { return spy.count() > 0; }, 1000));

    QCOMPARE(stack->currentIndex(), 2);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spyv]() { return spyv.count() > 0; }, 1000));
    QCOMPARE(stack->currentIndex(), 1);

    ResultsPage *resultsPage = qobject_cast<ResultsPage*>(stack->widget(1));
    QVERIFY(resultsPage != nullptr);
    QTextEdit *resultsText = resultsPage->findChild<QTextEdit*>("resultsText");
    QVERIFY(resultsText != nullptr);
    QVERIFY(!resultsText->toPlainText().isEmpty());
    QVERIFY(resultsText->toPlainText().contains("Plurality"));
    QSignalSpy spy1(resultsPage, &ResultsPage::voteAgain);

    QPushButton* returnButton = resultsPage->findChild<QPushButton*>("returnButton");
    returnButton->click();
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spy1]() { return spy1.count() > 0; }, 1000));

    QCOMPARE(stack->currentIndex(), 0);

    QCOMPARE(seatInput->value(), 0);
    QVERIFY(ballotInput->text().isEmpty());
    seatInput->setValue(1);
    ballotInput->setText("test_stv_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    QSignalSpy spy2(mainWindow, &MainWindow::beginVotingSignal);

    QPushButton *stvButton = mainWindow->findChild<QPushButton*>("stvVotingButton");
    QTest::mouseClick(stvButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spy2]() { return spy2.count() > 0; }, 1000));

    QCOMPARE(stack->currentIndex(), 2);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spyv]() { return spyv.count() > 1; }, 1000));
    QCOMPARE(stack->currentIndex(), 1);

    QVERIFY(!resultsText->toPlainText().isEmpty());
    QVERIFY(resultsText->toPlainText().contains("STV"));

    
    QSignalSpy spy3(resultsPage, &ResultsPage::quit);

    QPushButton *quitButton = resultsPage->findChild<QPushButton*>("quitButton");
    QTest::mouseClick(quitButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spy3]() { return spy3.count() > 0; }, 1000));

    
}

void SystemTest::testErrorRecoveryWorkflow(){
    QStackedWidget *stack = interface->findChild<QStackedWidget*>("stackedWidget");
    QVERIFY(stack != nullptr);
    MainWindow *mainWindow = qobject_cast<MainWindow*>(stack->widget(0));
    QVERIFY(mainWindow != nullptr);

    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(0);
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    QVERIFY(ballotInput->text().isEmpty());

    QPushButton *pluralityButton = mainWindow->findChild<QPushButton*>("pluralityButton");
    QTest::mouseClick(pluralityButton, Qt::LeftButton);

    QVERIFY(boxSpy->shown);
    QCOMPARE(boxSpy->lastTitle, QString("Error"));
    QVERIFY(boxSpy->lastText.contains("seats"));

    seatInput->setValue(1);

    QListView *ballotList = mainWindow->findChild<QListView*>("ballotFileList");
    QStringListModel *model = qobject_cast<QStringListModel*>(ballotList->model());
    model->setStringList({});

    QTest::mouseClick(pluralityButton, Qt::LeftButton);

    QVERIFY(boxSpy->shown);
    QCOMPARE(boxSpy->lastTitle, QString("Error"));
    QVERIFY(boxSpy->lastText.contains("ballot"));

    seatInput->setValue(0);

    QTest::mouseClick(pluralityButton, Qt::LeftButton);
    

    QVERIFY(boxSpy->shown);
    QCOMPARE(boxSpy->lastTitle, QString("Error"));
    QVERIFY(boxSpy->lastText.contains("seats") && boxSpy->lastText.contains("ballot"));

    ballotInput->setText("nonexistant_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    QVERIFY(ballotInput->text().isEmpty());

    QVERIFY(boxSpy->shown);
    QCOMPARE(boxSpy->lastTitle, QString("Error"));
    QVERIFY(boxSpy->lastText.contains("directory"));

    ballotInput->setText("nonexistant_ballot.txt");
    QTest::mouseClick(addButton, Qt::LeftButton);
    QVERIFY(ballotInput->text().isEmpty());

    QVERIFY(boxSpy->shown);
    QCOMPARE(boxSpy->lastTitle, QString("Error"));
    QVERIFY(boxSpy->lastText.contains("CSV"));

    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    QVERIFY(ballotInput->text().isEmpty());

    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    QVERIFY(ballotInput->text().isEmpty());

    QVERIFY(boxSpy->shown);
    QCOMPARE(boxSpy->lastTitle, QString("Error"));
    QVERIFY(boxSpy->lastText.contains("already"));

    seatInput->setValue(1);

    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    QSignalSpy spyv(interface, &Interface::finishedVoting);

    QTest::mouseClick(pluralityButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spy]() { return spy.count() > 0; }, 1000));

    QCOMPARE(stack->currentIndex(), 2);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spyv]() { return spyv.count() > 0; }, 1000));
    QCOMPARE(stack->currentIndex(), 1);

    ResultsPage *resultsPage = qobject_cast<ResultsPage*>(stack->widget(1));
    QVERIFY(resultsPage != nullptr);
    QTextEdit *resultsText = resultsPage->findChild<QTextEdit*>("resultsText");
    QVERIFY(resultsText != nullptr);
    QVERIFY(!resultsText->toPlainText().isEmpty());
    QVERIFY(resultsText->toPlainText().contains("Plurality"));

    

    QSignalSpy spy1(resultsPage, &ResultsPage::quit);

    QPushButton *quitButton = resultsPage->findChild<QPushButton*>("quitButton");
    quitButton->clicked();
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spy1]() { return spy1.count() > 0; }, 1000));
}

QTEST_MAIN(SystemTest)
#include "SystemTest.moc"