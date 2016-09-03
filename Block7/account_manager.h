#ifndef ACCOUNT_MANAGER
#define ACCOUNT_MANAGER

#include <QDialog>
#include <QString>
#include <QListView>
#include <QStringListModel>

#include "createdialog.h"
#include "deletedialog.h"
#include "account.h"
#include "account.h"

class QLabel;
class QListView;
class QPushButton;

class AccountManagerDialog : public QDialog
{
    Q_OBJECT

public:

    AccountManagerDialog(QWidget *parent);
    void setList(vector<Account> &Name);
    ~AccountManagerDialog();

signals:

    void sendAccountName(QString);
    void sendDeleteAccountName(QString);

private slots:

    void RecvAccountName(QString aName);
    void RecvDeleteAccountName(QString aName);
    void CreateDialogFunc();
    void DeleteDialogFunc();

private:

    QStringList user;
    QLabel *AccountManagerInfo;

    QPushButton *CreateAccountButton;
    QPushButton *DeleteAccountButton;

    QListView *AccountList;

    vector<QString> QSV;

    CreateDialog *createDialog = 0;
    DeleteDialog *deleteDialog = 0;

    QStringListModel *model;

};

#endif // ACCOUNT_MANAGER

