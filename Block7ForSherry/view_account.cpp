#include "view_account.h"

ViewAccountDialog::ViewAccountDialog(QWidget *parent):
    QDialog(parent)
{
    ViewAccountInfo = new QLabel;
    ViewAccountInfo->setText(tr("Type the name of your account:"));

    AccountNameLineEdit = new QLineEdit;

    QPushButton *ViewButton = new QPushButton;
    connect(ViewButton, SIGNAL(clicked()), this, SLOT(recvAccountSignal()));
    connect(ViewButton, SIGNAL(clicked()), this, SLOT(close()));
    ViewButton->setText(tr("&View"));

    QPushButton *CancelButton = new QPushButton;
    CancelButton->setText(tr("&Cancel"));
    connect(CancelButton, SIGNAL(clicked()), this, SLOT(close()));

    QHBoxLayout *VAButtomLayout = new QHBoxLayout;
    VAButtomLayout->addWidget(ViewButton);
    VAButtomLayout->addWidget(CancelButton);

    QVBoxLayout *VAMainLayout = new QVBoxLayout;
    VAMainLayout->addWidget(ViewAccountInfo);
    VAMainLayout->addWidget(AccountNameLineEdit);
    VAMainLayout->addLayout(VAButtomLayout);

    setLayout(VAMainLayout);
    setWindowTitle(tr("View_Account"));
}

AccountInfo::AccountInfo(QWidget *parent, Account anAccount):
    QDialog(parent)
{
    NameInfo = new QLabel;
    AllsInfo = new QLabel;
    WinsInfo = new QLabel;
    TiesInfo = new QLabel;
    LosesInfo = new QLabel;
    RateInfo = new QLabel;

    QString name = "The Name of the Player:      ";
    name += QString::fromStdString(anAccount.getName());
    QString alls = "The Numbers of all Games:    ";
    alls += QString::number(anAccount.getAll());
    QString wins = "The Numbers of Winned Games: ";
    wins += QString::number(anAccount.getWin());
    QString ties = "The Numbers of Tied Games:   ";
    ties += QString::number(anAccount.getTie());
    QString loses = "The Numbers of Losed Games:  ";
    loses += QString::number(anAccount.getLose());
    QString rate = "The Rate of Win:             ";
    rate += QString::number(anAccount.getRate());

    NameInfo->setText(name);
    AllsInfo->setText(alls);
    WinsInfo->setText(wins);
    TiesInfo->setText(ties);
    LosesInfo->setText(loses);
    RateInfo->setText(rate);

    OKButton = new QPushButton(tr("&OK"));
    connect(OKButton, SIGNAL(clicked()), this, SLOT(close()));

    QVBoxLayout *MainLayout = new QVBoxLayout;
    MainLayout->addWidget(NameInfo);
    MainLayout->addWidget(AllsInfo);
    MainLayout->addWidget(WinsInfo);
    MainLayout->addWidget(TiesInfo);
    MainLayout->addWidget(LosesInfo);
    MainLayout->addWidget(RateInfo);
    MainLayout->addWidget(OKButton);

    setLayout(MainLayout);
}

void ViewAccountDialog::recvAccountSignal()
{
    QString aQName = AccountNameLineEdit->text();
    string aName = aQName.toStdString();
    emit sendViewAccountSignal(aName);
}

ViewAccountDialog::~ViewAccountDialog()
{
    if(ViewAccountInfo)
        delete ViewAccountInfo;

    if(ViewButton)
        delete ViewButton;
    if(CancelButton)
        delete CancelButton;

    if(AccountNameLineEdit)
        delete AccountNameLineEdit;
}
