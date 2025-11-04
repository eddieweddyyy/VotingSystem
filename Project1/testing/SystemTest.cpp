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
    QTest::qWaitForWindowExposed(interface);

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

    QSignalSpy quitspy(qApp, &QApplication::aboutToQuit);

    QSignalSpy spy1(resultsPage, &ResultsPage::quit);

    QPushButton *quitButton = resultsPage->findChild<QPushButton*>("quitButton");
    QTest::mouseClick(quitButton, Qt::LeftButton);
    QCoreApplication::processEvents();

    QVERIFY(QTest::qWaitFor([&spy1]() { return spy1.count() > 0; }, 1000));
    
    QVERIFY(QTest::qWaitFor([&quitspy]() { return quitspy.count() > 0; }, 1000));
    QCOMPARE(quitspy.count(), 1);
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

    QSignalSpy quitspy(qApp, &QApplication::aboutToQuit);

    QSignalSpy spy1(resultsPage, &ResultsPage::quit);

    QPushButton *quitButton = resultsPage->findChild<QPushButton*>("quitButton");
    QTest::mouseClick(quitButton, Qt::LeftButton);
    QCoreApplication::processEvents();

    QVERIFY(QTest::qWaitFor([&spy1]() { return spy1.count() > 0; }, 1000));
    QVERIFY(QTest::qWaitFor([&quitspy]() { return quitspy.count() > 0; }, 1000));

    QCOMPARE(quitspy.count(), 1);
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

    QCheckBox *shuffleCheck = mainWindow->findChild<QCheckBox*>("shuffleEnabled");
    shuffleCheck->setChecked(true);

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

    QSignalSpy quitspy(qApp, &QApplication::aboutToQuit);

    QSignalSpy spy1(resultsPage, &ResultsPage::quit);
    QPushButton *quitButton = resultsPage->findChild<QPushButton*>("quitButton");
    QTest::mouseClick(quitButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spy1]() { return spy1.count() > 0; }, 1000));
    QVERIFY(QTest::qWaitFor([&quitspy]() { return quitspy.count() > 0; }, 1000));

    QCOMPARE(quitspy.count(), 1);
}

void SystemTest::testHelpPageAccessibleFromAllPages(){
    QStackedWidget *stack = interface->findChild<QStackedWidget*>("stackedWidget");
    QPushButton* helpButton = interface->findChild<QPushButton*>("helpButton");
    QVERIFY(stack != nullptr);
    MainWindow *mainWindow = qobject_cast<MainWindow*>(stack->widget(0));
    QVERIFY(mainWindow != nullptr);

    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(1);

    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_stv_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);

    QCheckBox *shuffleCheck = mainWindow->findChild<QCheckBox*>("shuffleEnabled");
    shuffleCheck->setChecked(true);

    helpButton->click();
    QTest::qWait(100);
    QCoreApplication::processEvents();
    QCOMPARE(stack->currentIndex(), 3);
    HelpPage* helpPage = qobject_cast<HelpPage*>(stack->widget(3));
    QPushButton *returnButton = helpPage->findChild<QPushButton*>("returnButton");
    QTest::mouseClick(returnButton, Qt::LeftButton);
    QTest::qWait(100);
    QCoreApplication::processEvents();
    QCOMPARE(stack->currentIndex(), 0);

    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    QPushButton *stvButton = mainWindow->findChild<QPushButton*>("stvVotingButton");
    QTest::mouseClick(stvButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spy]() { return spy.count() > 0; }, 1000));

    QCOMPARE(stack->currentIndex(), 2);
    helpButton->click();
    QTest::qWait(100);
    QCoreApplication::processEvents();
    QCOMPARE(stack->currentIndex(), 3);
    QTest::mouseClick(returnButton, Qt::LeftButton);
    QTest::qWait(100);
    QCoreApplication::processEvents();
    

    QTest::qWait(600);
    QCoreApplication::processEvents();

    QCOMPARE(stack->currentIndex(), 1);

    helpButton->click();
    QTest::qWait(100);
    QCoreApplication::processEvents();
    QCOMPARE(stack->currentIndex(), 3);
    QTest::mouseClick(returnButton, Qt::LeftButton);
    QTest::qWait(100);
    QCoreApplication::processEvents();
    QCOMPARE(stack->currentIndex(), 1);

    ResultsPage *resultsPage = qobject_cast<ResultsPage*>(stack->widget(1));
    QVERIFY(resultsPage != nullptr);
    QTextEdit *resultsText = resultsPage->findChild<QTextEdit*>("resultsText");
    QVERIFY(resultsText != nullptr);
    QVERIFY(!resultsText->toPlainText().isEmpty());
    QVERIFY(resultsText->toPlainText().contains("STV"));

    QSignalSpy quitspy(qApp, &QApplication::aboutToQuit);
    QSignalSpy spy1(resultsPage, &ResultsPage::quit);

    QPushButton *quitButton = resultsPage->findChild<QPushButton*>("quitButton");
    QTest::mouseClick(quitButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spy1]() { return spy1.count() > 0; }, 1000));

    QCOMPARE(quitspy.count(), 1);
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

    QCOMPARE(stack->currentIndex(), 1);

    QVERIFY(!resultsText->toPlainText().isEmpty());
    QVERIFY(resultsText->toPlainText().contains("STV"));

    QSignalSpy quitspy(qApp, &QApplication::aboutToQuit);
    QSignalSpy spy3(resultsPage, &ResultsPage::quit);

    QPushButton *quitButton = resultsPage->findChild<QPushButton*>("quitButton");
    QTest::mouseClick(quitButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spy3]() { return spy3.count() > 0; }, 1000));

    QCOMPARE(quitspy.count(), 1);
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

    QSignalSpy quitspy(qApp, &QApplication::aboutToQuit);

    QSignalSpy spy1(resultsPage, &ResultsPage::quit);

    QPushButton *quitButton = resultsPage->findChild<QPushButton*>("quitButton");
    QTest::mouseClick(quitButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QVERIFY(QTest::qWaitFor([&spy1]() { return spy1.count() > 0; }, 1000));

    QCOMPARE(quitspy.count(), 1);
}

QTEST_MAIN(SystemTest)
#include "SystemTest.moc"