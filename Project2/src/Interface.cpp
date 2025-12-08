#include "Interface.h"
#include "ui_interface.h"

Interface::Interface(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::Interface)
{
    ui->setupUi(this);  // This loads the UI
    lastPage = 0;
    mainWindow = new MainWindow(this);
    resultsPage = new ResultsPage(this);
    votingPage = new VotingPage(this);
    helpPage = new HelpPage(this);
    input = new Input();

    while (ui->stackedWidget->count() > 0) {
        QWidget* w = ui->stackedWidget->widget(0);
        ui->stackedWidget->removeWidget(w);
        delete w;
    }

    ui->stackedWidget->addWidget(mainWindow);
    ui->stackedWidget->addWidget(resultsPage);
    ui->stackedWidget->addWidget(votingPage);
    ui->stackedWidget->addWidget(helpPage);

    ui->stackedWidget->setCurrentIndex(0);

    connect(mainWindow, &MainWindow::beginVotingSignal, this, &Interface::beginVoting);
    connect(ui->helpButton, &QPushButton::clicked, this, &Interface::goToHelpPage);
    connect(resultsPage, &ResultsPage::voteAgain, this, &Interface::goToMainWindow);
    connect(resultsPage, &ResultsPage::quit, qApp, &QApplication::quit);
    connect(helpPage, &HelpPage::returnToPage, this, &Interface::returnFromHelpPage);
}

Interface::~Interface()
{
    delete ui;
    delete helpPage;
    delete mainWindow;
    delete resultsPage;
    delete votingPage;
}


void Interface::goToMainWindow(){
    lastPage = 0;
    ui->stackedWidget->setCurrentIndex(0);
    }
void Interface::goToResultsPage(){
    lastPage = 1;
    ui->stackedWidget->setCurrentIndex(1);
    }
void Interface::goToVoting(){
    lastPage = 2;
    ui->stackedWidget->setCurrentIndex(2);
    }
void Interface::goToHelpPage(){
    ui->stackedWidget->setCurrentIndex(3);
    emit accessHelp();
    }
void Interface::beginVoting(std::vector<std::string> ballotFiles, bool shuffleEnabled) {
    input->loadBallots(ballotFiles);
    if (input->getSeats() == 0){
        std::string message = "Enter a valid number of seats (1 or more)";
        QMessageBox::warning(this, "Error",  QString::fromStdString(message));
        return;
    }
    goToVoting();
    STVVoting* voting = static_cast<STVVoting*>(input->getElection());
    if (voting != nullptr){
        if (shuffleEnabled){
            voting->enableShuffle();
        }
        else{
            voting->disableShuffle();
        }
    }

    QPointer<ResultsPage> safeResultsPage = resultsPage;
    QPointer<Interface> safeThis = this;

    QTimer::singleShot(100, this, [safeThis, safeResultsPage]() {

         if (!safeResultsPage) {
            qWarning() << "ResultsPage was deleted before timer fired";
            return;
        }
        Input* input = safeThis->input;

        input->runElection();
        emit safeThis->finishedVoting();
        std::string results = input->displayResults();
        safeResultsPage->setResults(results);
        safeThis->goToResultsPage();
    });
}

void Interface::returnFromHelpPage(){
    ui->stackedWidget->setCurrentIndex(lastPage);
}

Input* Interface::getInput(){
    return input;
}