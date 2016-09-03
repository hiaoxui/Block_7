#include "deal.h"

void cdeal(vector<card> &p1, vector<card> &p2, vector<card> &p3, int &u)
{
    int ra = 0;
    int a[54], b[54];
    int t, i, j, r = 0;
    srand(time(NULL)*u + u*ra);
    card c[54];
    for(i = 0; i < 54; i ++)
        b[i]=i;
    for(i = 0; i < 54; i ++)
    {
        a[i] = rand()%(54 - i);
        t = b[a[i]];
        for(j = a[i]; j < 53 - i; j ++)
            b[j]=b[j+1];
        a[i] = t;
        switch(a[i]/13)
        {
            case 0:c[i].shape=0;
            break;
            case 1:c[i].shape=1;
            break;
            case 2:c[i].shape=2;
            break;
            case 3:c[i].shape=3;
            break;
            case 4:c[i].shape=4;
            break;
            default:cout << "error";
        }
        if(c[i].shape == 4)
            c[i].num=0;
        else c[i].num = a[i]%13 + 1;
        c[i].no = a[i];
        if(a[i] == 6)
            r = i % 3;
    }
    u = r;
    for(i = 0; i < 18; i ++)
    {
        p1[i] = c[(3 * i) % 54];
        p2[i] = c[(3 * i + 1) % 54];
        p3[i] = c[(3 * i + 2) % 54];
    }
    ra = p1[5].no;
}

void coll(vector<card> &p)
{
    int i, j, k;
    card t;
    for(i = 0; i < 18; i ++)
    {
        t = p[i];
        for(j = 0; j < i; j ++)
        {
            if(p[i].no < p[j].no)
            {
                for(k = i; k > j; k --)
                    p[k] = p[k - 1];
                p[j] = t;
                break;
            }
        }
    }
}
