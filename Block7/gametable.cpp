#include "gametable.h"

GameTable::GameTable(QString aBackName)
{
    cout << "Construction of GameTable started" << endl;

    BackName = aBackName;

    ShuffleCard(P1CardsF, P2CardsF, P3CardsF, Joker);

    collCard(P1CardsF);
    collCard(P2CardsF);
    collCard(P3CardsF);

    Info = new QLabel(this);

    Info->setText("Please Lead with Spade 7..");

    createMainInterface();

    cout << "Construction of GameTable ended" << endl;
}

GameTable::GameTable(vector<CardForCopy> P1CardsFC, vector<CardForCopy> P2CardsFC,
                     vector<CardForCopy> P3CardsFC, vector<CardForCopy> PlayedCardSC,
                     vector<CardForCopy>PlayedCardHC, vector<CardForCopy>PlayedCardCC,
                     vector<CardForCopy> PlayedCardDC, vector<CardForCopy> P1FoledeCardC,
                     vector<CardForCopy> P2FoldedCardC, vector<CardForCopy> P3FoldedCardC,
                     vector<int> Jokers, QString aBackName)
{
    cout << "Construction of GameTable started" << endl;

    BackName = aBackName;
    Info = new QLabel(this);

    Joker = Jokers;

    P1CardsF = P1CardsFC;
    P2CardsF = P2CardsFC;
    P3CardsF = P3CardsFC;

    PlayedCardS = PlayedCardSC;
    PlayedCardH = PlayedCardHC;
    PlayedCardC = PlayedCardCC;
    PlayedCardD = PlayedCardDC;

    P1FoldedCard = P1FoledeCardC;
    P2FoldedCard = P2FoldedCardC;
    P3FoldedCard = P3FoldedCardC;

    createMainInterface();

    cout << "Construction of GameTable ended" << endl;
}

GameTable::GameTable()
{
    this->setAutoFillBackground(true);
    QPixmap bgp_pm(":/picture/cloth.png");
    QPalette bgp_pl = this->palette();
    bgp_pl.setBrush(QPalette::Background, QBrush(bgp_pm));
    this->setPalette(bgp_pl);
}

inline void GameTable::createCenterImage(vector<CardForCopy> PlayedCard, int left)
{
    for(auto c:PlayedCard)
    {
        QString CardString = c.ToString();
        QString CardPath = ":/card/" + CardString + ".png";
        QImage *im_temp = new QImage(CardPath);
        if(c.getNum() == LastTwo[0].getNum())
            yellowize(im_temp);
        else if(c.getNum() == LastTwo[1].getNum())
            greenize(im_temp);
        QLabel *lbtemp = new QLabel(this);
        lbtemp->setPixmap(QPixmap::fromImage(*im_temp));
        lbtemp->setGeometry(QRect(left, 5 + c.getFace() * 27, 83, 126));
        lbvS.push_back(lbtemp);
        delete im_temp;
    }
}

inline void GameTable::createPushbutton()
{
    CheckFoldedCard = new QPushButton(this);
    CheckFoldedCard->setText("Check My Folded Cards");
    CheckFoldedCard->setGeometry(QRect(1100, 530, 150, 20));
    connect(CheckFoldedCard, SIGNAL(clicked()), this, SLOT(checkFoldedCard()));
}

inline void GameTable::createTriangular()
{
    for(unsigned i = 0; i < P1CardsF.size(); ++ i)
        if(isAllowed(P1CardsF[i]))
        {
            QLabel *lb_temp = new QLabel(this);
            QPixmap *pm_temp = new QPixmap(":/picture/arrow.png");
            lb_temp->setPixmap(*pm_temp);
            delete pm_temp;
            lb_temp->setGeometry(629 - P1CardsF.size() * 20 + 40 * i, 635, 30, 30);
            Tri.push_back(lb_temp);
        }
}

inline void GameTable::createMainInterface()
{
    cout << "Function of CMI started" << endl;

    createTriangular();

    this->setAutoFillBackground(true);
    QPixmap bgp_pm(":/picture/cloth.png");
    QPalette bgp_pl = this->palette();
    bgp_pl.setBrush(QPalette::Background, QBrush(bgp_pm));
    this->setPalette(bgp_pl);

    Info->setGeometry(QRect(580, 500, 200, 10));

    mpvP1 = vector<QImage*> (18, 0);
    mpvP2 = vector<QImage*> (18, 0);
    mpvP3 = vector<QImage*> (18, 0);

    createPushbutton();

    QString NP2FoldedCard = "Folded Card(s):" + QString::number(P2FoldedCard.size());
    QString NP3FoldedCard = "Folded Card(s):" + QString::number(P3FoldedCard.size());

    P2Info = new QLabel(this);
    P3Info = new QLabel(this);

    P2Info->setText(NP2FoldedCard);
    P3Info->setText(NP3FoldedCard);

    P2Info->setGeometry(QRect(75, 480, 100, 10));
    P3Info->setGeometry(QRect(1150, 480, 100, 10));

    for(unsigned i = 0; i < P1CardsF.size(); ++ i)
    {
        Card *temp = new Card(this, 0, 0, 0);
        QString path = ":/card/";
        path += (P1CardsF[i]).ToString();
        path += ".png";
        mpvP1[i] = new QImage(path);
        temp->setPixmap(QPixmap::fromImage(*mpvP1[i]));
        temp->setCard(P1CardsF[i].getSuit(), P1CardsF[i].getFace());
        temp->setGeometry(QRect(619 - P1CardsF.size() * 20 + 40 * i, 510, 83, 126));
        if(P3CardsF.size() == 18)
            connect(temp, SIGNAL(clicked(int, int)),
                     this, SLOT(First_findclicked(int, int)));
        else
            connect(temp, SIGNAL(clicked(int, int)),
                    this, SLOT(findclicked(int,int)));
        lbvP1.push_back(temp);
    }

#ifndef CanView

    for(unsigned i = 0; i < P2CardsF.size(); ++ i)
    {
        QString CardPath = BackName;
        mpvP2[i] = new QImage(":/picture/normal.png");
    }

    for(unsigned i = 0; i < P2CardsF.size(); ++ i)
    {
        QLabel *temp = new QLabel(this);
        temp->setPixmap(QPixmap::fromImage (*mpvP2[i]));
        temp->setGeometry(QRect(58, 260 - 10*P2CardsF.size() + i*15, 83, 126));
        lbvP2.push_back(temp);
    }

    for(unsigned i = 0; i < P3CardsF.size(); ++ i)
    {
        QString CardPath = ":/picture/normal.png";
        mpvP3[i] = new QImage(CardPath);
    }

    for(unsigned i = 0; i < P3CardsF.size(); ++ i)
    {
        QLabel *temp = new QLabel(this);
        temp->setPixmap(QPixmap::fromImage (*mpvP3[i]));
        temp->setGeometry(QRect(1139, 260 - 10*P3CardsF.size() + i*15, 83, 126));
        lbvP3.push_back(temp);
    }

#else

    for(size_t i = 0; i < P2CardsF.size(); ++ i)
    {
        QLabel *lb_temp = new QLabel(this);
        QString path = ":/card/";
        path += (P2CardsF[i]).ToString();
        path += ".png";
        QImage *im_temp = new QImage(path);
        lb_temp->setPixmap(QPixmap::fromImage(*im_temp));
        lb_temp->setGeometry(QRect(58, 200 - 10*P2CardsF.size() + i*25, 83, 126));
    }

    for(size_t i = 0; i < P3CardsF.size(); ++ i)
    {
        QLabel *lb_temp = new QLabel(this);
        QString path = ":/card/";
        path += (P3CardsF[i]).ToString();
        path += ".png";
        QImage *im_temp = new QImage(path);
        lb_temp->setPixmap(QPixmap::fromImage(*im_temp));
        lb_temp->setGeometry(QRect(1139, 200 - 10*P3CardsF.size() + i*25, 83, 126));
    }

#endif

    QPixmap *PmS_B = new QPixmap(QString(":/picture/S.png"));
    QPixmap *PmH_B = new QPixmap(QString(":/picture/H.png"));
    QPixmap *PmC_B = new QPixmap(QString(":/picture/C.png"));
    QPixmap *PmD_B = new QPixmap(QString(":/picture/D.png"));

    QLabel *LbS_B = new QLabel(this);
    LbS_B->setPixmap(*PmS_B);
    LbS_B->setGeometry(QRect(348, 167, 83, 126));

    QLabel *LbH_B = new QLabel(this);
    LbH_B->setPixmap(*PmH_B);
    LbH_B->setGeometry(QRect(515, 167, 83, 126));

    QLabel *LbC_B = new QLabel(this);
    LbC_B->setPixmap(*PmC_B);
    LbC_B->setGeometry(QRect(682, 167, 83, 126));

    QLabel *LbD_B = new QLabel(this);
    LbD_B->setPixmap(*PmD_B);
    LbD_B->setGeometry(QRect(849, 167, 83, 126));

    createCenterImage(PlayedCardS, 348);
    createCenterImage(PlayedCardH, 515);
    createCenterImage(PlayedCardC, 682);
    createCenterImage(PlayedCardD, 849);

    cout << "Function of CMI ended" << endl;
}

void GameTable::findclicked(int aSuit, int aFace)
{
    if(AllowToPlay())
    {
        if(PlayACard(aSuit, aFace))
        {
            HighLight(aSuit, aFace);
            emit playCard();
        }
    }
    else
    {
        if(FoldACard(aSuit, aFace))
        {
            HighLight(aSuit, aFace);
            emit playCard();
        }
    }
}

void GameTable::First_findclicked(int aSuit, int aFace)
{
    if(aSuit == 0 && aFace == 6)
        if(PlayACard(0, 6))
        {
            HighLight(aSuit, aFace);
            emit playCard();
        }
}

bool GameTable::PlayACard(int aSuit, int aFace)
{
    if(isAllowed(CardForCopy(aSuit, aFace)))
    {
        if(delCard(aSuit, aFace, P1CardsF))
        {
            switch(aSuit)
            {
            case 0 : addCard(aSuit, aFace, PlayedCardS);
                collCard(PlayedCardS);
                break;
            case 1 : addCard(aSuit, aFace, PlayedCardH);
                collCard(PlayedCardH);
                break;
            case 2 : addCard(aSuit, aFace, PlayedCardC);
                collCard(PlayedCardC);
                break;
            case 3 : addCard(aSuit, aFace, PlayedCardD);
                collCard(PlayedCardD);
                break;
            default : addCard(aSuit, aFace, P1FoldedCard);
            }
        }
        return true;
    }
    return false;
}

bool GameTable::FoldACard(int aSuit, int aFace)
{
    if(delCard(aSuit, aFace, P1CardsF))
    {
        addCard(aSuit, aFace, P1FoldedCard);
        collCard(P1FoldedCard);
        return true;
    }
    return false;
}

void GameTable::ExchangeCard()
{
    vector<CardForCopy> temp;
    swap(temp, P1CardsF);
    swap(P2CardsF, P1CardsF);
    swap(P2CardsF, P3CardsF);
    swap(temp, P3CardsF);
    swap(temp, P1FoldedCard);
    swap(P1FoldedCard, P2FoldedCard);
    swap(P2FoldedCard, P3FoldedCard);
    swap(P3FoldedCard, temp);
}

bool GameTable::isAllowed(CardForCopy toPlay)
{
    vector<CardForCopy> AllowedCard;

    int aFace;
    int aSuit;

    if(!PlayedCardS.empty())
    {
        aFace = PlayedCardS.begin()->getFace();
        aSuit = PlayedCardS.begin()->getSuit();
        if(aFace != 0)
            AllowedCard.push_back(CardForCopy(aSuit, aFace - 1));

        aFace = (PlayedCardS.end() - 1)->getFace();
        aSuit = (PlayedCardS.end() - 1)->getSuit();
        if(aFace != 12)
            AllowedCard.push_back(CardForCopy(aSuit, aFace + 1));
    }

    if(!PlayedCardH.empty())
    {
        aFace = PlayedCardH.begin()->getFace();
        aSuit = PlayedCardH.begin()->getSuit();
        if(aFace != 0)
            AllowedCard.push_back(CardForCopy(aSuit, aFace - 1));

        aFace = (PlayedCardH.end() - 1)->getFace();
        aSuit = (PlayedCardH.end() - 1)->getSuit();
        if(aFace != 12)
            AllowedCard.push_back(CardForCopy(aSuit, aFace + 1));
    }

    if(!PlayedCardC.empty())
    {
        aFace = PlayedCardC.begin()->getFace();
        aSuit = PlayedCardC.begin()->getSuit();
        if(aFace != 0)
            AllowedCard.push_back(CardForCopy(aSuit, aFace - 1));

        aFace = (PlayedCardC.end() - 1)->getFace();
        aSuit = (PlayedCardC.end() - 1)->getSuit();
        if(aFace != 12)
            AllowedCard.push_back(CardForCopy(aSuit, aFace + 1));
    }

    if(!PlayedCardD.empty())
    {
        aFace = PlayedCardD.begin()->getFace();
        aSuit = PlayedCardD.begin()->getSuit();
        if(aFace != 0)
            AllowedCard.push_back(CardForCopy(aSuit, aFace - 1));

        aFace = (PlayedCardD.end() - 1)->getFace();
        aSuit = (PlayedCardD.end() - 1)->getSuit();
        if(aFace != 12)
            AllowedCard.push_back(CardForCopy(aSuit, aFace + 1));

    }

    AllowedCard.push_back(CardForCopy(0, 6));
    AllowedCard.push_back(CardForCopy(1, 6));
    AllowedCard.push_back(CardForCopy(2, 6));
    AllowedCard.push_back(CardForCopy(3, 6));
    AllowedCard.push_back(CardForCopy(4, 0));

    for(auto iter = AllowedCard.begin(); iter != AllowedCard.end(); ++ iter)
        if((*iter).getNum() == toPlay.getNum())
            return true;

    return false;
}

bool GameTable::AllowToPlay()
{
    vector<CardForCopy> AllowedCard;

    int aFace;
    int aSuit;

    if(!PlayedCardS.empty())
    {
        aFace = PlayedCardS.begin()->getFace();
        aSuit = PlayedCardS.begin()->getSuit();
        if(aFace != 0)
            AllowedCard.push_back(CardForCopy(aSuit, aFace - 1));

        aFace = (PlayedCardS.end() - 1)->getFace();
        aSuit = (PlayedCardS.end() - 1)->getSuit();
        if(aFace != 12)
            AllowedCard.push_back(CardForCopy(aSuit, aFace + 1));
    }

    if(!PlayedCardH.empty())
    {
        aFace = PlayedCardH.begin()->getFace();
        aSuit = PlayedCardH.begin()->getSuit();
        if(aFace != 0)
            AllowedCard.push_back(CardForCopy(aSuit, aFace - 1));

        aFace = (PlayedCardH.end() - 1)->getFace();
        aSuit = (PlayedCardH.end() - 1)->getSuit();
        if(aFace != 12)
            AllowedCard.push_back(CardForCopy(aSuit, aFace + 1));
    }

    if(!PlayedCardC.empty())
    {
        aFace = PlayedCardC.begin()->getFace();
        aSuit = PlayedCardC.begin()->getSuit();
        if(aFace != 0)
            AllowedCard.push_back(CardForCopy(aSuit, aFace - 1));

        aFace = (PlayedCardC.end() - 1)->getFace();
        aSuit = (PlayedCardC.end() - 1)->getSuit();
        if(aFace != 12)
            AllowedCard.push_back(CardForCopy(aSuit, aFace + 1));
    }

    if(!PlayedCardD.empty())
    {
        aFace = PlayedCardD.begin()->getFace();
        aSuit = PlayedCardD.begin()->getSuit();
        if(aFace != 0)
            AllowedCard.push_back(CardForCopy(aSuit, aFace - 1));

        aFace = (PlayedCardD.end() - 1)->getFace();
        aSuit = (PlayedCardD.end() - 1)->getSuit();
        if(aFace != 12)
            AllowedCard.push_back(CardForCopy(aSuit, aFace + 1));
    }

    AllowedCard.push_back(CardForCopy(0, 6));
    AllowedCard.push_back(CardForCopy(1, 6));
    AllowedCard.push_back(CardForCopy(2, 6));
    AllowedCard.push_back(CardForCopy(3, 6));

    for(auto iter1 = P1CardsF.begin(); iter1 != P1CardsF.end(); ++ iter1)
        for(auto iter2 = AllowedCard.begin(); iter2 != AllowedCard.end(); ++ iter2)
            if(iter1->getNum() == iter2->getNum())
            {
                Info->setText("Please Play a Card..");
                return true;
            }

    Info->setText("Please Fold a Card..");
    return false;
}

void GameTable::checkFoldedCard()
{
    if(!P1FoldedCard.empty())
    {
        FoldedCardBox = new QFrame;

        FoldedCardBox ->setMinimumSize(200, 100);

        QPushButton *ReturnButton = new QPushButton(FoldedCardBox);
        ReturnButton->setText("Return");
        ReturnButton->setGeometry(QRect(70, 100, 60, 20));
        connect(ReturnButton, SIGNAL(clicked()), FoldedCardBox, SLOT(close()));

        for(unsigned i = 0; i < P1FoldedCard.size(); ++ i)
        {
            collCard(P1FoldedCard);
            QString CardString = P1FoldedCard[i].ToString();
            QString CardPath = ":/card/" + CardString + ".png";
            QPixmap *pmTemp = new QPixmap(CardPath);
            QLabel *lbTemp = new QLabel(FoldedCardBox);
            lbTemp->setPixmap(*pmTemp);
            lbTemp->setGeometry(i*30, 0, 83, 126);
            FoldedCardBoxL.push_back(lbTemp);
            delete pmTemp;
        }

        FoldedCardBox->show();
    }
    else
    {
        QMessageBox::information
                (this, tr(" "),
                       tr("<h2>There isn't any folded cards!</h2>"));
    }

}

void GameTable::AI_GameTable(int Mode)
{
    Cal cal(P1CardsF, P2CardsF,
            P3CardsF, PlayedCardS,
            PlayedCardH, PlayedCardC,
            PlayedCardD, P1FoldedCard,
            P2FoldedCard, P3FoldedCard);

    int Best_Num = 0;

    if(AllowToPlay())
    {
        cout << "AI_GameTable started" << endl;
        Best_Num = cal.GetBestNumP(Mode);
        PlayACard(Best_Num / 13, Best_Num % 13);
        HighLight(Best_Num / 13, Best_Num % 13);
        return;
    }else{
        Best_Num = cal.GetBestNumF(Mode);
        FoldACard(Best_Num / 13, Best_Num % 13);
        HighLight(Best_Num / 13, Best_Num % 13);
        return;
    }
}

inline void GameTable::HighLight(int aSuit, int aFace)
{
    LastTwo[1] = LastTwo[0];
    LastTwo[0] = CardForCopy(aSuit, aFace);
}

GameTable::~GameTable()
{
    cout << "Destruction of GameTable started" << endl;

    if(Info)
        delete Info;
    if(P2Info)
        delete P2Info;
    if(P3Info)
        delete P3Info;

    cout << 1 << endl;
/*
    for(auto c:mpvP1)
        delete c;
    for(auto c:mpvP2)
        delete c;
    for(auto c:mpvP3)
        delete c;
    for(auto c:lbvP1)
        delete c;
    for(auto c:lbvP2)
        delete c;
    for(auto c:lbvP3)
        delete c;
    for(auto c:lbvS)
        delete c;
    for(auto c:lbvH)
        delete c;
    for(auto c:lbvC)
        delete c;
    for(auto c:lbvD)
        delete c;
*/
    for(auto c:Tri)
        delete c;

    cout << 2 << endl;

    if(PmS_B)
        delete PmS_B;
    if(PmH_B)
        delete PmH_B;
    if(PmC_B)
        delete PmC_B;
    if(PmD_B)
        delete PmD_B;

    if(LbS_B)
        delete LbS_B;
    if(LbH_B)
        delete LbH_B;
    if(LbC_B)
        delete LbC_B;
    if(LbD_B)
        delete LbD_B;

    cout << "Destruction of GameTable ended" << endl;
}

inline void yellowize (QImage *im, QRgb newColor)
{
  for (int y = im->height()-1; y >= 0; y--)
    for (int x = im->width()-1; x >= 0; x--)
    {
      QRgb p = im->pixel(x, y);
      if (qRed(p) == 255 && qGreen(p) == 255 && qBlue(p) == 255)
        im->setPixel(x, y, newColor);
    }
}

inline void greenize (QImage *im, QRgb newColor)
{
    for (int y = im->height()-1; y >= 0; y--)
      for (int x = im->width()-1; x >= 0; x--)
      {
        QRgb p = im->pixel(x, y);
        if (qRed(p) == 255 && qGreen(p) == 255 && qBlue(p) == 255)
          im->setPixel(x, y, newColor);
      }
}
