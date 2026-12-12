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
    SettingsDialog(const QString &backName, int rank, QWidget *parent = nullptr);
    ~SettingsDialog();

signals:

    void saveSetting(QString, int);

private slots:

    void on_OK_Button_clicked();

private:
    Ui::SettingsDialog *ui;

};

#endif // SETTINGSDIALOG_H
