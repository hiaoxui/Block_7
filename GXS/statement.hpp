//
//  statement.hpp
//  23 憋七1.1.2
//
//  Created by zhaohongying on 15/12/17.
//  Copyright © 2015年 zhaohongying. All rights reserved.
//

#ifndef statement_hpp
#define statement_hpp
#include "process.hpp"

#include <stdio.h>

using cards = vector<card>;

struct state{
    int a=0;
    cards table;//桌面
    cards *player;
    float *folded;


    vector<int> getedge();
    void play0();
    void play1();
    void play2();
    state()
    {
        a = 0;
        player = new cards[3]{cards(18,card()),cards(18,card()),cards(18,card())};
        folded = new float[3]{0, 0, 0};
    }
    ~state()
    {
        delete player;
        delete folded;
    }

    
};

struct values{
    float v[3]={0};
};



#endif /* statement_hpp */
