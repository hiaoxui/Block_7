//
//  deal.hpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/10.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#ifndef deal_hpp
#define deal_hpp

#include <stdio.h>
#include <iostream>
#include <time.h>
#include <stdlib.h>
#include <random>
#include "card.hpp"

void cdeal(vector<card>& p1,vector<card>& p2,vector<card>& p3,int& r,int u);

void coll(vector<card>& p);

void deal(vector<card>& p1,vector<card>& p2,vector<card>& p3);

#endif /* deal_hpp */
