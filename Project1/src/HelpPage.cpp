#include "HelpPage.h"
#include "ui_helppage.h"

HelpPage::HelpPage(QWidget* parent)
    : QWidget(parent)
    , ui(new Ui::HelpPage)
{
    ui->setupUi(this);  // This loads the UI
    connect(ui->returnButton, &QPushButton::clicked, this, &HelpPage::returnToPage);
}

HelpPage::~HelpPage()
{
    delete ui;
}