#ifndef VIEW_ACCOUNT
#define VIEW_ACCOUNT

#include <QDialog>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QLayout>

#include "account.h"

class ViewAccountDialog : public QDialog
{
    Q_OBJECT

public:

    ViewAccountDialog(QWidget *parent = 0);
    ~ViewAccountDialog();

signals:

    void sendViewAccountSignal(string);

private slots:

    void recvAccountSignal();

private:

    QLabel *ViewAccountInfo;

    QPushButton *ViewButton;
    QPushButton *CancelButton;

    QLineEdit *AccountNameLineEdit;
};

class AccountInfo : public QDialog
{
    Q_OBJECT

public:

    AccountInfo(QWidget *parent, Account anAccount);

signals:

private slots:

private:

    QLabel *NameInfo;
    QLabel *AllsInfo;
    QLabel *WinsInfo;
    QLabel *TiesInfo;
    QLabel *LosesInfo;
    QLabel *RateInfo;

    QVBoxLayout *MainLayout;

    QPushButton *OKButton;

};

#endif // VIEW_ACCOUNT
