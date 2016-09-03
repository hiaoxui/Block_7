#include "evalue.h"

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

void bpevaluef(vector<card> &q, vector<Neuron> &BPAI, double &F1, double &FK)
{
    int i, j;
    for(i = 0; i < 18; ++ i)
    {
        if(q[i].shape == 4)
            q[i].mark = FK;
        else
        {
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
