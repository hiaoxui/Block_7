#ifndef CARD
#define CARD

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <vector>

using namespace std;

class card
{
public:
    int shape = 0;//0为黑桃，1为红桃，2为方块，3为梅花，4为王
    int num = 0;//点数，1为A，13为K
    int no = 0;//序列号，理牌用。0为黑桃A，51为梅花K，52、53为王
    int place = 0;//0为在手牌不可出，1为在桌面，2为已扣，3为在手牌且可出
    double mark = 0;//牌力点，出牌或扣牌时大者优先
};

#endif // CARD
