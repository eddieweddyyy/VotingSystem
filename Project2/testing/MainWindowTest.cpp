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
     * @brief Test attempting to input 0 seats and 0 ballots (should not input)
     */
    void testBothCannotBe0();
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
     * @brief Test begin voting signal sends when STV selected with shuffle enabled
     */
    void testEnableShuffleChangesSignal();
    /**
     * @brief Test begin voting signal sends when STV selected with shuffle disabled
     */
    void testDisableShuffleChangesSignal();
    
    /**
     * @brief Test that begin voting clears input (seats=0, ballot file list empty)
     */
    void testSendingSignalClearsInputs();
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

private:
    MainWindow *mainWindow;
    MessageBoxSpy *boxSpy;
};

void MainWindowTest::initTestCase()
{
    qDebug() << "=== Starting MainWindow Tests ===";
    qDebug() << "Current directory:" << QDir::currentPath();
}

void MainWindowTest::cleanupTestCase()
{
    qDebug() << "=== Finished MainWindow Tests ===";
}

void MainWindowTest::init()
{
    mainWindow = new MainWindow();
    mainWindow->show();
    boxSpy = new MessageBoxSpy();
    QTest::qWaitForWindowExposed(mainWindow);
}

void MainWindowTest::cleanup()
{
    delete mainWindow;
    delete boxSpy;
    mainWindow = nullptr;
}

void MainWindowTest::testCannotInput0Seats(){
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);

    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(0);

    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);

    QPushButton *pluralityButton = mainWindow->findChild<QPushButton*>("pluralityButton");
    QTest::mouseClick(pluralityButton, Qt::LeftButton);

    QVERIFY(boxSpy->shown);
    QCOMPARE(boxSpy->lastTitle, QString("Error"));
    QVERIFY(boxSpy->lastText.contains("seats"));

    QCOMPARE(spy.count(), 0);

    QPushButton *stvButton = mainWindow->findChild<QPushButton*>("stvVotingButton");
    QTest::mouseClick(stvButton, Qt::LeftButton);

    QCOMPARE(spy.count(), 0);
    
    qDebug() << "Cannot input 0 seats - validation prevents voting";
}

void MainWindowTest::testCannotInput0BallotFiles()
{
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(2);
    
    QPushButton *pluralityButton = mainWindow->findChild<QPushButton*>("pluralityButton");
    QTest::mouseClick(pluralityButton, Qt::LeftButton);

    QCOMPARE(spy.count(), 0);

    QPushButton *stvButton = mainWindow->findChild<QPushButton*>("stvVotingButton");
    QTest::mouseClick(stvButton, Qt::LeftButton);

    QVERIFY(boxSpy->shown);
    QCOMPARE(boxSpy->lastTitle, QString("Error"));
    QVERIFY(boxSpy->lastText.contains("ballot"));

    QCOMPARE(spy.count(), 0);
    
    qDebug() << "Cannot input 0 ballot files - validation prevents voting";
}

void MainWindowTest::testBothCannotBe0()
{
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(0);
    
    QPushButton *pluralityButton = mainWindow->findChild<QPushButton*>("pluralityButton");
    QTest::mouseClick(pluralityButton, Qt::LeftButton);
    
    QCOMPARE(spy.count(), 0);

    QPushButton *stvButton = mainWindow->findChild<QPushButton*>("stvVotingButton");
    QTest::mouseClick(stvButton, Qt::LeftButton);

    QVERIFY(boxSpy->shown);
    QCOMPARE(boxSpy->lastTitle, QString("Error"));
    QVERIFY(boxSpy->lastText.contains("seats") && boxSpy->lastText.contains("ballot"));
    
    QCOMPARE(spy.count(), 0);
    
    qDebug() << "Both seats and ballots cannot be 0 - validation prevents voting";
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
    
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(3);
    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QPushButton *pluralityButton = mainWindow->findChild<QPushButton*>("pluralityButton");
    QTest::mouseClick(pluralityButton, Qt::LeftButton);
    QCoreApplication::processEvents();

    QCOMPARE(spy.count(), 1);
    
    QList<QVariant> arguments = spy.takeFirst();
    std::string type = arguments.at(0).value<std::string>();
    QCOMPARE(QString::fromStdString(type), QString("Plurality"));
    
    qDebug() << "Plurality voting signal correct";
    
}

void MainWindowTest::testSTVVotingSignalCorrect()
{    
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    // Set up valid input
    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(2);
    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_stv_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QPushButton *stvButton = mainWindow->findChild<QPushButton*>("stvVotingButton");
    QTest::mouseClick(stvButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    // Verify signal emitted
    QCOMPARE(spy.count(), 1);
    
    // Check signal parameters
    QList<QVariant> arguments = spy.takeFirst();
    std::string type = arguments.at(0).value<std::string>();
    QCOMPARE(QString::fromStdString(type), QString("STV"));
    
    qDebug() << "STV voting signal correct";
    
}


void MainWindowTest::testEnableShuffleChangesSignal()
{
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(2);
    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_stv_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QCheckBox *shuffleCheck = mainWindow->findChild<QCheckBox*>("shuffleEnabled");
    shuffleCheck->setChecked(true);
    
    QPushButton *stvButton = mainWindow->findChild<QPushButton*>("stvVotingButton");
    QTest::mouseClick(stvButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QCOMPARE(spy.count(), 1);
    QList<QVariant> arguments = spy.takeFirst();
    bool shuffleEnabled = arguments.at(3).toBool();
    QCOMPARE(shuffleEnabled, true);
    
    qDebug() << "Enable shuffle changes signal to true";
}

void MainWindowTest::testDisableShuffleChangesSignal()
{    
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(2);
    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_stv_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QCheckBox *shuffleCheck = mainWindow->findChild<QCheckBox*>("shuffleEnabled");
    shuffleCheck->setChecked(false);
    
    QPushButton *stvButton = mainWindow->findChild<QPushButton*>("stvVotingButton");
    QTest::mouseClick(stvButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QCOMPARE(spy.count(), 1);
    QList<QVariant> arguments = spy.takeFirst();
    bool shuffleEnabled = arguments.at(3).toBool();
    QCOMPARE(shuffleEnabled, false);
    
    qDebug() << "Disable shuffle changes signal to false";
}

void MainWindowTest::testSendingSignalClearsInputs()
{
    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(3);
    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QCheckBox *shuffleCheck = mainWindow->findChild<QCheckBox*>("shuffleEnabled");
    shuffleCheck->setChecked(true);
    
    QPushButton *pluralityButton = mainWindow->findChild<QPushButton*>("pluralityButton");
    QTest::mouseClick(pluralityButton, Qt::LeftButton);

    QCOMPARE(seatInput->value(), 0);
    QVERIFY(ballotInput->text().isEmpty());
    
    qDebug() << "Signal sending test completed";
    qDebug() << "  Current seats:" << seatInput->value();
    qDebug() << "  Ballot input:" << ballotInput->text();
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
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    // Set specific seat number
    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(3);
    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QPushButton *pluralityButton = mainWindow->findChild<QPushButton*>("pluralityButton");
    QTest::mouseClick(pluralityButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QCOMPARE(spy.count(), 1);
    QList<QVariant> arguments = spy.takeFirst();
    int seats = arguments.at(1).toInt();
    QCOMPARE(seats, 3);
    
    qDebug() << "Signal contains correct seats (3)";
}

void MainWindowTest::testSignalContainsCorrectBallotFiles()
{
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(2);
    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QPushButton *pluralityButton = mainWindow->findChild<QPushButton*>("pluralityButton");
    QTest::mouseClick(pluralityButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QCOMPARE(spy.count(), 1);
    QList<QVariant> arguments = spy.takeFirst();
    std::vector<std::string> ballotFiles = arguments.at(2).value<std::vector<std::string>>();
    
    QCOMPARE(ballotFiles.size(), 1);
    QCOMPARE(QString::fromStdString(ballotFiles[0]), QString("test_plurality_ballot.csv"));
    
    qDebug() << "Signal contains correct ballot file";
}

void MainWindowTest::testSignalContainsMultipleBallotFiles()
{   
    QSignalSpy spy(mainWindow, &MainWindow::beginVotingSignal);
    
    QSpinBox *seatInput = mainWindow->findChild<QSpinBox*>("seatInput");
    seatInput->setValue(3);
    
    QLineEdit *ballotInput = mainWindow->findChild<QLineEdit*>("ballotFileInput");
    QPushButton *addButton = mainWindow->findChild<QPushButton*>("addBallotButton");
    
    ballotInput->setText("test_plurality_ballot.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    ballotInput->setText("test_plurality_ballot2.csv");
    QTest::mouseClick(addButton, Qt::LeftButton);
    
    QPushButton *stvButton = mainWindow->findChild<QPushButton*>("stvVotingButton");
    QTest::mouseClick(stvButton, Qt::LeftButton);
    QCoreApplication::processEvents();
    QCOMPARE(spy.count(), 1);
    QList<QVariant> arguments = spy.takeFirst();
    std::vector<std::string> ballotFiles = arguments.at(2).value<std::vector<std::string>>();
    
    QCOMPARE(ballotFiles.size(), 2);
    QCOMPARE(QString::fromStdString(ballotFiles[0]), QString("test_plurality_ballot.csv"));
    QCOMPARE(QString::fromStdString(ballotFiles[1]), QString("test_plurality_ballot2.csv"));
    
    qDebug() << "Signal contains multiple ballot files correctly";
}

QTEST_MAIN(MainWindowTest)
#include "MainWindowTest.moc"