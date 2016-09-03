#ifndef PLAY
#define PLAY

#include <iostream>
#include <stdlib.h>
#include <stdio.h>

#include "card.h"

#define J 0.5

void cplay(vector<card> &q, int trn, float &f);

void cfold(vector<card> &q, float &f);

int cardname();

void judge(int t[], float f1, float f2, float f3);

int folded1(int i, vector<CardForAI> q, vector<CardForAI> t);

#endif // PLAY

