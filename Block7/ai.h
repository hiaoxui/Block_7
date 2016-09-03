#ifndef AI
#define AI

#include <vector>
#include <random>
#include <stdio.h>
#include <time.h>
#include <iostream>

#include "cardforcopy.h"
#include "base.h"
#include "neuron.h"

#define C 0.8
#define Jf 7
#define Jp 7
#define Cp 9
#define F 9
#define Sf 3
#define Sp 1.5

#define dmax 18
#define Fmin 8
#define Pmin 0
#define Ee 0.5
#define Ec 0.5
#define Ef 1
#define Ef1 0.5
#define Ej 0.5
#define Eu 0.3
#define J 0.5

using namespace std;

class CardForAI;
class CardForCopy;

using cards = vector<CardForAI>;

extern NeuronNet Network_P;
extern NeuronNet Network_F;

extern double King_F;
extern double A_P;
extern double King_P;
extern double A_F;

class CardForAI
{
public:

    int shape = 0;
    int num = 0;
    int no = 0;
    int place = 0;
    double mark = 0;

    CardForAI(int shape, int num, int place = 1);
    CardForAI() = default;
};

class Cal
{
private:

    vector<CardForAI> *q;
    vector<CardForAI> t;
    int turn;
    float f[3];
    vector<CardForAI> PlayedCard;

public:

    Cal(vector<CardForCopy> P1CardsFC, vector<CardForCopy> P2CardsFC,
        vector<CardForCopy> P3CardsFC, vector<CardForCopy> PlayedCardSC,
        vector<CardForCopy> PlayedCardHC, vector<CardForCopy> PlayedCardCC,
        vector<CardForCopy> PlayedCardDC, vector<CardForCopy> P1FoldedCardC,
        vector<CardForCopy> P2FoldedCardC, vector<CardForCopy> P3FoldedCardC);
    ~Cal();
    Cal(const Cal &);
    inline void Init(vector<CardForCopy> CardsFC, vector<CardForCopy> FoldedCardC, int p);

    int SimpleAIP();
    int SimpleAIF();
    int MidAIP();
    int MidAIF();
    int HighLevelP();
    int HighLevelF();
    int SuperAIP();
    int SuperAIF();

    int GetBestNumP(int Mode);
    int GetBestNumF(int Mode);
};

struct state
{
    int a = 0;
    cards table;
    cards *player;
    float *folded;


    vector<int> getedge();
    void play0();
    void play1();
    void play2();

    state()
    {
        a = 0;
        player = new cards[3]{cards(18,CardForAI()),
                cards(18,CardForAI()), cards(18,CardForAI())};
        folded = new float[3]{0, 0, 0};
    }

    ~state()
    {
        delete player;
        delete folded;
    }
};

struct values
{
    float v[3] = {0};
};

void coll(vector<CardForAI> &p);

void ctab(vector<CardForAI> &p1, vector<CardForAI> &p2,
          vector<CardForAI> &p3, vector<CardForAI> &t);

void ext(vector<CardForAI> &t, vector<CardForAI> &q);

bool extn(vector<CardForAI> &q);

int abs(int a);

bool conti(CardForAI a, CardForAI b);

int contdown(int a, vector<CardForAI> &q);

int contup(int a, vector<CardForAI> &q);

bool folded(int i, vector<CardForAI> &q);

void evaluep(vector<CardForAI> &q);

void evaluef(vector<CardForAI> &q);

void evaluep1(vector<CardForAI>& q);

void bpevaluep(vector<CardForAI> &q);

void bpevaluef(vector<CardForAI> &q);

int foldn(cards &q);

int extn1(cards &q);

void csearch(cards &q1, cards &q2, cards &q3,
             vector<CardForAI> &t, int trn, float f[]);

int sswr(float a);

float esti2(state s, int a);

float tree(int d , state &s, int dm, int r);

values tree1(int d, state &s, int dm, int r, int turn);

void cplay(vector<CardForAI> &q, int trn, float &f);

void cfold(vector<CardForAI> &q, float &f);

int folded1(int i, vector<CardForAI> q, vector<CardForAI> t);

#endif // AI
