#ifndef EVALUE
#define EVALUE

#include <iostream>
#include <stdlib.h>
#include <stdio.h>

#include "card.h"
#include "neuron.h"
#include "deal.h"
#include "play.h"
#include "table.h"

#define C 0.8//连张系数
#define Jf 7//扣王分
#define Jp 7//出王分
#define Cp 9//龙首分
#define F 9//既扣分
#define Sf 3//扣牌压牌系数
#define Sp 1.5//出牌压牌系数

int abs(int a);

bool conti(card a, card b);

int contdown(int a, vector<card> &q);

int contup(int a, vector<card> &q);

bool folded(int i, vector<card> &q);

void evaluep(vector<card> &q);

void evaluep1(vector<card> &q);

void evaluef(vector<card> &q);

void bpevaluep(vector<card> &q);

void bpevaluef(vector<card> &q);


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

void csearch(cards &q1, cards &q2, cards &q3,
             vector<card> &t, int trn, float f[]);

int sswr(float a);

float esti2(state s, int a);

float tree(int d , state &s, int dm, int r);

values tree1(int d, state &s, int dm, int r, int turn);

#endif // EVALUE

