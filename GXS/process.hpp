//
//  process.hpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/12.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#ifndef process_hpp
#define process_hpp
#include <iostream>
#include <time.h>
#include <stdlib.h>
#include <random>
#include "card.hpp"
#include "table.hpp"
#include "deal.hpp"
#include "play.hpp"
#include "evalue.hpp"
#include "greedy.hpp"
//#include "gametree.hpp"
#include <stdio.h>

//void score(float &f1,float &f2,float &f3);

void judge(int t[],float f1,float f2,float f3);

void fout(vector<card>& q);

void process(int c[]);

void processg(int c[],float para[],float prepara[]);



#endif /* process_hpp */
