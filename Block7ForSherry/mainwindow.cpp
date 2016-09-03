#include "mainwindow.h"

vector<CardForCopy> LastTwo(2, CardForCopy(100));

MainWindow::MainWindow()
{
    ifstream in("account.dll");
    Load(in, AllPlayer);
    string s = "AI_Account";
    AI_Account = new Account(s);

	if (AllPlayer.size() == 0)
	{
		AllPlayer.push_back(Account("Sherry"));
		AllPlayer.push_back(Account("AI1"));
		AllPlayer.push_back(Account("AI2"));

	}
    CurrentPlayer[0] = AllPlayer[0].getName();
    CurrentPlayer[1] = "";
    CurrentPlayer[2] = "";

    createAction();
    createMenu();
    createStatusBars();

    setWindowTitle(tr("Block 7"));
    setMinimumSize(1280, 700);

    Main_Icon = QIcon(":/picture/mainicon.ico");
    setWindowIcon(Main_Icon);

    gameTable = new GameTable();
    setCentralWidget(gameTable);
}

void MainWindow::NewGame()
{
    if(gameTable)
        delete gameTable;

    gameTable =  new GameTable(BackName);

    if(NumPlayers == 3)
        connect(gameTable, SIGNAL(playCard()), this, SLOT(P3A0()));
    if(NumPlayers == 2)
        connect(gameTable, SIGNAL(playCard()), this, SLOT(P2A1X()));
    if(NumPlayers == 1)
        connect(gameTable, SIGNAL(playCard()), this, SLOT(P1A2X()));

    setCentralWidget(gameTable);
}

void MainWindow::PlayForPlayer()
{
    gameTable->hide();

    gameTable->ExchangeCard();

    if(gameTable->P1CardsF.empty() && gameTable->P2CardsF.empty()
            && gameTable->P3CardsF.empty())
    {
	    PutBoard();
        gameTable = new GameTable();
        setCentralWidget(gameTable);
        return;
    }else{
        collCard(gameTable->P1CardsF);
        collCard(gameTable->P2CardsF);
        collCard(gameTable->P3CardsF);

        vector<CardForCopy> P1CardsFC = gameTable->P1CardsF;
        vector<CardForCopy> P2CardsFC = gameTable->P2CardsF;
        vector<CardForCopy> P3CardsFC = gameTable->P3CardsF;

        vector<CardForCopy> PlayedCardSC = gameTable->PlayedCardS;
        vector<CardForCopy> PlayedCardHC = gameTable->PlayedCardH;
        vector<CardForCopy> PlayedCardCC = gameTable->PlayedCardC;
        vector<CardForCopy> PlayedCardDC = gameTable->PlayedCardD;

        vector<CardForCopy> P1FoldedCardC = gameTable->P1FoldedCard;
        vector<CardForCopy> P2FoldedCardC = gameTable->P2FoldedCard;
        vector<CardForCopy> P3FoldedCardC = gameTable->P3FoldedCard;

        vector<int> Jokers = gameTable->Joker;

        delete gameTable;

        gameTable = new GameTable(P1CardsFC, P2CardsFC,
                                  P3CardsFC, PlayedCardSC,
                                  PlayedCardHC, PlayedCardCC,
                                  PlayedCardDC, P1FoldedCardC,
                                  P2FoldedCardC, P3FoldedCardC, Jokers, BackName);

        gameTable->AllowToPlay();

        setCentralWidget(gameTable);

        return;
    }
}

void MainWindow::P3A0()
{
    PlayForPlayer();
    connect(gameTable, SIGNAL(playCard()), this, SLOT(P3A0()));
    return;
}

void MainWindow::P2A1()
{
    PlayForPlayer();
    connect(gameTable, SIGNAL(playCard()), this, SLOT(P2A1X()));
    return;
}

void MainWindow::P2A1X()
{
    PlayForPlayer();
    connect(gameTable, SIGNAL(playCard()), this, SLOT(P2A1Y()));
    return;
}

void MainWindow::P2A1Y()
{
    gameTable->ExchangeCard();
    getAI();
    P2A1();
    return;
}

void MainWindow::P1A2()
{
    cout << "Function of P1A2 started" << endl;
    PlayForPlayer();
    cout << 1 << endl;
    connect(gameTable, SIGNAL(playCard()), this, SLOT(P1A2X()));
    cout << "Function of P1A2 ended" << endl;
    return;
}

void MainWindow::P1A2X()
{
    cout << "Function of P1A2X started" << endl;
    gameTable->ExchangeCard();
    cout << 1 << endl;
    getAI();
    cout << "Function of P1A2X ended" << endl;
    P1A2Y();
    return;
}

void MainWindow::P1A2Y()
{
    cout << "Function of P1A2Y started" << endl;
    gameTable->ExchangeCard();
    cout << 1 << endl;
    getAI();
    cout << "Function of P1A2Y ended" << endl;
    P1A2();
    return;
}

void MainWindow::createStatusBars()
{
    StatusBarLabel = new QLabel;
    StatusBarLabel->setAlignment(Qt::AlignLeft);
    StatusBarLabel->setMinimumSize(StatusBarLabel->sizeHint());

    statusBar()->addWidget(StatusBarLabel);

//    connect(gameTable, SIGNAL(modified()), this, SLOT(UpdateStatusBar()));

    UpdateStatusBar();
}

void MainWindow::UpdateStatusBar()
{
//    StatusBarLabel->setText(gameTable->CurrentStatus());
}

void MainWindow::GetAbout()
{
    QMessageBox::about
            (this, tr("About BQ"),
                   tr("<h2>BQ v1.0</h2>"
                      "<p>Copyright &copy; 2015 Room 424."
                      "<p>BQ is an interesting card game "
                      "that can be played by three or "\
                      "more people."));
}

void MainWindow::GetHelp()
{
    QMessageBox::information
            (this, tr("Help"),
                   tr("<h2>BQ's help:</h2>"
                      "<p>This is just for Sherry."
				   "<p>Some functions have been blocked."));
}

void MainWindow::SelectModeFunc()
{
    SelectModeDialog *selectMode = new SelectModeDialog;
    connect(selectMode, SIGNAL(sendSelected(int,string,string,string)),
            this, SLOT(editCurrentPlayer(int,string,string,string)));
    selectMode->show();
}

void MainWindow::editCurrentPlayer(int AIs, string p1, string p2, string p3)
{
    CurrentPlayer = vector<string>(3, "");

    if(p1 != "")
        CurrentPlayer[0] = p1;
    else
        CurrentPlayer[0] = AllPlayer[0].getName();

    if(AIs == 1)
    {
        CurrentPlayer[1] = "";
        CurrentPlayer[2] = "";
    }
    else if(AIs == 2)
    {
        CurrentPlayer[1] = p2;
        CurrentPlayer[2] = "";
    }
    else
    {
        CurrentPlayer[1] = p2;
        CurrentPlayer[2] = p3;
    }

    NumPlayers = 3 - AIs;
}

void MainWindow::AccountManagerFunc()
{
    AccountManagerDialog *accountManagerDialog = new AccountManagerDialog(0);
    connect(accountManagerDialog, SIGNAL(sendAccountName(QString)),
            this, SLOT(recvAccountName(QString)));
    connect(accountManagerDialog, SIGNAL(sendDeleteAccountName(QString)),
            this, SLOT(recvDeleteAccountName(QString)));
    accountManagerDialog->setList(AllPlayer);
    accountManagerDialog->show();
}

void MainWindow::ViewAccountFunc()
{
	/*
    ViewAccountDialog *viewAccountDialog = new ViewAccountDialog;
    connect(viewAccountDialog, SIGNAL(sendViewAccountSignal(string)),
            this, SLOT(seeAccountInfo(string)));
    viewAccountDialog->show();
	*/
	
	AccountInfo *accountInfo = new AccountInfo(0, AllPlayer[0]);
	accountInfo->show();
	return;
}

void MainWindow::createAction()
{
    NewGameAction = new QAction(tr("&New_Game"), this);
    NewGameAction->setShortcut(QKeySequence::New);
    NewGameIcon = QIcon(":/picture/newgame.png");
    NewGameAction->setIcon(NewGameIcon);
    connect(NewGameAction, SIGNAL(triggered()), this, SLOT(NewGame()));

    SelectModeAction = new QAction(tr("&Select_Mode"), this);
    SelectModeAction->setShortcut(tr("Ctrl+S"));
    ModeIcon = QIcon(":/picture/mode.png");
    SelectModeAction->setIcon(ModeIcon);
//    connect(SelectModeAction, SIGNAL(triggered()), this, SLOT(SelectModeFunc()));

    EndGameAction = new QAction(tr("&End_Game"), this);
    EndGameIcon = QIcon(":/picture/cancel.png");
    EndGameAction->setIcon(EndGameIcon);
    EndGameAction->setShortcut(tr("Ctrl+E"));
    connect(EndGameAction, SIGNAL(triggered()), this, SLOT(endFunc()));

    ExitGameAction = new QAction(tr("&Exit"), this);
    ExitIcon = QIcon(":/picture/exit.png");
    ExitGameAction->setIcon(ExitIcon);
    ExitGameAction->setShortcut(tr("Esc"));
    connect(ExitGameAction, SIGNAL(triggered()), this, SLOT(close()));

    AccountManagerAction = new QAction(tr("&Account_Manager"), this);
    AccountManagerAction->setShortcut(tr("Ctrl+C"));
    AccountIcon = QIcon(":/picture/account.png");
    AccountManagerAction->setIcon(AccountIcon);
//    connect(AccountManagerAction, SIGNAL(triggered()),
//            this, SLOT(AccountManagerFunc()));

    ViewAccountAction = new QAction(tr("&View_Account"), this);
    ViewAccountAction->setShortcut(tr("Ctrl+V"));
    ViewIcon = QIcon(":/picture/view.png");
    ViewAccountAction->setIcon(ViewIcon);
    connect(ViewAccountAction, SIGNAL(triggered()), this, SLOT(ViewAccountFunc()));

    SettingsAction = new QAction(tr("&Settings"), this);
    SettingsAction->setShortcut(tr("Alt+S"));
    SettingsIcon = QIcon(":/picture/tool.png");
    SettingsAction->setIcon(SettingsIcon);
//    connect(SettingsAction, SIGNAL(triggered()), this, SLOT(GetSettings()));

    HelpAcction = new QAction(tr("&Help"), this);
    HelpAcction->setShortcut(tr("Ctrl+H"));
    HelpIcon = QIcon(":/picture/help.png");
    HelpAcction->setIcon(HelpIcon);
    connect(HelpAcction, SIGNAL(triggered()), this, SLOT(GetHelp()));

    AboutAction = new QAction(tr("&About"), this);
    AboutAction->setShortcut(tr("Ctrl+A"));
    AboutIcon = QIcon(":/picture/about.png");
    AboutAction->setIcon(AboutIcon);
    connect(AboutAction, SIGNAL(triggered()), this, SLOT(GetAbout()));
}

void MainWindow::createMenu()
{
    gameMenu = menuBar()->addMenu(tr("&Game"));
    gameMenu->addAction(NewGameAction);
    gameMenu->addAction(SelectModeAction);
    gameMenu->addAction(EndGameAction);
    separatorAction = gameMenu->addSeparator();
    gameMenu->addAction(ExitGameAction);

    accountMenu = menuBar()->addMenu(tr("&Account"));
    accountMenu->addAction(AccountManagerAction);
    accountMenu->addAction(ViewAccountAction);

    settingsMenu = menuBar()->addMenu(tr("&Settings"));
    settingsMenu->addAction(SettingsAction);

    helpMenu = menuBar()->addMenu(tr("&Help"));
    helpMenu->addAction(HelpAcction);
    helpMenu->addAction(AboutAction);
}

void MainWindow::recvAccountName(QString aName)
{
    string AName = aName.toStdString();
    AllPlayer.push_back(Account(AName));
    ofstream ofs("account");
    saveIn(ofs, AllPlayer);
}

void MainWindow::recvDeleteAccountName(QString aName)
{
    string AName = aName.toStdString();
    for(auto iter = AllPlayer.begin(); iter != AllPlayer.end(); ++ iter)
        if(iter->getName() == AName)
        {
            AllPlayer.erase(iter);
            break;
        }
    ofstream ofs("account");
    saveIn(ofs, AllPlayer);
}

void MainWindow::seeAccountInfo(string aName)
{
    Account anAccount("temp");
    for(auto iter = AllPlayer.begin(); iter != AllPlayer.end(); ++ iter)
        if(iter->getName() == aName)
        {
            anAccount = *iter;
            AccountInfo *accountInfo = new AccountInfo(0, anAccount);
            accountInfo->show();
            return;
        }
    QMessageBox::about
            (this, tr("About BQ"),
                   tr("<p>There isn't such an account, please check your input name."));
}

void MainWindow::PutBoard()
{
    Board = new QFrame(0);

    vector<QLabel*> P1FoldedCardatLast(gameTable->P1FoldedCard.size(), 0);
    vector<QLabel*> P2FoldedCardatLast(gameTable->P2FoldedCard.size(), 0);
    vector<QLabel*> P3FoldedCardatLast(gameTable->P3FoldedCard.size(), 0);

    QLabel *P1Info = new QLabel(Board);
    QLabel *P2Info = new QLabel(Board);
    QLabel *P3Info = new QLabel(Board);

    if(CurrentPlayer[0] != "")
    {
        QString p1 = "P1(" + QString::fromStdString(CurrentPlayer[0]) + ") Folded Cards:";
        P1Info->setText(p1);
    }else{
        QString p1 = "P1(AI) Folded Cards";
        P1Info->setText(p1);
    }

    if(CurrentPlayer[1] != "")
    {
        QString p2 = "P2(" + QString::fromStdString(CurrentPlayer[1]) + ") Folded Cards:";
        P2Info->setText(p2);
    }else{
        QString p2 = "P2(AI) Folded Cards";
        P2Info->setText(p2);
    }

    if(CurrentPlayer[2] != "")
    {
        QString p3 = "P3(" + QString::fromStdString(CurrentPlayer[2]) + ") Folded Cards:";
        P3Info->setText(p3);
    }else{
        QString p3 = "P3(AI) Folded Cards";
        P3Info->setText(p3);
    }

    P1Info->setGeometry(QRect(20, 20, 200, 15));
    P2Info->setGeometry(QRect(20, 160, 200, 15));
    P3Info->setGeometry(QRect(20, 300, 200, 15));

    for(unsigned i = 0; i < gameTable->P1FoldedCard.size(); ++ i)
    {
        collCard(gameTable->P1FoldedCard);
        QString CardString = gameTable->P1FoldedCard[i].ToString();
        QString CardPath = ":/card/" + CardString + ".png";
        QPixmap *pmTemp = new QPixmap(CardPath);
        QLabel *lbTemp = new QLabel(Board);
        lbTemp->setPixmap(*pmTemp);
        lbTemp->setGeometry(20 + i*30, 20 + 15, 83, 126);
        P1FoldedCardatLast.push_back(lbTemp);
        delete pmTemp;
    }
    for(unsigned i = 0; i < gameTable->P2FoldedCard.size(); ++ i)
    {
        collCard(gameTable->P2FoldedCard);
        QString CardString = gameTable->P2FoldedCard[i].ToString();
        QString CardPath = ":/card/" + CardString + ".png";
        QPixmap *pmTemp = new QPixmap(CardPath);
        QLabel *lbTemp = new QLabel(Board);
        lbTemp->setPixmap(*pmTemp);
        lbTemp->setGeometry(20 + i*30, 160 + 15, 83, 126);
        P2FoldedCardatLast.push_back(lbTemp);
        delete pmTemp;
    }
    for(unsigned i = 0; i < gameTable->P3FoldedCard.size(); ++ i)
    {
        collCard(gameTable->P3FoldedCard);
        QString CardString = gameTable->P3FoldedCard[i].ToString();
        QString CardPath = ":/card/" + CardString + ".png";
        QPixmap *pmTemp = new QPixmap(CardPath);
        QLabel *lbTemp = new QLabel(Board);
        lbTemp->setPixmap(*pmTemp);
        lbTemp->setGeometry(20 + i*30, 300 + 15, 83, 126);
        P3FoldedCardatLast.push_back(lbTemp);
        delete pmTemp;
    }

    int allCard = (gameTable->P1FoldedCard.size() + gameTable->P2FoldedCard.size()
            + gameTable->P3FoldedCard.size())*2 - 2;

    QString p1res, p2res, p3res;
    QLabel *p1Res, *p2Res, *p3Res;
    p1Res = new QLabel(Board);
    p2Res = new QLabel(Board);
    p3Res = new QLabel(Board);

    if((gameTable->P1FoldedCard.size()*2 - gameTable->Joker[0])*3 < (unsigned)allCard)
    {
        p1res = QString::fromStdString(CurrentPlayer[0]) + " wins!";
        findAccount(CurrentPlayer[0]).iWin();
    }
    else if((gameTable->P1FoldedCard.size()*2 - gameTable->Joker[0])*3 == (unsigned)allCard)
    {
        p1res = QString::fromStdString(CurrentPlayer[0]) + " ties!";
        findAccount(CurrentPlayer[0]).iTie();
    }
    else
    {
        p1res = QString::fromStdString(CurrentPlayer[0]) + " loses!";
        findAccount(CurrentPlayer[0]).iLose();
    }
    p1Res->setText(p1res);
    p1Res->setGeometry(QRect(20, 500, 200, 15));

    if((gameTable->P2FoldedCard.size()*2 - gameTable->Joker[1])*3 < (unsigned)allCard)
    {
        p2res = QString::fromStdString(CurrentPlayer[1]) + " wins!";
        findAccount(CurrentPlayer[1]).iWin();
    }
    else if((gameTable->P2FoldedCard.size()*2 - gameTable->Joker[1])*3 == (unsigned)allCard)
    {
        p2res = QString::fromStdString(CurrentPlayer[1]) + " ties!";
        findAccount(CurrentPlayer[1]).iTie();
    }
    else
    {
        p2res = QString::fromStdString(CurrentPlayer[1]) + " loses!";
        findAccount(CurrentPlayer[1]).iLose();
    }
    p2Res->setText(p2res);
    p2Res->setGeometry(QRect(20, 515, 200, 15));

    if((gameTable->P3FoldedCard.size()*2 - gameTable->Joker[2])*3 < (unsigned)allCard)
    {
        p3res = QString::fromStdString(CurrentPlayer[2]) + " wins!";
        findAccount(CurrentPlayer[2]).iWin();
    }
    else if((gameTable->P3FoldedCard.size()*2 - gameTable->Joker[2])*3 == (unsigned)allCard)
    {
        p3res = QString::fromStdString(CurrentPlayer[2]) + " ties!";
        findAccount(CurrentPlayer[2]).iTie();
    }
    else
    {
        p3res = QString::fromStdString(CurrentPlayer[2]) + " loses!";
        findAccount(CurrentPlayer[2]).iLose();
    }
    p3Res->setText(p3res);
    p3Res->setGeometry(QRect(20, 530, 200, 15));

    QPushButton *OkButton = new QPushButton(Board);
    OkButton->setText(tr("&OK"));
    OkButton->setGeometry(QRect(100, 460, 50, 30));
    connect(OkButton, SIGNAL(clicked()), Board, SLOT(close()));

	if (AllPlayer[0].getWin() > 19)
	{
		QMessageBox::about
		(this, tr("Congratulations!"),
			tr("<p>You succeed!!!!"
			"<p>Now check the folder! A new file has been created!"));
		ofstream letter_out("Congratulations.txt", fstream::out);
		letter_out << letter_string;
	}
	else
		Board->show();
}

Account &MainWindow::findAccount(string aName)
{
    auto iter = AllPlayer.begin();
    for(; iter != AllPlayer.end(); ++ iter)
        if(iter->getName() == aName)
            return *iter;
    return *AI_Account;
}

void MainWindow::getAI()
{
    gameTable->AI_GameTable(AI_Mode);
}

void MainWindow::GetSettings()
{
    settingsDialog = new SettingsDialog;
    connect(settingsDialog, SIGNAL(saveSetting(QString,int)),
            this, SLOT(recvSetting(QString,int)));
    settingsDialog->show();
}

void MainWindow::recvSetting(QString aBackName, int aRank)
{
    BackName = aBackName;
    AI_Mode = aRank;
}

MainWindow::~MainWindow()
{
    if(StatusBarLabel)
        delete StatusBarLabel;

    if(separatorAction)
        delete separatorAction;

    if(NewGameAction)
        delete NewGameAction;
    if(SelectModeAction)
        delete SelectModeAction;
    if(EndGameAction)
        delete EndGameAction;
    if(ExitGameAction)
        delete ExitGameAction;

    if(AccountManagerAction)
        delete AccountManagerAction;
    if(ViewAccountAction)
        delete ViewAccountAction;

    if(SettingsAction)
        delete SettingsAction;

    if(HelpAcction)
        delete HelpAcction;
    if(AboutAction)
        delete AboutAction;

    if(gameMenu)
        delete gameMenu;
    if(accountMenu)
        delete accountMenu;
    if(settingsMenu)
        delete settingsMenu;
    if(helpMenu)
        delete helpMenu;

    if(gameTable)
        delete gameTable;
    if(AI_Account)
        delete AI_Account;

    ofstream ofs("account.dll");
    saveIn(ofs, AllPlayer);
}

void MainWindow::endFunc()
{
    gameTable->hide();
    delete gameTable;
    gameTable = new GameTable();
    setCentralWidget(gameTable);
}
