#include "VotingPage.h"
#include "ui_votingpage.h"

VotingPage::VotingPage(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::VotingPage)
{
    ui->setupUi(this);  // This loads the UI
}

VotingPage::~VotingPage()
{
    delete ui;
}