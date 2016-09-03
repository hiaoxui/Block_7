//
//  evalue.hpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/10.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#ifndef evalue_hpp
#define evalue_hpp
#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include "card.hpp"
#include "neuralnet.hpp"



int abs(int a);

bool conti(card a,card b);

int contdown(int a,vector<card>& q);

int contup(int a,vector<card>& q);

bool folded(int i,vector<card>& q);

int folded1(int i,vector<card> q,vector<card> t);

void evaluep(vector<card>& q);

void evaluep0(vector<card>& q);

void evaluep1(vector<card>& q);

void evaluep11(vector<card>& q);

void evaluept(vector<card>& q,vector<card>& t);

void evaluep2(vector<card>& q);

void nevaluep(vector<card>& q,vector<card>& t);

void evaluef(vector<card>& q);

void evaluef1(vector<card>& q);

#endif /* evalue_hpp */
