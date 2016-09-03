#ifndef SETTINGSDIALOG_H
#define SETTINGSDIALOG_H

#include <QDialog>

namespace Ui
{
    class SettingsDialog;
}

class SettingsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SettingsDialog(QWidget *parent = 0);
    ~SettingsDialog();

signals:

    void saveSetting(QString, int);

private slots:

    void on_Select_Back_Combo_activated(const QString &arg1);

    void on_Select_AI_Combo_activated(const QString &arg1);

    void on_OK_Button_clicked();

private:
    Ui::SettingsDialog *ui;

    int Rank = 4;
    QString BackName = "";
};

#endif // SETTINGSDIALOG_H
