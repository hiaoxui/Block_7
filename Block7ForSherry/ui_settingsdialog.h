/********************************************************************************
** Form generated from reading UI file 'settingsdialogHp3476.ui'
**
** Created by: Qt User Interface Compiler version 5.6.0
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef SETTINGSDIALOGHP3476_H
#define SETTINGSDIALOGHP3476_H

#include <QtCore/QVariant>
#include <QtWidgets/QAction>
#include <QtWidgets/QApplication>
#include <QtWidgets/QButtonGroup>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDialog>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>

QT_BEGIN_NAMESPACE

class Ui_SettingsDialog
{
public:
    QLabel *Select_AI_Label;
    QComboBox *Select_AI_Combo;
    QComboBox *Select_Back_Combo;
    QLabel *Select_Back_Label;
    QPushButton *OK_Button;
    QPushButton *Cancel_Button;

    void setupUi(QDialog *SettingsDialog)
    {
        if (SettingsDialog->objectName().isEmpty())
            SettingsDialog->setObjectName(QStringLiteral("SettingsDialog"));
        SettingsDialog->resize(233, 234);
        Select_AI_Label = new QLabel(SettingsDialog);
        Select_AI_Label->setObjectName(QStringLiteral("Select_AI_Label"));
        Select_AI_Label->setGeometry(QRect(20, 10, 121, 16));
        Select_AI_Combo = new QComboBox(SettingsDialog);
        Select_AI_Combo->setObjectName(QStringLiteral("Select_AI_Combo"));
        Select_AI_Combo->setGeometry(QRect(20, 40, 101, 22));
        Select_Back_Combo = new QComboBox(SettingsDialog);
        Select_Back_Combo->setObjectName(QStringLiteral("Select_Back_Combo"));
        Select_Back_Combo->setGeometry(QRect(20, 120, 69, 22));
        Select_Back_Label = new QLabel(SettingsDialog);
        Select_Back_Label->setObjectName(QStringLiteral("Select_Back_Label"));
        Select_Back_Label->setGeometry(QRect(20, 90, 131, 16));
        OK_Button = new QPushButton(SettingsDialog);
        OK_Button->setObjectName(QStringLiteral("OK_Button"));
        OK_Button->setGeometry(QRect(70, 190, 75, 23));
        Cancel_Button = new QPushButton(SettingsDialog);
        Cancel_Button->setObjectName(QStringLiteral("Cancel_Button"));
        Cancel_Button->setGeometry(QRect(150, 190, 75, 23));

        retranslateUi(SettingsDialog);
        QObject::connect(OK_Button, SIGNAL(clicked()), SettingsDialog, SLOT(close()));
        QObject::connect(Cancel_Button, SIGNAL(clicked()), SettingsDialog, SLOT(close()));

        QMetaObject::connectSlotsByName(SettingsDialog);
    } // setupUi

    void retranslateUi(QDialog *SettingsDialog)
    {
        SettingsDialog->setWindowTitle(QApplication::translate("SettingsDialog", "Dialog", 0));
        Select_AI_Label->setText(QApplication::translate("SettingsDialog", "Select the rank of AI", 0));
        Select_AI_Combo->clear();
        Select_AI_Combo->insertItems(0, QStringList()
         << QApplication::translate("SettingsDialog", "Simple", 0)
         << QApplication::translate("SettingsDialog", "Middle", 0)
         << QApplication::translate("SettingsDialog", "Hard", 0)
         << QApplication::translate("SettingsDialog", "Hell", 0)
        );
        Select_Back_Combo->clear();
        Select_Back_Combo->insertItems(0, QStringList()
         << QApplication::translate("SettingsDialog", "THU", 0)
         << QApplication::translate("SettingsDialog", "Xueba", 0)
         << QApplication::translate("SettingsDialog", "PKU", 0)
         << QApplication::translate("SettingsDialog", "Blue_Fly", 0)
         << QApplication::translate("SettingsDialog", "Digger", 0)
         << QApplication::translate("SettingsDialog", "Jackie Chen", 0)
         << QApplication::translate("SettingsDialog", "Yao_Ming", 0)
         << QApplication::translate("SettingsDialog", "Jay_Chou", 0)
         << QApplication::translate("SettingsDialog", "yifeng_liang", 0)
         << QApplication::translate("SettingsDialog", "situ_wang", 0)
         << QApplication::translate("SettingsDialog", "jinkela", 0)
        );
        Select_Back_Label->setText(QApplication::translate("SettingsDialog", "Select the back picture", 0));
        OK_Button->setText(QApplication::translate("SettingsDialog", "OK", 0));
        Cancel_Button->setText(QApplication::translate("SettingsDialog", "Cancel", 0));
    } // retranslateUi

};

namespace Ui {
    class SettingsDialog: public Ui_SettingsDialog {};
} // namespace Ui

QT_END_NAMESPACE

#endif // SETTINGSDIALOGHP3476_H
