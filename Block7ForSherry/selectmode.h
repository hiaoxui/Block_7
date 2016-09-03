#ifndef SELECTMODE_H
#define SELECTMODE_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QLayout>
#include <QCheckBox>

using namespace std;

class SelectModeDialog : public QDialog
{
    Q_OBJECT

public:

    SelectModeDialog(QWidget *parent = 0);
    ~SelectModeDialog();

signals:

    void sendSelected(int, string, string, string);

private slots:

    void findClicked();
    void checkP3(bool);

private:

    QLabel *SelectLabel;
    QLabel *P1AILabel;
    QLabel *P1PlayerLabel;
    QLabel *P2AILabel;
    QLabel *P2PlayerLabel;
    QLabel *P3AILabel;
    QLabel *P3PlayerLabel;
    QLabel *P1Label;
    QLabel *P2Label;
    QLabel *P3Label;

    QLineEdit *P1LineEdit;
    QLineEdit *P2LineEdit;
    QLineEdit *P3LineEdit;

    QCheckBox *P1CheckBox;
    QCheckBox *P2CheckBox;
    QCheckBox *P3CheckBox;

    QPushButton *StartButton;
    QPushButton *CancelButton;
};

#endif // SELECTMODE_H
