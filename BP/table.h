#ifndef TABLE
#define TABLE

#include <stdio.h>
#include <iostream>
#include <stdlib.h>

#include "card.h"

void ctab(vector<card> &p1, vector<card> &p2, vector<card> &p3, vector<card> &t);

void ext(vector<card> &t, vector<card> &q);

bool extn(vector<card> &q);

int extn1(cards &q);

int foldn(cards &q);

void evaluep1(vector<card> &q);

void evaluef(vector<card> &q);

#endif // TABLE
