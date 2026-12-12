#include "settingsdialog.h"
#include "ui_settingsdialog.h"

SettingsDialog::SettingsDialog(const QString &backName, int rank, QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SettingsDialog)
{
    ui->setupUi(this);
    ui->Select_AI_Combo->setCurrentIndex(rank);
    const QString back = backName.section('/', -1).chopped(4);
    ui->Select_Back_Combo->setCurrentIndex(ui->Select_Back_Combo->findText(back));
}

SettingsDialog::~SettingsDialog()
{
    delete ui;
}

void SettingsDialog::on_OK_Button_clicked()
{
    const auto backName = ui->Select_Back_Combo->currentText();
    emit saveSetting(backName.isEmpty() ? QString() : ":/back/" + backName + ".png",
                     ui->Select_AI_Combo->currentIndex());
    accept();
}
