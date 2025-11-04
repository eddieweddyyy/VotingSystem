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

class TestMainWindow : public QObject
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
     * @brief Test inputting valid CSV Files in current directory
     */
    void testOnlyAcceptsFilesInCurrentDirectory();
    /**
     * @brief Test attempting to input non-CSV files that are in current directory
     */
    void testRejectsNonCSVFiles();
    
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
};

void TestMainWindow::initTestCase()
{
    qDebug() << "=== Starting MainWindow Tests ===";
    qDebug() << "Current directory:" << QDir::currentPath();
}

void TestMainWindow::cleanupTestCase()
{
    qDebug() << "=== Finished MainWindow Tests ===";
}

void TestMainWindow::init()
{
    mainWindow = new MainWindow();
    mainWindow->show();
    QTest::qWaitForWindowExposed(mainWindow);
}

void TestMainWindow::cleanup()
{
    delete mainWindow;
    mainWindow = nullptr;
}

void TestMainWindow::testCannotInput0Seats(){
    
}