//
//  gametree.hpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/17.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#ifndef gametree_hpp
#define gametree_hpp
#include "statement.hpp"
#include <stdio.h>

int sswr(float a);

void esti(state s);

float esti2(state s,int a);

void getsingle(cards& q);

values tree2(int d,state s);

float tree(int d,state& s,int dm,int r);//作弊针对性搜索

values tree1(int d,state& s,int dm,int r,int turn);

int foldn(cards& q);

int extn1(cards& q);

void processt(int c[]);

void processt2(int c[]);

void csearch(cards& q1,cards& q2,cards& q3,vector<card>& t,int trn,float f[]);

#endif /* gametree_hpp */
