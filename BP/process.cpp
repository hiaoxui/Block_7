#include "process.h"

int process()
{
    int turn, i, k, r, curr;
    int c[3] = {0, 0, 0};
    vector<card> t(54, card());
    vector<card> q[3]{vector<card>(18, card()), vector<card>(18, card()), vector<card>(18, card())};
    for(k = 0; k < N; k ++)
    {
        turn = 0;
        float f[3] = {0, 0, 0};
        cdeal(q[0], q[1], q[2], r);
        coll(q[0]);
        coll(q[1]);
        coll(q[2]);
        for(i = 0; i < 18; i ++)
        {
            t[q[0][i].no] = q[0][i];
            t[q[1][i].no] = q[1][i];
            t[q[2][i].no] = q[2][i];
        }
        for(i = 0; i < 18; i ++)
        {
            curr = r;
            Epoch(turn, q, curr, f, t);

            curr = (r+1)%3;
            Epoch(turn, q, curr, f, t);

            curr = (r+2)%3;
            Epoch(turn, q, curr, f, t);
        }
        judge(c, f[0], f[1], f[2]);
        r += rand();
        r += k;
    }
    out << c[0] << " " << c[1] << " " << c[2] << endl;
    cout << c[0] << " " << c[1] << " " << c[2] << endl;
    Sum_Win += c[0];
    return c[1];
}

inline void Epoch(int &turn, vector<card> *q, int &curr, float *f,
                  vector<card> &t)
{
    turn ++;
    ext(t, q[curr]);
    if(extn(q[curr]))
    {
        if(curr == 0)
            evaluep(q[curr]);
   //     else
    //    {
         //   evaluep(q[curr]);
            cplay(q[curr], turn, f[curr]);
      //  }
    }
    else
    {
        //if(curr == 0)
            //evaluef(q[curr]);
      //  else
     //   {
      //      evaluef(q[curr]);
            cfold(q[curr], f[curr]);
       // }
    }
    ctab(q[0], q[1], q[2], t);
}
