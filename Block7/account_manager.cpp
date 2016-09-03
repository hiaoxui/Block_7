#include "account_manager.h"

AccountManagerDialog::AccountManagerDialog(QWidget *parent):
    QDialog(parent)
{

    QLabel *AccountManagerInfo = new QLabel;
    AccountManagerInfo->setText(tr("Account Manager"));

    QListView *AccountList = new QListView;

    QPushButton *CreateAccountButton = new QPushButton;
    CreateAccountButton->setText(tr("Create"));
    connect(CreateAccountButton, SIGNAL(clicked()), this, SLOT(CreateDialogFunc()));

    QPushButton *DeleteAccountButton = new QPushButton;
    DeleteAccountButton->setText(tr("Delete"));
    connect(DeleteAccountButton, SIGNAL(clicked()), this, SLOT(DeleteDialogFunc()));

    model = new QStringListModel;
    AccountList->setModel(model);

    QVBoxLayout *AMRightLayout = new QVBoxLayout;
    AMRightLayout->addWidget(CreateAccountButton);
    AMRightLayout->addWidget(DeleteAccountButton);
    AMRightLayout->addStretch();

    QHBoxLayout *AMButtomLayout = new QHBoxLayout;
    AMButtomLayout->addWidget(AccountList);
    AMButtomLayout->addLayout(AMRightLayout);

    QVBoxLayout *AMMainLayout = new QVBoxLayout;
    AMMainLayout->addWidget(AccountManagerInfo);
    AMMainLayout->addLayout(AMButtomLayout);

    setLayout(AMMainLayout);
    setWindowTitle(tr("Account_Manager"));
}

void AccountManagerDialog::CreateDialogFunc()
{
    createDialog = new CreateDialog(this);
    connect(createDialog, SIGNAL(sendAccountName(QString)),
            this, SLOT(RecvAccountName(QString)));
    createDialog->show();
    this->close();
}

void AccountManagerDialog::RecvAccountName(QString aName)
{
    emit sendAccountName(aName);
}

void AccountManagerDialog::setList(vector<Account> &Name)
{
    for(auto iter = Name.begin(); iter != Name.end(); ++ iter)
    {
        QString temp = QString::fromStdString(iter->getName());
        QSV.push_back(temp);
        user += *(QSV.end() - 1);
    }
    model->setStringList(user);
}

void AccountManagerDialog::DeleteDialogFunc()
{
    deleteDialog = new DeleteDialog(this);
    connect(deleteDialog, SIGNAL(sendDeleteAccountName(QString)),
            this, SLOT(RecvDeleteAccountName(QString)));
    deleteDialog->show();
    this->close();
}

void AccountManagerDialog::RecvDeleteAccountName(QString aName)
{
    emit sendDeleteAccountName(aName);
}

AccountManagerDialog::~AccountManagerDialog()
{
    if(AccountManagerInfo)
        delete AccountManagerInfo;

    if(CreateAccountButton)
        delete CreateAccountButton;
    if(DeleteAccountButton)
        delete DeleteAccountButton;

    if(AccountList)
        delete AccountList;

    if(model)
        delete model;
}
