#ifndef CREATEDIALOG
#define CREATEDIALOG

#include <QDialog>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QLayout>

class CreateDialog : public QDialog
{
    Q_OBJECT

public:

    CreateDialog(QWidget *parent);
    ~CreateDialog();

signals:

    void sendAccountName(QString);

private slots:

    void enableCareateButton();
    void findClicked();

private:

    QPushButton *CreateButton = 0;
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

#endif // CREATEDIALOG
