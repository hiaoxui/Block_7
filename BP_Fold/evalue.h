#ifndef EVALUE
#define EVALUE

#include <iostream>
#include <stdlib.h>
#include <stdio.h>

#include "card.h"
#include "neuron.h"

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

void evaluef(vector<card> &q);

void bpevaluef(vector<card> &q, vector<Neuron> &BPAI, double &F1, double &FK);

#endif // EVALUE

