#include "table.h"

void ctab(vector<card> &p1, vector<card> &p2, vector<card> &p3, vector<card> &t)
{//桌面
    int i;
    for(i = 0; i < 18; i ++)
    {
        t[p1[i].no] = p1[i];
        t[p2[i].no] = p2[i];
        t[p3[i].no] = p3[i];
    }
}

void ext(vector<card> &t, vector<card> &q)
{//可接的牌
    for(int j = 0; j < 4; j ++)
    {
        int l = 0;
        for(int k = 1; k < 12; k ++)
        {
            if(t[13*j + k].place == 1 && t[13*j+k-1].place == 0)
                t[13*j + k - 1].place = 3;
            if(t[13*j + k].place == 1 && t[13*j+k+1].place == 0)
                t[13*j + k + 1].place = 3;
            if(t[13*j + k].place != 1)
                l++;
        }
        if(l == 11)
            t[13*j + 6].place = 3;
    }

    for(int i = 0; i < 18; i ++)
    {
        if(q[i].no >= 0 && q[i].no < 54)
            if(t[q[i].no].place == 3)
                q[i].place = 3;
    }
}

bool extn(vector<card> &q)
{//可接牌数
    for(int i = 0; i < 18; i ++)
        if(q[i].place == 3)
            return true;
    return false;
}

int extn1(cards &q)
{
    int x = 0;
    evaluep1(q);
    for(int i = 0; i < 18; ++ i)
    {
        if((q[i].place == 3 || (q[i].place == 0 && q[i].shape == 4) )
                && q[i].mark >= Pmin)
            ++ x;
    }
    return x;
}

int foldn(cards &q)
{
    evaluef(q);
    int i, j = 0;
    for(i = 0; i < 18; ++ i)
    {
        if(q[i].place == 0 && q[i].mark >= Fmin)
            ++ j;
    }
    return j;
}

