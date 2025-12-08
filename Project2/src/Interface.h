
#ifndef INTERFACE_H
#define INTERFACE_H

#include <QMainWindow>
#include <QApplication>
#include <QPushButton>
#include <QTimer>
#include <QPointer>
#include "HelpPage.h"
#include "MainWindow.h"
#include "ResultsPage.h"
#include "VotingPage.h"
#include "Input.h"
#include "STVVoting.h"
#include "VotingAlgorithm.h"

namespace Ui {
    class Interface;
}
/**
 * @brief Base interface for the system
 * 
 * ./VotingSystem to run the entire system.
 * 
 * To build the system (Must be done on CSE Lab computer or through Vole, not SSHing into a lab machine):
 * 1. If build folder exists, delete it. Create a new build folder
 * 2. cd into the build folder and run: cmake .. -DCMAKE_PREFIX_PATH="$HOME/repo-Team5/Lib/qt_linux/qt_install" -DQt6_DIR="$HOME/repo-Team5/Lib/qt_linux/qt_install/lib/cmake/Qt6"
 *     May need to change $HOME if it does not match the actual path
 * 
 *     If not on CSE Lab machine, may just be able to run cmake ..
 * 
 *  3. cd out of build folder in to repo-Team5 main folder and run: cmake --build build
 * 
 *     If this failed due to: 'Test run of "moc" executable "/home/krame965/repo-Team5/Lib/qt_linux/qt_install/libexec/moc" failed.':
 * 
 *     Run: chmod +x $HOME/repo-Team5/Lib/qt_linux/qt_install/libexec/*
 * 
 *     Verify with (should show that it is executable): ls -l $HOME/repo-Team5/Lib/qt_linux/qt_install/libexec/moc
 */
class Interface : public QMainWindow
{
    Q_OBJECT

signals:
    void finishedVoting();
    void accessHelp();
public:
    /**
     * @brief Create new Interface object
     * 
     * This object moniters the connections between the different pages
     */
    explicit Interface(QWidget* parent = nullptr);
    /**
     * @brief Delete Interface's allocated memory
     */
    ~Interface();
    /**
     * @brief Get Input class for testing
     */
    Input* getInput();

public slots:
    /**
     * @brief Set the current page to main window page
     */
    void goToMainWindow();
    /**
     * @brief Set the current page to the results page
     */
    void goToResultsPage();
    /**
     * @brief Set the current page to the voting page
     */
    void goToVoting();
    /**
     * @brief Set the current page to the help page
     */
    void goToHelpPage();
    /**
     * @brief Start the election based on info from main window
     */
    void beginVoting(std::vector<std::string> ballotFiles, bool shuffleEnabled);
    /**
     * @brief Return to the page that was open before opening the help page
     */
    void returnFromHelpPage();

private:
    /**
     * @brief ui set up and access to elements in ui
     */
    Ui::Interface* ui;
    /**
     * @brief help page object
     */
	HelpPage* helpPage;
    /**
     * @brief main window object
     */
	MainWindow* mainWindow;
    /**
     * @brief results page object
     */
	ResultsPage* resultsPage;
    /**
     * @brief voting page object
     */
	VotingPage* votingPage;
    /**
     * @brief input object
     */
    Input* input;
    /**
     * @brief indicates the last page that was opened (used for help page)
     */
	int lastPage; // 0 = mainWindow, 1 = resultsPage, 2 = voting, 3 = helpPage

};

#endif