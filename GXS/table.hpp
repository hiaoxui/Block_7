//
//  table.hpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/10.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#ifndef table_hpp
#define table_hpp

#include <stdio.h>
#include <iostream>
#include <stdlib.h>
#include "card.hpp"

void ctab(vector<card>& p1,vector<card>& p2,vector<card>& p3,vector<card>& t);

void ext(vector<card>& t,vector<card>& q);

int extn(vector<card>& q);

void tabout(vector<card>& p1,vector<card>& p2,vector<card>& p3,vector<card>& t);

#endif /* table_hpp */
