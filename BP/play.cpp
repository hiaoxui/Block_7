#include "play.h"

void cplay(vector<card> &q, int trn, float &f)
{//电脑出牌
    int i;
    if(trn == 1)
    {
        for(i = 0; i < 7; i ++)
        {
            if(q[i].no == 6)
            {
                q[i].place = 1;
                break;
            }
        }
    }
    else
    {
        int pri = 0;
        for(i = 0; i < 18; i ++)
        {
            if(q[i].place == 3 || (q[i].shape == 4 && q[i].place == 0))
            {
                if(q[i].mark >= q[pri].mark)
                    pri = i;
            }
        }
        q[pri].place = 1;
        if(q[pri].shape == 4)
            f += J;
    }
}

void cfold(vector<card> &q, float &f)
{//电脑扣牌
    int i;
    int pri = 0;
    for(i = 0; i < 18; i ++)
        if(q[i].place == 0)
            if(q[i].mark >= q[pri].mark)
                pri = i;
    if(q[pri].shape != 4)
    {
        q[pri].place = 2;
        f = f + 1;
    }
    else
    {
        q[pri].place = 1;
        f = f +J;
    }
}

void judge(int t[],float f1,float f2,float f3)
{//判定胜负
    float r;
    r = (f1 + f2 + f3)/3.0;
    f1 -= r;
    f2 -= r;
    f3 -= r;
    if(f1 < 0)
        ++ t[0];
    if(f2 < 0)
        ++ t[1];
    if(f3 < 0)
        ++ t[2];
}

int folded1(int i, vector<CardForAI> q, vector<CardForAI> t)
{
    int a = 0;
    if(q[i].shape == 4)
    {
        if(q[i].place == 1)
            a = 1;
    }else{
        int j, k;
        k = q[i].shape*13 + 6;
        if(q[i].num < 6)
        {
            j = q[i].no + 1;
            while(j < k)
            {
                if(t[j].place == 2)
                {
                    a = 2;
                    break;
                }
                ++ j;
            }
        }
        if(q[i].num > 8)
        {
            j = q[i].no - 1;
            while(j > k)
            {
                if(t[j].place == 2)
                {
                    a = 2;
                    break;
                }
                -- j;
            }
        }
        if(q[i].place == 2)
            a = 2;
    }
    return a;
}
