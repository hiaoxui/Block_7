#include "card.h"

Card::Card(QWidget *parent,int aSuit = 0, int aFace = 0, int aNum = 0):
    QLabel(parent)
{
    mFace = aFace;
    mSuit = aSuit;
    mNum = aNum;
    connect(this, SIGNAL(Cardclicked(int, int)), this, SLOT(FindClicked(int ,int)));
}

void Card::setCard(int aSuit, int aFace)
{
    mSuit = aSuit;
    mFace = aFace;
    mNum = aSuit * 13 + aFace;
}

int Card::GetNum()
{
    return mSuit * 13 + mFace;
}

void Card::FindClicked(int mSuit, int mFace)
{
    emit clicked(mSuit, mFace);
}

void Card::mouseReleaseEvent(QMouseEvent *evt)
{
    cout << evt;
    emit Cardclicked(mSuit, mFace);
}
