#include "createdialog.h"

CreateDialog::CreateDialog(QWidget *parent):
    QDialog(parent)
{
    createButton();
    createLabel();
    createLineEdit();

    InfoLabel->setBuddy(AccountName);

    UpLayout = new QHBoxLayout;
    DownLayout = new QHBoxLayout;
    MainLayout = new QVBoxLayout;

    UpLayout->addWidget(InfoLabel);
    UpLayout->addWidget(AccountName);

    DownLayout->addStretch();
    DownLayout->addWidget(CreateButton);
    DownLayout->addWidget(CancelButton);

    MainLayout->addLayout(UpLayout);
    MainLayout->addLayout(DownLayout);

    setLayout(MainLayout);
    setWindowTitle("Create Your Account");
}

void CreateDialog::createButton()
{
    CreateButton = new QPushButton(this);
    CancelButton = new QPushButton(this);

    CreateButton->setText(tr("&Confirm"));
    CancelButton->setText(tr("C&ancel"));

    connect(CreateButton, SIGNAL(clicked()), this, SLOT(findClicked()));
    connect(CreateButton, SIGNAL(clicked()), this, SLOT(close()));
    connect(CancelButton, SIGNAL(clicked()), this, SLOT(close()));

    CreateButton->setEnabled(false);
}

void CreateDialog::createLabel()
{
    InfoLabel = new QLabel;
    InfoLabel->setText(tr("&Type Your Name:"));
}

void CreateDialog::createLineEdit()
{
    AccountName = new QLineEdit;
    connect(AccountName, SIGNAL(textChanged(QString)), this, SLOT(enableCareateButton()));
}

void CreateDialog::enableCareateButton()
{
    CreateButton->setEnabled(true);
}

void CreateDialog::findClicked()
{
    QString aName = AccountName->text();
    emit sendAccountName(aName);
}

CreateDialog::~CreateDialog()
{
    if(CreateButton)
        delete CreateButton;
    if(CancelButton)
        delete CancelButton;

    if(AccountName)
        delete AccountName;

    if(InfoLabel)
        delete InfoLabel;

    if(MainLayout)
        delete MainLayout;
    if(UpLayout)
        delete UpLayout;
    if(DownLayout)
        delete DownLayout;
}
