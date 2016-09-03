#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QLayout>
#include <QCheckBox>

namespace Ui
{
    class SettingsDialog;
}

class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    SettingsDialog(QWidget *parent = 0);
    ~SettingsDialog();

signals:

    void saveSetting(QString, int);

private slots:

    void on_Select_Back_Combo_activated(QString arg1);

    void on_Select_AI_Combo_activated(QString arg1);

    void on_OK_Button_clicked();

private:

    int Rank = 4;
    QString BackName = "";
};

#endif // SETTINGSDIALOG_H
