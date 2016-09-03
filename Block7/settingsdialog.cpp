#include "settingsdialog.h"
#include "ui_settingsdialog.h"

SettingsDialog::SettingsDialog(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SettingsDialog)
{
    ui->setupUi(this);
}

SettingsDialog::~SettingsDialog()
{
    delete ui;
}

void SettingsDialog::on_Select_Back_Combo_activated(const QString &arg1)
{
    BackName = ":/back/" + arg1 + ".png";
}

void SettingsDialog::on_Select_AI_Combo_activated(const QString &arg1)
{
    if(arg1 == "Simple")
        Rank = 0;
    else if(arg1 == "Middle")
        Rank = 1;
    else if(arg1 == "Hard")
        Rank = 2;
    else
        Rank = 3;
}

void SettingsDialog::on_OK_Button_clicked()
{
    emit saveSetting(BackName, Rank);
}
