#ifndef CARDFORCOPY
#define CARDFORCOPY

#include <vector>
#include <time.h>
#include <random>
#include <QString>

using namespace std;

class CardForCopy
{

public:

    friend void ShuffleCard(vector<CardForCopy>&, vector<CardForCopy>&,
                            vector<CardForCopy>&, vector<int>&);

    CardForCopy();
    CardForCopy(int aSuit, int aFace);
    CardForCopy(int aNum);

    QString ToString() const;

    int getSuit() const;
    int getFace() const;
    int getNum() const;

private:

    int nFace = 0;
    int nSuit = 0;
    int nNum = 0;

};

void ShuffleCard(vector<CardForCopy>&, vector<CardForCopy>&,
                 vector<CardForCopy>&, vector<int>&);

void collCard(vector<CardForCopy> &CardsF);

#endif // CARDFORCOPY
