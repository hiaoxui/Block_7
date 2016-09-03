#include "deletedialog.h"

DeleteDialog::DeleteDialog(QWidget *parent):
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
    DownLayout->addWidget(DeleteButton);
    DownLayout->addWidget(CancelButton);

    MainLayout->addLayout(UpLayout);
    MainLayout->addLayout(DownLayout);

    setLayout(MainLayout);
    setWindowTitle("Create Your Account");
}

void DeleteDialog::createButton()
{
    DeleteButton = new QPushButton(this);
    CancelButton = new QPushButton(this);

    DeleteButton->setText(tr("&Confirm"));
    CancelButton->setText(tr("C&ancel"));

    connect(DeleteButton, SIGNAL(clicked()), this, SLOT(findClicked()));
    connect(DeleteButton, SIGNAL(clicked()), this, SLOT(close()));
    connect(CancelButton, SIGNAL(clicked()), this, SLOT(close()));

    DeleteButton->setEnabled(false);
}

void DeleteDialog::createLabel()
{
    InfoLabel = new QLabel;
    InfoLabel->setText(tr("&Type Account Name:"));
}

void DeleteDialog::createLineEdit()
{
    AccountName = new QLineEdit;
    connect(AccountName, SIGNAL(textChanged(QString)), this, SLOT(enableDeleteButton()));
}

void DeleteDialog::enableDeleteButton()
{
    DeleteButton->setEnabled(true);
}

void DeleteDialog::findClicked()
{
    QString aName = AccountName->text();
    emit sendDeleteAccountName(aName);
}

DeleteDialog::~DeleteDialog()
{
    if(DeleteButton)
        delete DeleteButton;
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
