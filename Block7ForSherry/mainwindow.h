#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QLabel>
#include <QIcon>
#include <QAction>
#include <QStatusBar>
#include <QMenuBar>
#include <QMessageBox>
#include <QFrame>
#include <vector>

#include "selectmode.h"
#include "account_manager.h"
#include "view_account.h"
#include "gametable.h"
#include "base.h"
#include "cardforcopy.h"
#include "settingsdialog.h"

extern string letter_string;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:

    MainWindow();
    ~MainWindow();

protected:

    void closeEvect(QCloseEvent *event);

private slots:

    void editCurrentPlayer(int Players, string p1, string p2, string p3);

    void seeAccountInfo(string);

    void NewGame();

    void SelectModeFunc();

    void AccountManagerFunc();
    void ViewAccountFunc();

    void GetSettings();

    void GetHelp();
    void GetAbout();

    void UpdateStatusBar();

    void P3A0();

    void P2A1();
    void P2A1X();
    void P2A1Y();

    void P1A2();
    void P1A2X();
    void P1A2Y();

    void PlayForPlayer();

    void recvAccountName(QString aName);
    void recvDeleteAccountName(QString aName);

    void recvSetting(QString, int);
    void endFunc();

private:

    int AI_Mode = 2;
    QString BackName;

    QIcon Main_Icon;
    QIcon NewGameIcon;
    QIcon ExitIcon;
    QIcon EndGameIcon;
    QIcon SettingsIcon;
    QIcon HelpIcon;
    QIcon AboutIcon;
    QIcon ModeIcon;
    QIcon AccountIcon;
    QIcon ViewIcon;

    Account *AI_Account;

    int NumPlayers = 1;

    void createGameTable();
    void createAction();
    void createMenu();
    void createStatusBars();

    void PutBoard();

    void getAI();

    Account &findAccount(string);

    QLabel *StatusBarLabel;

    QAction *separatorAction;

    QAction *NewGameAction;
    QAction *SelectModeAction;
    QAction *EndGameAction;
    QAction *ExitGameAction;

    QAction *AccountManagerAction;
    QAction *ViewAccountAction;

    QAction *SettingsAction;

    QAction *HelpAcction;
    QAction *AboutAction;

    QMenu *gameMenu;
    QMenu *accountMenu;
    QMenu *settingsMenu;
    QMenu *helpMenu;

    GameTable *gameTable;

    vector<Account> AllPlayer;
    vector<string> CurrentPlayer{"", "", ""};

    QFrame *Board;

    SettingsDialog *settingsDialog;
};

#endif // MAINWINDOW_H
