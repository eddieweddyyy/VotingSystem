#include "ResultsPage.h"
#include "ui_resultspage.h"

ResultsPage::ResultsPage(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::ResultsPage)
{
    ui->setupUi(this);  // This loads the UI
    connect(ui->returnButton, &QPushButton::clicked, this, &ResultsPage::voteAgain);
    connect(ui->quitButton, &QPushButton::clicked, this, &ResultsPage::quit);
}

ResultsPage::~ResultsPage()
{
    delete ui;
}
void ResultsPage::setResults(std::string results){
    ui->resultsText->setText(QString::fromStdString(results));
}