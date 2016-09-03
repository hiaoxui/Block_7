#ifndef CARD
#define CARD

#include <QString>
#include <vector>
#include <time.h>
#include <random>

#include "base.h"

using namespace std;

class Card : public QLabel
{
    Q_OBJECT

public:

    virtual ~Card() {}

    friend void ShuffleCard(vector<Card*>&, vector<Card*>&, vector<Card*>&);

    Card(QWidget *parent, int aSuit, int aFace, int aNum);

    int GetNum();

    void setCard(int aSuit, int aFace);

private:

    int mSuit;
    int mFace;
    int mNum;

signals:

    void Cardclicked(int mSuit, int mFace);
    void clicked(int mSuit, int mFace);

private slots:

    void FindClicked(int mSuit, int mFace);

protected:

    void mouseReleaseEvent(QMouseEvent*);

};

#endif // CARD
