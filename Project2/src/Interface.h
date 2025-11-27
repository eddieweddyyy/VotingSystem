
#ifndef INTERFACE_H
#define INTERFACE_H

#include <QMainWindow>
#include <QApplication>
#include <QPushButton>
#include <QTimer>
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
    void beginVoting(std::string type, int seats, std::vector<std::string> ballotFiles, bool shuffleEnabled);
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