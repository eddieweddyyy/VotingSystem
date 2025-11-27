#include "MainWindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);  // This loads the UI
    model = new QStringListModel(this);
    ui->ballotFileList->setModel(model);
    connect(ui->addBallotButton, &QPushButton::clicked, this, &MainWindow::addBallot);
    connect(ui->removeBallotButton, &QPushButton::clicked, this, &MainWindow::removeBallot);
    connect(ui->pluralityButton, &QPushButton::clicked, this, [this](){beginVoting("Plurality");});
    connect(ui->stvVotingButton, &QPushButton::clicked, this, [this](){beginVoting("STV");});
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::beginVoting(std::string type){
    bool validSeats = true;
    bool validBallots = true;
    int seats = ui->seatInput->value();
    if (seats <= 0){
        validSeats = false;
    }
    std::vector<std::string> ballotList = {};

    for (QString qstr: model->stringList()){
        std::string stdStr = qstr.toStdString();
        ballotList.push_back(stdStr);
    }

    if (ballotList.empty()){
        validBallots = false;
    }

    if(!validSeats || !validBallots){
        std::string message = "";
        if (!validSeats){
            message = "Enter a valid number of seats (1 or more)";
        }
        if (!validBallots){
            message += "\nEnter at least one ballot file";
        }

        QMessageBox::warning(this, "Error",  QString::fromStdString(message));
    }else{
        model->setStringList({});
        ui->seatInput->setValue(0);
        bool shuffleEnabled = ui->shuffleEnabled->isChecked();
        emit beginVotingSignal(type, seats, ballotList, shuffleEnabled);
    }
}

void MainWindow::addBallot(){
    QString newBallot= ui->ballotFileInput->text();
    if (newBallot.isEmpty()){
        return;
    }

    QString filePath = QDir::currentPath() + "/" + newBallot;

    if (!newBallot.toLower().endsWith(".csv")) {
        QMessageBox::warning(this, "Error", "Ballot file must be a CSV file!");
        ui->ballotFileInput->clear();
        return;
    }

    if (!QFile::exists(filePath)) {
        QMessageBox::warning(this, "Error", "Ballot file does not exist in the current directory!");
        ui->ballotFileInput->clear();
        return;
    }

    QStringList currentList = model->stringList();
    if (currentList.contains(newBallot)) {
        QMessageBox::warning(this, "Error", "Ballot file already added!");
        ui->ballotFileInput->clear();
        return;
    }
    currentList.append(newBallot);
    model->setStringList(currentList);

    ui->ballotFileInput->clear();
}

void MainWindow::removeBallot(){
    QModelIndex selectedIndex = ui->ballotFileList->currentIndex();

    // If nothing is selected, show a warning
    if (!selectedIndex.isValid()) {
        QMessageBox::warning(this, "No Selection", "Please select a ballot file to remove.");
        return;
    }

    // Get the current list and remove the selected item
    QStringList list = model->stringList();
    list.removeAt(selectedIndex.row());
    model->setStringList(list);
}