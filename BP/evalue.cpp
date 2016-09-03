#include "evalue.h"

const float markss[128] =
{
    -600/*////0////*/,
    0,
    -102,
    0,
    -201,
    100,
    0,
    0,
    -300/*8*/,
    50,
    2,
    300,
    0,
    75,
    0,
    0,
    -400/*/16/*/,
    3,
    -52,
    250,
    -101,
    200,
    199,
    500,
    0/*24*/,
    25,
    -26,
    275,
    0,
    49,
    0,
    0,
    -500/*//32//*/,
    -50,
    -100,
    198,
    -151,
    150,
    149,
    450,
    -200/*40*/,
    99,
    98,
    400,
    97,
    399,
    398,
    700,
    0/*/48/*/,
    -25,
    -75,
    225,
    -125,
    175,
    174,
    475,
    0/*56*/,
    1,
    -51,
    249,
    0,
    24,
    0,
    0,
    -600/*///64///*/,
    -98,
    -148,
    153,
    -199,
    102,
    101,
    401,
    -249/*72*/,
    53,
    52,
    350,
    51,
    349,
    348,
    650,
    -299/*/80/*/,
    8,
    7,
    306,
    6,
    305,
    304,
    604,
    5/*88*/,
    303,
    302,
    603,
    301,
    602,
    601,
    900,
    0/*//96//*/,
    -74,
    -124,
    176,
    -174,
    127,
    126,
    426,
    -224/*104*/,
    78,
    77,
    378,
    76,
    377,
    376,
    675,
    0/*/112/*/,
    -49,
    -99,
    201,
    -149,
    152,
    151,
    451,
    0/*120*/,
    -23,
    -24,
    603,
    0,
    4,
    0,
    0
};

int abs(int a)
{
    return a > 0 ? a:-a;
}

bool conti(card a, card b)
{
    if(a.shape == b.shape)
    {
        if(a.num < 7 && ( b.num == a.num - 1 || a.num == 1 ))
            return true;
        else if(a.num > 7 && (b.num == a.num + 1 || a.num == 13))
            return true;
        else if(a.num == 7 && abs(a.num - b.num) == 1)
            return true;
        else
            return false;
    }
    else
        return false;
}

int contdown(int a, vector<card> &q)
{
    int n = 0;
    for(int i = a - 1; i >= 0; -- i)
    {
        if(q[i].num == q[i+1].num - 1 && q[i].shape == q[i+1].shape)
            ++ n;
        else
            break;
    }
    return n;
}

int contup(int a, vector<card> &q)
{
    int n = 0;
    for(int i = a + 1; i < 18; ++ i)
    {
        if(q[i].num == q[i-1].num + 1 && q[i].shape == q[i-1].shape)
            n++;
        else
            break;
    }
    return n;
}

bool folded(int i, vector<card> &q)
{
    bool a = false;
    int j;
    if(q[i].num < 7)
    {
        j = i + 1;
        while(q[j].shape == q[i].shape && q[j].num < 7)
        {
            if(q[j].place == 2)
            {
                a = true;
                break;
            }
            ++ j;
        }
    }
    if(q[i].num > 7)
    {
        j = i - 1;
        while(q[j].shape == q[i].shape && q[j].num > 7)
        {
            if(q[j].place == 2)
            {
                a = true;
                break;
            }
            -- j;
        }
    }
    return a;
}

void evaluep(vector<card> &q)
{
    int i, j;
    for(i = 0; i < 18; ++ i)
    {
        float r = 0, s = 0;
        int p = 0;
        //q[i].mark = 0;
        if(q[i].place == 3 && q[i].num <= 7)
        {
            j = i - 1;
            while(q[j].shape == q[i].shape && q[j].place == 0 && j >= 0)
            {
                if(conti(q[i], q[j]))
                    r=r+C;
                else
                {
                    r+=7+q[j].num-q[i].num;
                }
                //r+=7+q[j].num-q[i].num;
                p ++;
                j --;
            }
            //if(contdown(i,q)==p) q[i].mark=Cp;
            //else  q[i].mark+=(Sp*s+abs(7-q[i].num)+r);
        }
        if(q[i].place == 3 && q[i].num >= 7)
        {
            j = i + 1;
            while(q[j].shape == q[i].shape && q[j].place == 0 && j < 18)
            {
                if(conti(q[i], q[j]))
                    r = r + C;
                else
                {
                    r += 7 + q[i].num - q[j].num;
                }
                //r+=7+q[i].num-q[j].num;
                p ++;
                j ++;
            }
            //if(contup(i,q)==p) q[i].mark=Cp;
            //else  q[i].mark+=(Sp*s+abs(7-q[i].num)+r);
        }
        q[i].mark = Sp*s + abs(7 - q[i].num) + r;
        if(q[i].shape == 4 && q[i].place == 0)
            q[i].mark = Jp;
    }
}

void evaluep1(vector<card> &q)
{
        int i, j, m;
    for(i = 0; i < 18; ++ i)
    {
        int k = 1, l = 1;
        if(q[i].place == 3)
        {
            q[i].mark = 0;
            if(q[i].num <= 7)
            {
                m = i - 1;
                for(j = q[i].num - 1; j > 0; -- j)
                {
                    if(m<0 || q[m].place == 2) break;
                    k *= 2;
                    if(q[m].shape == q[i].shape && q[m].place != 2)
                    {
                        if(q[m].num == j)
                        {
                            k += 1;
                            -- m;
                        }
                    }
                }
                q[i].mark += markss[k];
                //cout<<k<<" ";
                //q[i].outp();
            }
            if(q[i].num >= 7)
            {
                m = i + 1;
                for(j = q[i].num + 1; j < 14; ++ j)
                {
                    if(m>17 || q[m].place == 2) break;
                    l *= 2;
                    if(q[m].shape == q[i].shape && q[m].place != 2)
                    {
                        if(q[m].num == j)
                        {
                            l += 1;
                            ++ m;
                        }
                    }
                }
                q[i].mark += markss[l];
                //cout<<l<<" ";
                //q[i].outp();
            }
        }
        else if(q[i].place == 0 && q[i].shape == 4)
            q[i].mark = markss[1];
    }
}

void evaluef(vector<card> &q)
{
    int i, j;
    for(i = 0; i < 18; i ++)
    {
        float r = 0;
        if(q[i].place == 0)
        {
            if(folded(i,q))
            {
                q[i].mark=F;
                continue;
            }
            if(q[i].shape == 4)
            {
                q[i].mark = Jf;
                continue;
            }
            if(q[i].num < 7)
            {
                j = i - 1;
                while(q[j].shape == q[i].shape && j >= 0)
                {
                    r ++;
                    j --;
                }
                q[i].mark = Sf * (float)(q[i].num-r-1)/(float)(r+1);
            }
            if(q[i].num > 7)
            {
                j = i + 1;
                while(q[j].shape == q[i].shape && j < 18)
                {
                    r ++;
                    j ++;
                }
                q[i].mark = Sf*(float)(13-q[i].num-r)/(float)(r+1);
            }
            q[i].mark += abs(7 - q[i].num);
        }
    }
}
/*
void bpevaluep(vector<card> &q, vector<Neuron> &BPAI, double &F1, double &FK)
{
    int i, j;
    for(i = 0; i < 18; ++ i)
    {
        if(q[i].shape == 4)
            q[i].mark = FK;
        else
        {
            if(q[i].place == 3)
            {
                if(q[i].num == 7)
                {
                    vector<double> setIn(12, 0);
                    if(q[j].shape == q[i].shape && q[j].num != 7 &&
                            q[j].place == 0)
                    {
                        if(q[j].num < 7)
                            setIn[q[j].num - 1] = 1;
                        else
                            setIn[q[j].num - 2] = 1;
                    }
                    BPAI[5].Calculate(setIn, q[i].mark);
                }

                if(q[i].num == 6)
                {
                    vector<double> setIn(q[i].num - 1, 0);
                    for(j = 0; j < 18; ++ j)
                        if(q[j].shape == q[i].shape && q[j].num < q[i].num &&
                                q[j].place == 0)
                            setIn[q[i].num - q[j].num - 1] = 1;
                    BPAI[6 - q[i].num].Calculate(setIn, q[i].mark);
                }

                if(q[i].num == 5)
                {
                    vector<double> setIn(q[i].num - 1, 0);
                    for(j = 0; j < 18; ++ j)
                        if(q[j].shape == q[i].shape && q[j].num < q[i].num &&
                                q[j].place == 0)
                            setIn[q[i].num - q[j].num - 1] = 1;
                    BPAI[6 - q[i].num].Calculate(setIn, q[i].mark);
                }

                if(q[i].num == 4)
                {
                    vector<double> setIn(q[i].num - 1, 0);
                    for(j = 0; j < 18; ++ j)
                        if(q[j].shape == q[i].shape && q[j].num < q[i].num &&
                                q[j].place == 0)
                            setIn[q[i].num - q[j].num - 1] = 1;
                    BPAI[6 - q[i].num].Calculate(setIn, q[i].mark);
                }

                if(q[i].num == 3)
                {
                    vector<double> setIn(q[i].num - 1, 0);
                    for(j = 0; j < 18; ++ j)
                        if(q[j].shape == q[i].shape && q[j].num < q[i].num &&
                                q[j].place == 0)
                            setIn[q[i].num - q[j].num - 1] = 1;
                    BPAI[6 - q[i].num].Calculate(setIn, q[i].mark);
                }

                if(q[i].num == 2)
                {
                    vector<double> setIn(q[i].num - 1, 0);
                    for(j = 0; j < 18; ++ j)
                        if(q[j].shape == q[i].shape && q[j].num < q[i].num &&
                                q[j].place == 0)
                            setIn[q[i].num - q[j].num - 1] = 1;
                    BPAI[6 - q[i].num].Calculate(setIn, q[i].mark);
                }

                if(q[i].num == 1 || q[i].num == 13)
                    q[i].mark = F1;

                if(q[i].num == 8)
                {
                    vector<double> setIn(13 - q[i].num, 0);
                    for(j = 0; j < 18; ++ j)
                        if(q[j].shape == q[i].shape && q[j].num > q[i].num &&
                                q[j].place == 0)
                            setIn[q[j].num - q[i].num - 1] = 1;
                    BPAI[q[i].num - 8].Calculate(setIn, q[i].mark);
                }

                if(q[i].num == 9)
                {
                    vector<double> setIn(13 - q[i].num, 0);
                    for(j = 0; j < 18; ++ j)
                        if(q[j].shape == q[i].shape && q[j].num > q[i].num &&
                                q[j].place == 0)
                            setIn[q[j].num - q[i].num - 1] = 1;
                    BPAI[q[i].num - 8].Calculate(setIn, q[i].mark);
                }

                if(q[i].num == 10)
                {
                    vector<double> setIn(13 - q[i].num, 0);
                    for(j = 0; j < 18; ++ j)
                        if(q[j].shape == q[i].shape && q[j].num > q[i].num &&
                                q[j].place == 0)
                            setIn[q[j].num - q[i].num - 1] = 1;
                    BPAI[q[i].num - 8].Calculate(setIn, q[i].mark);
                }

                if(q[i].num == 11)
                {
                    vector<double> setIn(13 - q[i].num, 0);
                    for(j = 0; j < 18; ++ j)
                        if(q[j].shape == q[i].shape && q[j].num > q[i].num &&
                                q[j].place == 0)
                            setIn[q[j].num - q[i].num - 1] = 1;
                    BPAI[q[i].num - 8].Calculate(setIn, q[i].mark);
                }

                if(q[i].num == 12)
                {
                    vector<double> setIn(13 - q[i].num, 0);
                    for(j = 0; j < 18; ++ j)
                        if(q[j].shape == q[i].shape && q[j].num > q[i].num &&
                                q[j].place == 0)
                            setIn[q[j].num - q[i].num - 1] = 1;
                    BPAI[q[i].num - 8].Calculate(setIn, q[i].mark);
                }
            }
        }
    }
}

void bpevaluep(vector<card> &q)
{
    int i, j, k;

    for(i = 0; i < 18; ++ i)
    {
        if(q[i].num == 7)
        {
            vector<double> setIn(6, 0);
            for(j = 0; j < 18; ++ j)
                if(q[j].shape == q[i].shape && q[j].num != 7 &&
                        q[j].place == 0)
                {
                    if(q[j].num < 7)
                        setIn[q[j].num - 1] += 0.5;
                    else
                        setIn[13 - q[j].num] += 0.5;
                }
            Neuron_V7P.Calculate(setIn, q[i].mark);
        }

        if(q[i].shape == 4)
            q[i].mark = FKP;

        if(q[i].num == 1 || q[i].num == 13)
            q[i].mark = F1P;
    }

    for(j = 0; j < 4; ++ j)
    {
        vector<double> up(5, 0), down(5, 0);

        for(i = 0; i < 18; ++ i)
        {
            if(q[i].place == 3 && q[i].shape == j)
            {
                if(q[i].num < 6)
                    down[q[i].num - 1] = 1;
                else if(q[i].num > 8)
                    up[13 - q[i].num] = 1;
            }
        }

        vector<double> out_up = Network.Calculate(up);
        vector<double> out_down = Network.Calculate(down);

        for(k = 0; k < 18; ++ k)
        {
            if(q[k].place == 3 && q[k].shape == j)
            {
                if(q[k].num < 7)
                    q[k].mark = out_down[q[k].num - 2];
                else if(q[k].num > 7)
                    q[k].mark = out_up[12 - q[k].num];
            }
        }
    }
}


void bpevaluef(vector<card> &q)
{
    int i, j;
    for(i = 0; i < 18; ++ i)
    {
        if(q[i].shape == 4)
            q[i].mark = FKF;
        else
        {
            if(q[i].num == 6)
            {
                vector<double> setIn(q[i].num - 1, 0);
                for(j = 0; j < 18; ++ j)
                    if(q[j].shape == q[i].shape && q[j].num < q[i].num &&
                            q[j].place == 0)
                        setIn[q[i].num - q[j].num - 1] = 1;
                BPAIF[6 - q[i].num].Calculate(setIn, q[i].mark);
            }

            if(q[i].num == 5)
            {
                vector<double> setIn(q[i].num - 1, 0);
                for(j = 0; j < 18; ++ j)
                    if(q[j].shape == q[i].shape && q[j].num < q[i].num &&
                            q[j].place == 0)
                        setIn[q[i].num - q[j].num - 1] = 1;
                BPAIF[6 - q[i].num].Calculate(setIn, q[i].mark);
            }

            if(q[i].num == 4)
            {
                vector<double> setIn(q[i].num - 1, 0);
                for(j = 0; j < 18; ++ j)
                    if(q[j].shape == q[i].shape && q[j].num < q[i].num &&
                            q[j].place == 0)
                        setIn[q[i].num - q[j].num - 1] = 1;
                BPAIF[6 - q[i].num].Calculate(setIn, q[i].mark);
            }

            if(q[i].num == 3)
            {
                vector<double> setIn(q[i].num - 1, 0);
                for(j = 0; j < 18; ++ j)
                    if(q[j].shape == q[i].shape && q[j].num < q[i].num &&
                            q[j].place == 0)
                        setIn[q[i].num - q[j].num - 1] = 1;
                BPAIF[6 - q[i].num].Calculate(setIn, q[i].mark);
            }

            if(q[i].num == 2)
            {
                vector<double> setIn(q[i].num - 1, 0);
                for(j = 0; j < 18; ++ j)
                    if(q[j].shape == q[i].shape && q[j].num < q[i].num &&
                            q[j].place == 0)
                        setIn[q[i].num - q[j].num - 1] = 1;
                BPAIF[6 - q[i].num].Calculate(setIn, q[i].mark);
            }

            if(q[i].num == 1 || q[i].num == 13)
                q[i].mark = F1F;

            if(q[i].num == 8)
            {
                vector<double> setIn(13 - q[i].num, 0);
                for(j = 0; j < 18; ++ j)
                    if(q[j].shape == q[i].shape && q[j].num > q[i].num &&
                            q[j].place == 0)
                        setIn[q[j].num - q[i].num - 1] = 1;
                BPAIF[q[i].num - 8].Calculate(setIn, q[i].mark);
            }

            if(q[i].num == 9)
            {
                vector<double> setIn(13 - q[i].num, 0);
                for(j = 0; j < 18; ++ j)
                    if(q[j].shape == q[i].shape && q[j].num > q[i].num &&
                            q[j].place == 0)
                        setIn[q[j].num - q[i].num - 1] = 1;
                BPAIF[q[i].num - 8].Calculate(setIn, q[i].mark);
            }

            if(q[i].num == 10)
            {
                vector<double> setIn(13 - q[i].num, 0);
                for(j = 0; j < 18; ++ j)
                    if(q[j].shape == q[i].shape && q[j].num > q[i].num &&
                            q[j].place == 0)
                        setIn[q[j].num - q[i].num - 1] = 1;
                BPAIF[q[i].num - 8].Calculate(setIn, q[i].mark);
            }

            if(q[i].num == 11)
            {
                vector<double> setIn(13 - q[i].num, 0);
                for(j = 0; j < 18; ++ j)
                    if(q[j].shape == q[i].shape && q[j].num > q[i].num &&
                            q[j].place == 0)
                        setIn[q[j].num - q[i].num - 1] = 1;
                BPAIF[q[i].num - 8].Calculate(setIn, q[i].mark);
            }

            if(q[i].num == 12)
            {
                vector<double> setIn(13 - q[i].num, 0);
                for(j = 0; j < 18; ++ j)
                    if(q[j].shape == q[i].shape && q[j].num > q[i].num &&
                            q[j].place == 0)
                        setIn[q[j].num - q[i].num - 1] = 1;
                BPAIF[q[i].num - 8].Calculate(setIn, q[i].mark);
            }
        }
    }
}
*/

void bpevaluep(vector<card>& q)
{
    int i, j;

    vector<vector<double> > SetIn_Down(4, vector<double>(6, 0));
    vector<vector<double> > SetIn_Up(4, vector<double>(6, 0));
    vector<vector<double> > SetIn_7(4, vector<double>(6, 0));

    for(i = 0; i < 18; ++ i)
    {
        if(q[i].place == 0 && q[i].shape != 4)
        {
            if(q[i].num < 7)
            {
                SetIn_Down[q[i].shape][q[i].num - 1] += 1;
            }
            else if(q[i].num > 7)
            {
                SetIn_Up[q[i].shape][13 - q[i].num] += 1;
            }
        }
    }

    for(i = 0; i < 4; ++ i)
    {
        for(j = 0; j < 6; ++ j)
        {
            SetIn_7[i][j] = (SetIn_Down[i][j] + SetIn_Up[i][j])/2;
        }
    }

    vector<double> Res_Down_0 = Network_P.Calculate(SetIn_Down[0]);
    vector<double> Res_Down_1 = Network_P.Calculate(SetIn_Down[1]);
    vector<double> Res_Down_2 = Network_P.Calculate(SetIn_Down[2]);
    vector<double> Res_Down_3 = Network_P.Calculate(SetIn_Down[3]);

    vector<double> Res_Up_0 = Network_P.Calculate(SetIn_Up[0]);
    vector<double> Res_Up_1 = Network_P.Calculate(SetIn_Up[1]);
    vector<double> Res_Up_2 = Network_P.Calculate(SetIn_Up[2]);
    vector<double> Res_Up_3 = Network_P.Calculate(SetIn_Up[3]);

    vector<double> Res_7_0 = Network_P.Calculate(SetIn_7[0]);
    vector<double> Res_7_1 = Network_P.Calculate(SetIn_7[1]);
    vector<double> Res_7_2 = Network_P.Calculate(SetIn_7[2]);
    vector<double> Res_7_3 = Network_P.Calculate(SetIn_7[3]);

    vector<vector<double> > Res_Down{Res_Down_0, Res_Down_1, Res_Down_2, Res_Down_3};
    vector<vector<double> > Res_Up{Res_Up_0, Res_Up_1, Res_Up_2, Res_Up_3};
    vector<vector<double> > Res_7{Res_7_0, Res_7_1, Res_7_2, Res_7_3};

    for(i = 0; i < 18; ++ i)
    {
        if(q[i].shape == 4)
        {
            q[i].mark = King_P;
            continue;
        }

        if(q[i].num == 1 || q[i].num == 13)
            q[i].mark = A_P;

        if(q[i].place == 3)
        {
            if(q[i].num < 7)
                q[i].mark = Res_Down[q[i].shape][q[i].num - 2];
            else if(q[i].num > 7)
                q[i].mark = Res_Up[q[i].shape][12 - q[i].num];
            else if(q[i].num == 7)
                q[i].mark = Res_7[q[i].shape][5];
        }
    }
}

void bpevaluef(vector<card>& q)
{
    int i;

    vector<vector<double> > SetIn_Down(4, vector<double>(5, 0));
    vector<vector<double> > SetIn_Up(4, vector<double>(5, 0));

    for(i = 0; i < 18; ++ i)
        if(q[i].place == 0 && q[i].shape != 4)
        {
            if(q[i].num < 6)
            {
                SetIn_Down[q[i].shape][q[i].num - 1] += 1;
            }
            else if(q[i].num > 8)
            {
                SetIn_Up[q[i].shape][13 - q[i].num] += 1;
            }
        }

    vector<double> Res_Down_0 = Network_F.Calculate(SetIn_Down[0]);
    vector<double> Res_Down_1 = Network_F.Calculate(SetIn_Down[1]);
    vector<double> Res_Down_2 = Network_F.Calculate(SetIn_Down[2]);
    vector<double> Res_Down_3 = Network_F.Calculate(SetIn_Down[3]);

    vector<double> Res_Up_0 = Network_F.Calculate(SetIn_Up[0]);
    vector<double> Res_Up_1 = Network_F.Calculate(SetIn_Up[1]);
    vector<double> Res_Up_2 = Network_F.Calculate(SetIn_Up[2]);
    vector<double> Res_Up_3 = Network_F.Calculate(SetIn_Up[3]);

    vector<vector<double> > Res_Down{Res_Down_0, Res_Down_1, Res_Down_2, Res_Down_3};
    vector<vector<double> > Res_Up{Res_Up_0, Res_Up_1, Res_Up_2, Res_Up_3};

    for(i = 0; i < 18; ++ i)
    {
        if(q[i].shape == 4)
        {
            q[i].mark = King_F;
            continue;
        }

        if(q[i].place == 0)
        {
            if(q[i].num < 7 && q[i].num != 1)
                q[i].mark = Res_Down[q[i].shape][q[i].num - 2];
            else if (q[i].num > 7 && q[i].num != 13)
                q[i].mark = Res_Up[q[i].shape][12 - q[i].num];
            else
                q[i].mark = A_F;
        }
    }

}


void csearch(cards &q1, cards &q2, cards &q3,
             vector<card> &t, int trn, float f[])
{
    if(trn == 1)
    {
        cplay(q1, trn, f[0]);
        return;
    }
    int r = trn % 3;
    ext(t, q1);
    state s;
    s.table = t;
    s.player[0] = q1;
    s.player[1] = q2;
    s.player[2] = q3;
    for(int w = 0; w < 3; ++ w)
        s.folded[w] = f[w];
    tree1(dmax, s, dmax, r, trn);
    if(extn(q1) != 0)
    {
        int x = 0;
        for(int w = 0; w < 18; ++ w)
        {
            if(s.player[0][w].place == 10)
            {
                ++ x;
                q1[w].place = 1;
                if(s.player[0][w].shape == 4)
                    f[0] += J;
                break;
            }
        }
        if(x == 0)
        {
            evaluep1(q1);
            cplay(q1, trn, f[0]);
        }
    }else{
        int x = 0;
        for(int w = 0; w < 18; ++ w)
        {
            if(s.player[0][w].place == 10)
            {
                ++ x;
                if(s.player[0][w].shape == 4)
                {
                    f[0] += 0.5;
                    q1[w].place = 1;
                }else{
                    f[0] += 1;
                    q1[w].place = 2;
                }
                break;
            }
        }
        if(x == 0)
        {
            evaluef(q1);
            cfold(q1, f[0]);
        }
    }
}

int sswr(float a)
{
    int b;
    b = a;
    if(a - b >= 0.5)
        return b + 1;
    else
        return b;
}

float esti2(state s, int a)
{
    int e = 0, c = 0, f = 0, f1 = 0, j = 0, u = 0;
    int i;
    float v;
    for(i = 0; i < 18; ++ i)
    {
        if(s.player[a][i].place == 3)
        {
            ++ e;
            if(s.player[a][i].num <= 7)
                c += contdown(i, s.player[a]);
            if(s.player[a][i].num >= 7)
                c += contup(i, s.player[a]);
        }
        if(s.player[a][i].place == 0)
        {
            if(s.player[a][i].shape == 4)
                ++ j;
            else
                ++ u;
        }
        if(s.player[a][i].place == 2)
            f1 += (7 - abs(7-s.player[a][i].num));
        f += folded1(i, s.player[a], s.table);
    }
    v = Ee*e + Ec*c - Ef*f - Ej*j - Eu*u;
    return v;
}

float tree(int d ,state &s, int dm, int r)
{
    cout << 1 << endl;
    int d1;
    if(d == 0)
    {
        float w = esti2(s, 0) - 0.5*esti2(s, 1) - 0.5*esti2(s, 2);
        if(w > 0)
            return 10000;
        else
            return w;
    }else{
        cout << 2 << endl;
        d1 = d - 1;
        int i, k, l = 0;
        state s1;
        float maxv = -10000, maxl = -2;
        cout << 3 << endl;
        ext(s.table, s.player[0]);
        if(extn(s.player[0]) != 0)
        {
            cout << 4 << endl;
            k = extn1(s.player[0]);
            cout << 5.005 << endl;
            if(k == 0)
                return esti2(s, 0) - 0.5*esti2(s, 1) - 0.5*esti2(s, 2);
            else
            {
                float val[k];
                cout << 5 << endl;
                for(i = 0; i < k; ++ i)
                {
                    cout << 5.05 << endl;
                    val[i] = -10000000;
                    cout << 5.1 << endl;
                }
                cout << 6 << endl;
                for(i = 0; i < 18; ++ i)
                {
                    cout << "for" << endl;
                    s1 = s;
                    if((s1.player[0][i].place == 3 ||
                        (s1.player[0][i].place == 0 && s1.player[0][i].shape == 4)) &&
                            s1.player[0][i].mark >= Pmin)
                    {
                        cout << 7 << endl;
                        s1.player[0][i].place = 1;
                        if(s1.player[0][i].shape == 4)
                            s1.folded[0] += J;
                        ctab(s1.player[0], s1.player[1], s1.player[2], s1.table);
                        cout << 8 << endl;

                        if(r != 1)
                        {
                            ext(s1.table, s1.player[1]);
                            cout << 9 << endl;
                            if(extn(s1.player[1]) != 0)
                            {
                                evaluep1(s1.player[1]);
                                cout << 10 << endl;
                                cplay(s1.player[1], 2, s1.folded[1]);
                            }else{
                                evaluef(s1.player[1]);
                                cout << 11 << endl;
                                cfold(s1.player[1], s1.folded[1]);
                            }
                            ctab(s1.player[0], s1.player[1], s1.player[2], s1.table);
                            cout << 12 << endl;
                        }

                        if(r == 0)
                        {
                            ext(s1.table, s1.player[2]);
                            if(extn(s1.player[2]) != 0)
                            {
                                cout << 13 << endl;
                                evaluep1(s1.player[2]);
                                cplay(s1.player[2], 2, s1.folded[2]);
                            }else{
                                cout << 14 << endl;
                                evaluef(s1.player[2]);
                                cfold(s1.player[2], s1.folded[2]);
                            }
                            ctab(s1.player[0], s1.player[1], s1.player[2], s1.table);
                        }

                        val[l] = tree(d1, s1, 100, r);
                        cout << 15 << endl;
                        ++ l;
                    }
                }
                for(i = 0; i < k; ++ i)
                {
                    if(val[i] >= maxv)
                    {
                        maxv = val[i];
                        cout << 16 << endl;
                        if(d == dm)
                            maxl = i;
                    }
                }
                if(d == dm)
                {
                    int j = 0;
                    for(i = 0; i < 18; ++ i)
                    {
                        if((s.player[0][i].place == 3 ||
                            (s.player[0][i].place == 0 && s.player[0][i].shape == 4)) &&
                                s.player[0][i].mark >= Pmin)
                            ++ j;
                        cout << 17 << endl;
                        if(j == maxl + 1)
                        {
                            s.player[0][i].place = 10;
                            cout << 18 << endl;
                            break;
                        }
                    }
                }
            }
        }else{
            evaluef(s.player[0]);
            cout << 19 << endl;
            if(foldn(s.player[0]) == 0)
                return esti2(s, 0) - 0.5*esti2(s, 1) - 0.5*esti2(s, 2);
            else
            {
                k = foldn(s.player[0]);
                cout << 20 << endl;
                float val[k];
                cout << 20.5 << endl;
                for(i = 0; i < k; ++ i)
                    val[i] = -10000000;
                for(i = 0; i < 18; ++ i)
                {
                    s1 = s;
                    if(s1.player[0][i].place == 0 && s1.player[0][i].mark >= Fmin)
                    {
                        s1.player[0][i].place = 2;
                        cout << 21 << endl;
                        if(s1.player[0][i].shape == 4)
                            s1.folded[0] += J;
                        else
                            s1.folded[0] += 1;
                        ctab(s1.player[0], s1.player[1], s1.player[2], s1.table);
                        cout << 22<< endl;

                        if(r != 1)
                        {
                            ext(s1.table, s1.player[1]);
                            if(extn(s1.player[1]) != 0)
                            {
                                cout << 23 << endl;
                                evaluep1(s1.player[1]);
                                cplay(s1.player[1], 2, s1.folded[1]);
                            }else{
                                evaluef(s1.player[1]);
                                cout << 24 << endl;
                                cfold(s1.player[1], s1.folded[1]);
                            }
                            ctab(s1.player[0], s1.player[1], s1.player[2], s1.table);
                        }

                        if(r == 0)
                        {
                            ext(s1.table, s1.player[2]);
                            cout << 25 << endl;
                            if(extn(s1.player[2]) != 0)
                            {
                                evaluep1(s1.player[2]);
                                cplay(s1.player[2], 2, s1.folded[2]);
                            }else{
                                evaluef(s1.player[2]);
                                cout << 26 << endl;
                                cfold(s1.player[2], s1.folded[2]);
                            }
                            cout << 27 << endl;
                            ctab(s1.player[0], s1.player[1], s1.player[2],s1.table);
                        }

                        val[l] = tree(d1, s1, 100, r);
                        cout << 28 << endl;
                        ++ l;
                    }
                }
                for(i = 0; i < k; ++ i)
                {
                    if(val[i] >= maxv)
                    {
                        maxv = val[i];
                        cout << 29 << endl;
                        if(d == dm)
                        {
                            maxl = i;
                        }
                    }
                }
                if(d == dm)
                {
                    int j = 0;
                    for(i = 0; i < 18; ++ i)
                    {
                        cout << 30 << endl;
                        if(s.player[0][i].place == 0 && s.player[0][i].mark >= Fmin)
                            ++ j;
                        if(j == maxl + 1)
                        {
                            s.player[0][i].place = 10;
                            cout << 31 << endl;
                            break;
                        }
                    }
                }
            }
        }
        cout << 32 << endl;
        return maxv;
    }
}

values tree1(int d, state &s, int dm, int r, int turn)
{
    int d1;
    state s1;
    int t1;
    if(d == 0 || turn == 55)
    {
        s1 = s;
        for(t1 = turn; t1 < 55; t1 ++)
        {
            ext(s1.table, s1.player[r]);
            if(extn(s1.player[r]) != 0)
            {
                evaluep1(s1.player[r]);
                cplay(s1.player[r], t1, s1.folded[r]);
            }else{
                evaluef(s1.player[r]);
                cfold(s1.player[r], s1.folded[r]);
            }
            ctab(s1.player[0], s1.player[1], s1.player[2], s1.table);
            r = (r + 1)%3;
        }
        values v;
        v.v[0] = -s1.folded[0] + 0.5*(s1.folded[1] + s1.folded[2]);
        v.v[1] = -s1.folded[1] + 0.5*(s1.folded[2] + s1.folded[0]);
        v.v[2] = -s1.folded[2] + 0.5*(s1.folded[0] + s1.folded[1]);
        return v;
    }else{
        d1 = d - 1;
        t1 = turn + 1;
        int i, k, l = 0, m;
        values maxv;
        float maxl = -2;
        maxv.v[r] = -100000;
        ext(s.table, s.player[r]);
        s1 = s;
        if(extn(s1.player[r]) != 0)
        {
            evaluep1(s1.player[r]);
            k = extn1(s1.player[r]) > 0;
            m = k > 0 ? k:1;
            vector<values> val(m, values());

            if(k == 0)
            {
                cplay(s1.player[r], 2, s1.folded[r]);
                ctab(s1.player[0], s1.player[1], s1.player[2], s1.table);
                val[0] = tree1(d1, s1, dmax, (r + 1) % 3, t1);
            }else{
                for(i = 0; i < 18; i ++)
                {
                    if((s1.player[r][i].place == 3 ||
                        (s1.player[0][i].place == 0 && s1.player[0][i].shape == 4))
                            &&s1.player[r][i].mark >= Pmin)
                    {
                        s1.player[r][i].place = 1;
                        if(s1.player[r][i].shape == 4)
                            s1.folded[r] += J;
                        ctab(s1.player[0], s1.player[1], s1.player[2], s1.table);
                        val[l] = tree1(d1, s1, dmax,(r + 1) % 3, t1);
                        l ++;
                    }
                }
            }
            for(i = 0; i < m; i ++)
            {
                if(val[i].v[r] >= maxv.v[r])
                {
                    maxv = val[i];
                    if(d == dm)
                        maxl = i;
                }
            }
            if(d == dm)
            {
                int j = 0;
                for(i = 0; i < 18; i ++)
                {
                    if((s.player[r][i].place == 3 ||
                        (s.player[r][i].place == 0 && s.player[r][i].shape == 4))
                            &&s.player[r][i].mark >= Pmin)
                        j ++;
                    if(j == maxl + 1)
                    {
                        s.player[r][i].place = 10;
                        break;
                    }
                }
            }
        }else{
            evaluef(s1.player[r]);
            k = foldn(s1.player[r]);
            m = k > 0 ? k:1;
            vector<values> val(m, values());

            if(foldn(s1.player[r]) == 0)
            {
                cfold(s1.player[r], s1.folded[r]);
                ctab(s1.player[0], s1.player[1], s1.player[2], s1.table);
                val[0] = tree1(d1, s1, dmax, (r + 1) % 3, t1);
            }else{
                for(i = 0; i < 18; i ++)
                {
                    if(s1.player[r][i].place == 0 && s1.player[r][i].mark >= Fmin)
                    {
                        s1.player[r][i].place = 2;
                        if(s1.player[r][i].shape == 4)
                            s1.folded[r] += J;
                        else
                            s1.folded[r] += 1;
                        ctab(s1.player[0], s1.player[1], s1.player[2], s1.table);
                        val[l] = tree1(d1, s1, dmax, (r + 1) % 3, t1);
                        s1.player[r][i].place = 0;
                        l ++;
                    }
                }
            }
            for(i = 0; i < m; i ++)
            {
                if(val[i].v[r] >= maxv.v[r])
                {
                    maxv = val[i];
                    if(d == dm)
                    {
                        maxl = i;
                    }
                }
            }
            if(d == dm)
            {
                int j = 0;
                for(i = 0; i < 18; i ++)
                {
                    if(s.player[r][i].place == 0 && s.player[r][i].mark >= Fmin)
                        j ++;
                    if(j == maxl + 1)
                    {
                        s.player[r][i].place = 10;
                        break;
                    }
                }
            }
        }
        return maxv;
    }
}
