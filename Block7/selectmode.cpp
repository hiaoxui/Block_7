#include "selectmode.h"

SelectModeDialog::SelectModeDialog(QWidget *parent):
    QDialog(parent)
{

    SelectLabel = new QLabel(tr("Choose"));
    P1Label = new QLabel(tr("P1"));
    P2Label = new QLabel(tr("P2"));
    P3Label = new QLabel(tr("P3"));

    P1LineEdit = new QLineEdit;
    P1LineEdit->setEnabled(true);

    P2LineEdit = new QLineEdit;
    P2LineEdit->setEnabled(true);

    P3LineEdit = new QLineEdit;
    P3LineEdit->setEnabled(true);

    P1CheckBox = new QCheckBox(tr("AI"));
    P1CheckBox->setChecked(false);
    P1CheckBox->setEnabled(false);
    connect(P1CheckBox, SIGNAL(toggled(bool)), P1LineEdit, SLOT(setDisabled(bool)));

    P2CheckBox = new QCheckBox(tr("AI"));
    P2CheckBox->setChecked(false);
    connect(P2CheckBox, SIGNAL(toggled(bool)), P2LineEdit, SLOT(setDisabled(bool)));
    connect(P2CheckBox, SIGNAL(toggled(bool)), this, SLOT(checkP3(bool)));

    P3CheckBox = new QCheckBox(tr("AI"));
    P3CheckBox->setChecked(false);
    connect(P3CheckBox, SIGNAL(toggled(bool)), P3LineEdit, SLOT(setDisabled(bool)));

    StartButton = new QPushButton(tr("OK"));
    connect(StartButton, SIGNAL(clicked()), this, SLOT(close()));
    connect(StartButton, SIGNAL(clicked()), this, SLOT(findClicked()));

    CancelButton = new QPushButton(tr("Cancel"));
    connect(CancelButton, SIGNAL(clicked()), this, SLOT(close()));

    QHBoxLayout *P1Layout = new QHBoxLayout;
    QHBoxLayout *P2Layout = new QHBoxLayout;
    QHBoxLayout *P3Layout = new QHBoxLayout;

    P1Layout->addWidget(P1Label);
    P1Layout->addWidget(P1CheckBox);
    P1Layout->addWidget(P1LineEdit);

    P2Layout->addWidget(P2Label);
    P2Layout->addWidget(P2CheckBox);
    P2Layout->addWidget(P2LineEdit);

    P3Layout->addWidget(P3Label);
    P3Layout->addWidget(P3CheckBox);
    P3Layout->addWidget(P3LineEdit);

    QHBoxLayout *ButtomLayout = new QHBoxLayout;
    ButtomLayout->addWidget(StartButton);
    ButtomLayout->addWidget(CancelButton);

    QVBoxLayout *MainLayout = new QVBoxLayout;
    MainLayout->addLayout(P1Layout);
    MainLayout->addLayout(P2Layout);
    MainLayout->addLayout(P3Layout);
    MainLayout->addLayout(ButtomLayout);

    setLayout(MainLayout);
    setWindowTitle(tr("Select_Mode"));

}

void SelectModeDialog::findClicked()
{
    int AIs = 0;

    if(P2CheckBox->isChecked())
        ++ AIs;
    if(P3CheckBox->isChecked())
        ++ AIs;

    string P1Name = P1LineEdit->text().toStdString();
    string P2Name = P2LineEdit->text().toStdString();
    string P3Name = P3LineEdit->text().toStdString();

    emit sendSelected(AIs, P1Name, P2Name, P3Name);
}

void SelectModeDialog::checkP3(bool checked)
{
    P3CheckBox->setChecked(checked);
    P3CheckBox->setEnabled(!checked);
}

SelectModeDialog::~SelectModeDialog()
{
    if(SelectLabel)
        delete SelectLabel;
    if(P1AILabel)
        delete P1AILabel;
    if(P1PlayerLabel)
        delete P1PlayerLabel;
    if(P2AILabel)
        delete P2AILabel;
    if(P2PlayerLabel)
        delete P2PlayerLabel;
    if(P3AILabel)
        delete P3AILabel;
    if(P3PlayerLabel)
        delete P3PlayerLabel;
    if(P1Label)
        delete P1Label;
    if(P2Label)
        delete P2Label;
    if(P3Label)
        delete P3Label;

    if(P1LineEdit)
        delete P1LineEdit;
    if(P2LineEdit)
        delete P2LineEdit;
    if(P3LineEdit)
        delete P3LineEdit;

    if(P1CheckBox)
        delete P1CheckBox;
    if(P2CheckBox)
        delete P2CheckBox;
    if(P3CheckBox)
        delete P3CheckBox;
    if(StartButton)
        delete StartButton;
    if(CancelButton)
        delete CancelButton;
}
