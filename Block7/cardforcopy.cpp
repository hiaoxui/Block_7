#include "cardforcopy.h"

CardForCopy::CardForCopy(int aSuit, int aFace)
{
    nSuit = aSuit;
    nFace = aFace;
    nNum = aSuit*13 + aFace;
}

CardForCopy::CardForCopy(int aNum)
{
    nSuit = aNum / 13;
    nFace = aNum % 13;
}

QString CardForCopy::ToString() const
{
    QString res;
    switch(nSuit)
    {
    case 0:res = "S";
        break;
    case 1:res = "H";
        break;
    case 2:res = "C";
        break;
    case 3:res = "D";
        break;
    case 4:res = "K";
        break;
    default:;
    }

    switch(nFace)
    {
    case 0:res += "1";
        break;
    case 1:res += "2";
        break;
    case 2:res += "3";
        break;
    case 3:res += "4";
        break;
    case 4:res += "5";
        break;
    case 5:res += "6";
        break;
    case 6:res += "7";
        break;
    case 7:res += "8";
        break;
    case 8:res += "9";
        break;
    case 9:res += "T";
        break;
    case 10:res += "J";
        break;
    case 11:res += "Q";
        break;
    case 12:res += "K";
        break;
    default:;
    }
    return res;
}

CardForCopy::CardForCopy()
{
    nSuit = 5;
    nFace = 0;
    nNum = 0;
}

void ShuffleCard(vector<CardForCopy> &P1CardsF, vector<CardForCopy> &P2CardsF,
                 vector<CardForCopy> &P3CardsF, vector<int> &jokers)
{

    int a[54], b[54];
    int t, i, j, r = 0;
    srand(time(NULL));
    CardForCopy c[54];
    for(i = 0; i < 54; ++ i)
        b[i] = i;
    for(i = 0; i < 54; ++ i){
        a[i] = rand()%(54 - i);
        t = b[a[i]];
        for(j = a[i]; j < 53 - i; ++ j)
            b[j] = b[j+1];
        a[i] = t;
        switch(a[i] / 13){
            case 0:c[i].nSuit = 0;
            break;
            case 1:c[i].nSuit = 1;
            break;
            case 2:c[i].nSuit = 2;
            break;
            case 3:c[i].nSuit = 3;
            break;
            case 4:c[i].nSuit = 4;
            break;
        }
        if(c[i].nSuit == 4)
            c[i].nFace = 0;
        else
            c[i].nFace = a[i]%13;
        c[i].nNum = a[i];
        if(a[i] == 6)
            r = i%3;
    }
    for(i = 0; i < 18; ++ i)
    {
        P1CardsF[i] = c[(3*i+r)%54];
        P2CardsF[i] = c[(3*i+r+1)%54];
        P3CardsF[i] = c[(3*i+r+2)%54];
    }

    jokers = vector<int>(3, 0);

    for(auto iter = P1CardsF.begin(); iter != P1CardsF.end(); ++ iter)
        if(iter->getSuit() == 4)
            jokers[0] += 1;
    for(auto iter = P2CardsF.begin(); iter != P2CardsF.end(); ++ iter)
        if(iter->getSuit() == 4)
            jokers[1] += 1;
    for(auto iter = P3CardsF.begin(); iter != P3CardsF.end(); ++ iter)
        if(iter->getSuit() == 4)
            jokers[2] += 1;
}

int CardForCopy::getFace()
{
    return nFace;
}

int CardForCopy::getNum()
{
    return nNum;
}

int CardForCopy::getSuit()
{
    return nSuit;
}

void addCard(int aSuit, int aFace, vector<CardForCopy>& CardsF)
{
    CardForCopy temp(aSuit, aFace);
    CardsF.push_back(temp);
}

bool delCard(int aSuit, int aFace, vector<CardForCopy>& CardsF)
{
    auto iter = CardsF.begin();
    for(;iter != CardsF.end(); ++ iter)
    {
        if ((*iter).getSuit() == aSuit && (*iter).getFace() == aFace)
        {
            CardsF.erase(iter);
            return 1;
        }
    }
    return 0;
}

void collCard(vector<CardForCopy> &CardsF)
{
    CardForCopy temp;
    for (auto iter1 = CardsF.begin(); iter1 < CardsF.end(); ++ iter1)
    {
        for(auto iter2 = iter1; iter2 < CardsF.end(); ++ iter2)
        {
            if ((iter1->getNum()) > (iter2->getNum()))
            {
                temp = *iter1;
                *iter1 = *iter2;
                *iter2 = temp;
            }
        }
    }
}
