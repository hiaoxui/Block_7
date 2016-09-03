#ifndef DELETEDIALOG
#define DELETEDIALOG

#include <QDialog>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QLayout>

class DeleteDialog : public QDialog
{
    Q_OBJECT

public:

    DeleteDialog(QWidget *parent);
    ~DeleteDialog();

signals:

    void sendDeleteAccountName(QString);

private slots:

    void enableDeleteButton();
    void findClicked();

private:

    QPushButton *DeleteButton = 0;
    QPushButton *CancelButton = 0;

    QLineEdit *AccountName = 0;

    QLabel *InfoLabel = 0;

    void createButton();
    void createLabel();
    void createLineEdit();

    QVBoxLayout *MainLayout = 0;
    QHBoxLayout *UpLayout = 0;
    QHBoxLayout *DownLayout = 0;

};

#endif // DELETEDIALOG
