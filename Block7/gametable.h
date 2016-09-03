#ifndef GAMETABLE
#define GAMETABLE

#include <vector>
#include <random>
#include <QLabel>
#include <QPixmap>
#include <QImage>
#include <QString>
#include <QPushButton>
#include <QFrame>
#include <QMessageBox>
#include <QPalette>

#include "card.h"
#include "base.h"
#include "cardforcopy.h"
#include "ai.h"

//#define CanView

using namespace std;

class GameTable : public QFrame
{
    Q_OBJECT

public:

    GameTable(QString aBackName);
    GameTable(vector<CardForCopy>, vector<CardForCopy>, vector<CardForCopy>,
              vector<CardForCopy>, vector<CardForCopy>, vector<CardForCopy>,
              vector<CardForCopy>, vector<CardForCopy>, vector<CardForCopy>,
              vector<CardForCopy>, vector<int>, QString aBackName);
    GameTable();

    bool isAllowed(CardForCopy toPlay);

    bool AllowToPlay();

public:

    vector<int> Joker = vector<int>(3, 0);

    vector<CardForCopy> P1CardsF = (vector<CardForCopy>(18, CardForCopy(0, 0)));
    vector<CardForCopy> P2CardsF = (vector<CardForCopy>(18, CardForCopy(0, 0)));
    vector<CardForCopy> P3CardsF = (vector<CardForCopy>(18, CardForCopy(0, 0)));

    vector<CardForCopy> PlayedCardS;
    vector<CardForCopy> PlayedCardH;
    vector<CardForCopy> PlayedCardC;
    vector<CardForCopy> PlayedCardD;

    vector<CardForCopy> P1FoldedCard;
    vector<CardForCopy> P2FoldedCard;
    vector<CardForCopy> P3FoldedCard;

    ~GameTable();

    void ExchangeCard();

    void AI_GameTable(int Mode);

private:

    QString BackName;

    vector<QImage*> mpvP1;
    vector<QImage*> mpvP2;
    vector<QImage*> mpvP3;

    vector<Card*> lbvP1;
    vector<QLabel*> lbvP2;
    vector<QLabel*> lbvP3;
    vector<QLabel*> lbvS;
    vector<QLabel*> lbvH;
    vector<QLabel*> lbvC;
    vector<QLabel*> lbvD;

    vector<QLabel*> Tri;

    QPushButton *CheckFoldedCard;

    QLabel *Info = 0;

    QLabel *P2Info = 0;
    QLabel *P3Info = 0;

    QImage *PmS_B = 0;
    QImage *PmH_B = 0;
    QImage *PmC_B = 0;
    QImage *PmD_B = 0;

    QLabel *LbS_B = 0;
    QLabel *LbH_B = 0;
    QLabel *LbC_B = 0;
    QLabel *LbD_B = 0;

    bool PlayACard(int, int);
    bool FoldACard(int, int);

    inline void createPushbutton();
    inline void createCenterImage(vector<CardForCopy> PlayedCard, int left);
    inline void createMainInterface();
    inline void createTriangular();
    inline void HighLight(int, int);

    QFrame *FoldedCardBox = 0;
    vector<QLabel *> FoldedCardBoxL;

signals:

    void playCard();

private slots:

    void findclicked(int aSuit, int aFace);
    void First_findclicked(int aSuit, int aFace);
    void checkFoldedCard();

};

inline void yellowize (QImage *im, QRgb newColor = qRgb(255, 255, 50));
inline void greenize (QImage *im, QRgb newColor = qRgb(100, 255, 100));

#endif // GAMETABLE
