//
//  play.hpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/10.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#ifndef play_hpp
#define play_hpp
#include <iostream>
#include <stdlib.h>
#include "card.hpp"
#include "table.hpp"
#include <stdio.h>

void cplay(vector<card>& q,vector<card>& t,int trn,float &f);

void cfold(vector<card>& q,float &f);

int cardname();

void play(vector<card>& q/*手牌*/,vector<card>& t/*桌面的牌*/,int trn/*出牌序号*/);

void fold(vector<card>& q,int &f);

void tplay(vector<card>& q,int trn,float& f);

//void csearch(vector<cards>& q,vector<card>& t,int trn,float &f,int dmax);

#endif /* play_hpp */
