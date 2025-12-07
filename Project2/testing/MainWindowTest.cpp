#include <QtTest/QtTest>
#include <QSignalSpy>
#include <QLineEdit>
#include <QPushButton>
#include <QSpinBox>
#include <QCheckBox>
#include <QListView>
#include <QStringListModel>
#include <QMessageBox>
#include <QFile>
#include <QDir>
#include "../src/MainWindow.h"
#include "../src/MunicipalVoting.h"
#include "../src/PluralityVoting.h"
#include "../src/STVVoting.h"
#include "../src/Interface.h"
#include "../src/Input.h"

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

class MainWindowTest : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();
    void init();
    void cleanup();
    
    /**
     * @brief Test attempting to input 0 seats (should not input)
     */
    void testCannotInput0Seats();
    /**
     * @brief Test attempting to input 0 ballots (should not input)
     */
    void testCannotInput0BallotFiles();
    /**
     * @brief Test attempting to input duplicated ballots (should not input)
     */
    void testCannotHaveDuplicateBallots();
    /**
     * @brief Test inputting valid CSV Files
     */
    void testOnlyAcceptsValidCSVFiles();
    
    /**
     * @brief Test begin voting signal sends when plurality voting selected (valid seats and ballots)
     */
    void testPluralityVotingSignalCorrect();
    /**
     * @brief Test begin voting signal sends when STV voting selected (valid seats and ballots)
     */
    void testSTVVotingSignalCorrect();
    /**
     * @brief Test begin voting signal sends when MV voting selected (valid seats and ballots)
     */
    void testMVVotingSignalCorrect();
    /**
     * @brief Test begin voting signal sends when STV selected with shuffle enabled
     */
    void testEnableShuffleChangesSignal();
    /**
     * @brief Test begin voting signal sends when STV selected with shuffle disabled
     */
    void testDisableShuffleChangesSignal();
    
    /**
     * @brief Test ballot file input clears after input
     */
    void testInputtingBallotFileClearsInput();
    /**
     * @brief Test ballot file input clears after failed input
     */
    void testInputtingInvalidFileClearsInput();
    
    /**
     * @brief Test Signal contains correct number of seats
     */
    void testSignalContainsCorrectSeats();
    /**
     * @brief Test signal contains correct ballot files
     */
    void testSignalContainsCorrectBallotFiles();
    /**
     * @brief Test signal contains multiple ballot files when included
     */
    void testSignalContainsMultipleBallotFiles();
    /**
     * @brief Tests that ballots can be removed
     */
    void testRemoveBallot();

private:
    Interface *interface;
    MainWindow *mainWindow;
    MessageBoxSpy *boxSpy;
};

void MainWindowTest::initTestCase()
{
    qDebug() << "=== Starting MainWindow Tests ===";
    qDebug() << "Current directory:" << QDir::currentPath();

    interface = new Interface();
    interface->show();
    
    mainWindow = interface->findChild<MainWindow*>();
    QVERIFY(mainWindow != nullptr);
}

void MainWindowTest::cleanupTestCase()
{
    qDebug() << "=== Finished MainWindow Tests ===";
    if (interface) {
        delete interface;
        interface = nullptr;
    }
    mainWindow = nullptr;
}

void MainWindowTest::init()
{
    boxSpy = new MessageBoxSpy();
    QCoreApplication::processEvents();
    QTest::qWait(10);
    
    // Ensure we're on main window
    if (interface) {
        interface->goToMainWindow();
        QCoreApplication::processEvents();
    }
}

void MainWindowTest::cleanup()
{    
    // 1. Stop any running timers/async operations
    QCoreApplication::processEvents();
    QTest::qWait(100);
    
    // 2. Delete MessageBoxSpy first (removes event filter)
    if (boxSpy) {
        delete boxSpy;
        boxSpy = nullptr;
    }
    
    // 3. Clear Input/Election state BEFORE UI cleanup
    if (interface) {
        Input* input = interface->getInput();
        if (input) {
            // Wait for any pending election operations to complete
            QTest::qWait(200);
            QCoreApplication::processEvents();
            
            // If Input has a reset/clear method, call it:
            // input->clear();
            // input->resetElection();
        }
    }
    
    // 4. Clear UI elements
    if (mainWindow) {
        QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
        if (ballotInput) {
            ballotInput->clear();
            QCoreApplication::processEvents();
        }
        
        QListView *ballotList = mainWindow->findChild<QListView*>("ballotFileList");
        if (ballotList) {
            QStringListModel *model = qobject_cast<QStringListModel*>(ballotList->model());
            if (model && model->rowCount() > 0) {
                // Clear one item at a time to avoid issues
                while (model->rowCount() > 0) {
                    model->removeRow(0);
                    QCoreApplication::processEvents();
                }
            }
        }
        
        // Reset any checkboxes or other state
        QCheckBox *shuffleCheck = mainWindow->findChild<QCheckBox*>("shuffleEnabled");
        if (shuffleCheck) {
            shuffleCheck->setChecked(false);
        }
    }
    
    // 5. Return to main window
    if (interface) {
        interface->goToMainWindow();
        QCoreApplication::processEvents();
        QTest::qWait(150);
    }
    
    // 6. Final event processing
    for (int i = 0; i < 10; i++) {
        QCoreApplication::processEvents();
        QTest::qWait(10);
    }
    
    qDebug() << "=== Cleanup complete ===";
}

void MainWindowTest::testCannotInput0Seats(){
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_plurality_ballot_seat0.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    QCoreApplication::processEvents();

    boxSpy->shown = false;
    boxSpy->lastTitle.clear();
    boxSpy->lastText.clear();

    QPushButton *beginVoting = mainWindow->findChild<QPushButton*>("beginVotingButton");
    QTest::mouseClick(beginVoting, Qt::LeftButton);

    QCoreApplication::processEvents();

    QVERIFY(QTest::qWaitFor([this]() { 
        QCoreApplication::processEvents();
        return boxSpy->shown; 
    }, 2000));

    QVERIFY(boxSpy->shown);
    QCOMPARE(boxSpy->lastTitle, QString("Error"));
    qDebug() << boxSpy->lastText;

    QVERIFY(boxSpy->lastText.contains("seats"));
    
    qDebug() << "Cannot input 0 seats - validation prevents voting";
}

void MainWindowTest::testCannotInput0BallotFiles()
{
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    QPushButton *beginVotingButton = mainWindow->findChild<QPushButton*>("beginVotingButton");
    QTest::mouseClick(beginVotingButton, Qt::LeftButton);

    QVERIFY(boxSpy->shown);
    QCOMPARE(boxSpy->lastTitle, QString("Error"));
    QVERIFY(boxSpy->lastText.contains("ballot"));

    QCOMPARE(spy.count(), 0);
    
    qDebug() << "Cannot input 0 ballot files - validation prevents voting";
}

void MainWindowTest::testCannotHaveDuplicateBallots()
{    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    QListView *ballotList = mainWindow->findChild<QListView*>("ballotFileList");
    
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);

    QVERIFY(boxSpy->shown);
    QCOMPARE(boxSpy->lastTitle, QString("Error"));
    QVERIFY(boxSpy->lastText.contains("added"));
    
    QStringListModel *model = qobject_cast<QStringListModel*>(ballotList->model());
    QVERIFY(model != nullptr);
    
    
    QStringList ballots = model->stringList();
    int count = ballots.count("test_plurality_ballot.csv");

    QCOMPARE(count, 1);
    
    
    qDebug() << "Duplicate ballot test - found" << count << "instances";
}

void MainWindowTest::testOnlyAcceptsValidCSVFiles()
{
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    QListView *ballotList = mainWindow->findChild<QListView*>("ballotFileList");
    QStringListModel *model = qobject_cast<QStringListModel*>(ballotList->model());
    
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QVERIFY(model->stringList().contains("test_plurality_ballot.csv"));
    
    ballotInput->setText("nonexistent.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);

    QVERIFY(boxSpy->shown);
    QCOMPARE(boxSpy->lastTitle, QString("Error"));
    QVERIFY(boxSpy->lastText.contains("directory"));

    QVERIFY(!model->stringList().contains("nonexistent.csv"));

    ballotInput->setText("test.txt");
    QTest::mouseClick(addButton, Qt::LeftButton);

     QVERIFY(boxSpy->shown);
    QCOMPARE(boxSpy->lastTitle, QString("Error"));
    QVERIFY(boxSpy->lastText.contains("CSV"));

    QVERIFY(!model->stringList().contains("test.txt"));


    qDebug() << "CSV file validation test completed";
    qDebug() << "  Current ballot list:" << model->stringList();
    
}

void MainWindowTest::testPluralityVotingSignalCorrect()
{    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);

    QPushButton *beginVotingButton = mainWindow->findChild<QPushButton*>("beginVotingButton");
    QTest::mouseClick(beginVotingButton, Qt::LeftButton);
    QCoreApplication::processEvents();

    QVERIFY(QTest::qWaitFor([&spy]() { return spy.count() > 0; }, 1000));
    
    Input* input = interface->getInput();
    QCoreApplication::processEvents();
    QTest::qWait(500);
        
    PluralityVoting* votingElection = static_cast<PluralityVoting*> (input->getElection());
    QVERIFY(votingElection != nullptr);
    
    qDebug() << "Plurality voting signal correct";
    
}

void MainWindowTest::testSTVVotingSignalCorrect()
{    
    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_stv_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);

    QPushButton *beginVotingButton = mainWindow->findChild<QPushButton*>("beginVotingButton");
    QTest::mouseClick(beginVotingButton, Qt::LeftButton);
    QCoreApplication::processEvents();

    QVERIFY(QTest::qWaitFor([&spy]() { return spy.count() > 0; }, 1000));
    
    Input* input = interface->getInput();
    QCoreApplication::processEvents();
    QTest::qWait(500);

    // Check signal parameters
    STVVoting* votingElection = static_cast<STVVoting*> (input->getElection());
    QVERIFY(votingElection != nullptr);
    
    qDebug() << "STV voting signal correct";
    
}

void MainWindowTest::testMVVotingSignalCorrect()
{        
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_mv_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);

    QPushButton *beginVotingButton = mainWindow->findChild<QPushButton*>("beginVotingButton");
    QTest::mouseClick(beginVotingButton, Qt::LeftButton);
    QCoreApplication::processEvents();

    QVERIFY(QTest::qWaitFor([&spy]() { return spy.count() > 0; }, 1000));
    
    Input* input = interface->getInput();
    QCoreApplication::processEvents();
    QTest::qWait(500);

    // Check signal parameters
    MunicipalVoting* votingElection = static_cast<MunicipalVoting*> (input->getElection());
    QVERIFY(votingElection != nullptr);
    
    
    qDebug() << "MV voting signal correct";
    
}

void MainWindowTest::testEnableShuffleChangesSignal()
{
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_stv_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QCheckBox *checkbox = mainWindow->findChild<QCheckBox*>("shuffleEnabled");
    QVERIFY(checkbox != nullptr);
    checkbox->setChecked(true);
    
    QPushButton *beginVotingButton = mainWindow->findChild<QPushButton*>("beginVotingButton");
    QTest::mouseClick(beginVotingButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QCOMPARE(spy.count(), 1);
    QList<QVariant> arguments = spy.takeFirst();
    bool shuffleEnabled = arguments.at(1).toBool();
    QCOMPARE(shuffleEnabled, true);
    
    qDebug() << "Enable shuffle changes signal to true";
}

void MainWindowTest::testDisableShuffleChangesSignal()
{    
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_stv_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QCheckBox *shuffleCheck = mainWindow->findChild<QCheckBox*>("shuffleEnabled");
    shuffleCheck->setChecked(false);
    
    QPushButton *beginVotingButton = mainWindow->findChild<QPushButton*>("beginVotingButton");
    QTest::mouseClick(beginVotingButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QCOMPARE(spy.count(), 1);
    QList<QVariant> arguments = spy.takeFirst();
    bool shuffleEnabled = arguments.at(1).toBool();
    QCOMPARE(shuffleEnabled, false);
    
    qDebug() << "Disable shuffle changes signal to false";
}

void MainWindowTest::testInputtingBallotFileClearsInput()
{    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    
    ballotInput->setText("test_plurality_ballot.csv");
    
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QVERIFY(ballotInput->text().isEmpty());
    
    qDebug() << "Inputting ballot file clears input";
}

void MainWindowTest::testInputtingInvalidFileClearsInput()
{
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    
    ballotInput->setText("nonexistant.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QVERIFY(ballotInput->text().isEmpty());
    
    ballotInput->setText("   ");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QVERIFY(ballotInput->text().isEmpty());

    
    qDebug() << "Inputting invalid file clears input";
}

void MainWindowTest::testSignalContainsCorrectSeats()
{    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_plurality_ballot_seats3.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QPushButton *beginVotingButton = mainWindow->findChild<QPushButton*>("beginVotingButton");
    QTest::mouseClick(beginVotingButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QTest::qWait(500);

    Input* input = interface->getInput();
    int seats = input->getSeats();
    QCOMPARE(seats, 3);
    
    qDebug() << "Signal contains correct seats (3)";
}

void MainWindowTest::testSignalContainsCorrectBallotFiles()
{
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QPushButton *beginVotingButton = mainWindow->findChild<QPushButton*>("beginVotingButton");
    QTest::mouseClick(beginVotingButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QList<QVariant> arguments = spy.takeFirst();
    std::vector<std::string> ballotFiles = arguments.at(0).value<std::vector<std::string>>();
    
    QCOMPARE(ballotFiles.size(), 1);
    QCOMPARE(QString::fromStdString(ballotFiles[0]), QString("test_plurality_ballot.csv"));
    
    qDebug() << "Signal contains correct ballot file";
}

void MainWindowTest::testSignalContainsMultipleBallotFiles()
{   
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    ballotInput->setText("test_plurality_ballot2.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QPushButton *beginVotingButton = mainWindow->findChild<QPushButton*>("beginVotingButton");
    QTest::mouseClick(beginVotingButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QCOMPARE(spy.count(), 1);
    QList<QVariant> arguments = spy.takeFirst();
    std::vector<std::string> ballotFiles = arguments.at(0).value<std::vector<std::string>>();
    
    QCOMPARE(ballotFiles.size(), 2);
    QCOMPARE(QString::fromStdString(ballotFiles[0]), QString("test_plurality_ballot.csv"));
    QCOMPARE(QString::fromStdString(ballotFiles[1]), QString("test_plurality_ballot2.csv"));
    
    qDebug() << "Signal contains multiple ballot files correctly";
}

void MainWindowTest::testRemoveBallot(){
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    QPushButton *removeButton = mainWindow->findChild<QPushButton*>("removeBallotButton");
    QListView *ballotList = mainWindow->findChild<QListView*>("ballotFileList");
    QStringListModel *model = qobject_cast<QStringListModel*>(ballotList->model());

    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);

    QVERIFY(model->stringList().contains("test_plurality_ballot.csv"));

    ballotList->setCurrentIndex(ballotList->model()->index(0, 0));
    QTest::mouseClick(removeButton, Qt::LeftButton);
    QVERIFY(!model->stringList().contains("test_plurality_ballot.csv"));
}

QTEST_MAIN(MainWindowTest)
#include "MainWindowTest.moc"
