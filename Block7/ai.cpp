#include "ai.h"

vector<double> Lyr1_2_P{-4.46259, -5.32654};
vector<double> Lyr1_3_P{-1.47858, 2.74353, 0};
vector<double> Lyr1_4_P{0.629578, -1.15631, 7.05536, 5.45929};
vector<double> Lyr1_5_P{3.05908, 3.28552, 1, -4.36188, -1.64215};
vector<double> Lyr1_6_P{-6.15021, -0.251465, 2.14935, 0.861511, 4.46136, -6.12335};
vector<double> Lyr1_7_P{3.9212, 3.45764, 4.18091, 0.675964, 0.209656, 3.76617, 7.05414};

vector<double> Lyr2_2_P{4.75891, 1.53717};
vector<double> Lyr2_3_P{2.68402, 1.06781, 3.0368};
vector<double> Lyr2_4_P{1.19873, 1.14136, 1.51733, -1.91742};
vector<double> Lyr2_5_P{-1.28113, -1.31927, -1.16028, -7.81769, 3.97644};
vector<double> Lyr2_6_P{3.3078, 2.38739, -4.31793, -2.32086, 0.461121, -0.0137329};
vector<double> Lyr2_7_P{2.76306, -8.03253, 0.482788, 1, 5.75226, -5.40314, -4.08478};

vector<double> Lyr1_2_F{-1.3797, 4.37164};
vector<double> Lyr1_3_F{-8.49731, -0.908508, 2.34802};
vector<double> Lyr1_4_F{-6.10596, 5.06073, 3.41949, -2.01477};
vector<double> Lyr1_5_F{7.17194, 5.83313, 5.32227, 0.0302124, 1.18134};
vector<double> Lyr1_6_F{6.46179, 0.379639, -2.05414, -1.72516, 2.77313, -3.38074};

vector<double> Lyr2_2_F{3.9978, 5.06378};
vector<double> Lyr2_3_F{6.13586, -3.33954, 2.35077};
vector<double> Lyr2_4_F{1, -3.68317, -0.697632, 5.10925};
vector<double> Lyr2_5_F{-1.02722, -5.97809, -2.59308, -1.25946, -6.63727};
vector<double> Lyr2_6_F{-6.35101, -6.52832, 0.997925, 5.31891, 1, 6.39923};

double A_P(6.20972);
double King_P(-2.97516);
double A_F(3.03711);
double King_F(-9.42291);

vector<vector<double> > Lyr1_P{Lyr1_2_P, Lyr1_3_P, Lyr1_4_P, Lyr1_5_P, Lyr1_6_P, Lyr1_7_P};
vector<vector<double> > Lyr2_P{Lyr2_2_P, Lyr2_3_P, Lyr2_4_P, Lyr2_5_P, Lyr2_6_P, Lyr2_7_P};

vector<vector<double> > Lyr1_F{Lyr1_2_F, Lyr1_3_F, Lyr1_4_F, Lyr1_5_F, Lyr1_6_F};
vector<vector<double> > Lyr2_F{Lyr2_2_F, Lyr2_3_F, Lyr2_4_F, Lyr2_5_F, Lyr2_6_F};

vector<vector<vector<double> > > Fac_P{Lyr1_P, Lyr2_P};
vector<vector<vector<double> > > Fac_F{Lyr1_F, Lyr2_F};

NeuronNet Network_P(Fac_P);
NeuronNet Network_F(Fac_F);

Cal::Cal(vector<CardForCopy> P1CardsFC, vector<CardForCopy> P2CardsFC,
    vector<CardForCopy> P3CardsFC, vector<CardForCopy> PlayedCardSC,
    vector<CardForCopy> PlayedCardHC, vector<CardForCopy> PlayedCardCC,
    vector<CardForCopy> PlayedCardDC, vector<CardForCopy> P1FoldedCardC,
    vector<CardForCopy> P2FoldedCardC, vector<CardForCopy> P3FoldedCardC)
{
    q = new vector<CardForAI>[3];

    for(auto c:PlayedCardCC)
    {
        CardForAI temp(CardForAI(c.getSuit(), c.getFace() + 1, 1));
        PlayedCard.push_back(temp);
    }
    for(auto c:PlayedCardDC)
    {
        CardForAI temp(CardForAI(c.getSuit(), c.getFace() + 1, 1));
        PlayedCard.push_back(temp);
    }
    for(auto c:PlayedCardHC)
    {
        CardForAI temp(CardForAI(c.getSuit(), c.getFace() + 1, 1));
        PlayedCard.push_back(temp);
    }
    for(auto c:PlayedCardSC)
    {
        CardForAI temp(CardForAI(c.getSuit(), c.getFace() + 1, 1));
        PlayedCard.push_back(temp);
    }

    Init(P1CardsFC, P1FoldedCardC, 0);
    Init(P2CardsFC, P2FoldedCardC, 1);
    Init(P3CardsFC, P3FoldedCardC, 2);

    for(auto iter = P1CardsFC.begin(); iter != P1CardsFC.end(); ++ iter)
        t.push_back(CardForAI(iter->getSuit(), iter->getFace() + 1, 0));
    for(auto iter = P1FoldedCardC.begin(); iter != P1FoldedCardC.end(); ++ iter)
        t.push_back(CardForAI(iter->getSuit(), iter->getFace() + 1, 2));
    for(auto iter = P2CardsFC.begin(); iter != P2CardsFC.end(); ++ iter)
        t.push_back(CardForAI(iter->getSuit(), iter->getFace() + 1, 0));
    for(auto iter = P2FoldedCardC.begin(); iter != P2FoldedCardC.end(); ++ iter)
        t.push_back(CardForAI(iter->getSuit(), iter->getFace() + 1, 2));
    for(auto iter = P3CardsFC.begin(); iter != P3CardsFC.end(); ++ iter)
        t.push_back(CardForAI(iter->getSuit(), iter->getFace() + 1, 0));
    for(auto iter = P3FoldedCardC.begin(); iter != P3FoldedCardC.end(); ++ iter)
        t.push_back(CardForAI(iter->getSuit(), iter->getFace() + 1, 2));
    for(auto iter = PlayedCardSC.begin(); iter != PlayedCardSC.end(); ++ iter)
        t.push_back(CardForAI(iter->getSuit(), iter->getFace() + 1, 1));
    for(auto iter = PlayedCardHC.begin(); iter != PlayedCardHC.end(); ++ iter)
        t.push_back(CardForAI(iter->getSuit(), iter->getFace() + 1, 1));
    for(auto iter = PlayedCardCC.begin(); iter != PlayedCardCC.end(); ++ iter)
        t.push_back(CardForAI(iter->getSuit(), iter->getFace() + 1, 1));
    for(auto iter = PlayedCardDC.begin(); iter != PlayedCardDC.end(); ++ iter)
        t.push_back(CardForAI(iter->getSuit(), iter->getFace() + 1, 1));

    coll(q[0]);
    coll(q[1]);
    coll(q[2]);
    coll(t);

    turn = PlayedCardCC.size() + PlayedCardDC.size() + PlayedCardHC.size() +
            PlayedCardSC.size() + P1FoldedCardC.size() + P2FoldedCardC.size() +
            P3FoldedCardC.size() + 1;

    f[0] = P1FoldedCardC.size();
    f[1] = P2FoldedCardC.size();
    f[2] = P3FoldedCardC.size();

    ext(t, q[0]);
}

Cal::~Cal()
{
    delete [] q;
}

inline void Cal::Init(vector<CardForCopy> CardsFC, vector<CardForCopy> FoldedCardC, int p)
{
    for(auto iter = CardsFC.begin(); iter != CardsFC.end(); ++ iter)
        q[p].push_back(CardForAI(iter->getSuit(), iter->getFace() + 1, 0));
    for(auto iter = FoldedCardC.begin(); iter != FoldedCardC.end(); ++ iter)
        q[p].push_back(CardForAI(iter->getSuit(), iter->getFace() + 1, 2));
    for(int i = q[p].size(); i < 18; ++ i)
    {
        q[p].push_back(PlayedCard[0]);
        cout << PlayedCard[0].no << " ";
        PlayedCard.erase(PlayedCard.begin());
    }
}

CardForAI::CardForAI(int aShape, int aNum, int aPlace)
{
    shape = aShape;
    num = aNum;
    place = aPlace;

    no = 13*aShape + aNum - 1;
}

int Cal::GetBestNumP(int Mode)
{
    if(Mode == 0)
        return SimpleAIP();
    else if(Mode == 1)
        return MidAIP();
    else if(Mode == 2)
        return HighLevelP();
    else
    {
        cout << "started else" << endl;
        return SuperAIP();
    }
}

int Cal::GetBestNumF(int Mode)
{
    if(Mode == 0)
        return SimpleAIF();
    else if(Mode == 1)
        return MidAIF();
    else if(Mode == 2)
        return HighLevelF();
    else
        return SuperAIF();
}

int Cal::SimpleAIP()
{
    int i;
    for(i = 0; i < 18; ++ i)
        cout << q[0][i].place;
    cout << endl;
    for(i = rand()%q[0].size(); q[0][i].place != 3; i = rand()%q[0].size());
    return q[0][i].no;
}

int Cal::SimpleAIF()
{
    int i;
    for(i = rand()%q[0].size(); q[0][i].place != 0; i = rand()%q[0].size());
    return q[0][i].no;
}

int Cal::MidAIP()
{
    evaluep1(q[0]);
    int num = 0, MaxMark = -10000;
    for(auto c:q[0])
        if(c.mark > MaxMark && c.place == 3)
        {
            num = c.no;
            MaxMark = c.mark;
        }
    return num;
}

int Cal::MidAIF()
{
    evaluef(q[0]);
    int num = 0, MaxMark = -10000;
    for(auto c:q[0])
        if(c.mark > MaxMark && c.place == 0)
        {
            num = c.no;
            MaxMark = c.mark;
        }
    return num;
}

int Cal::HighLevelP()
{
    cout << 'a' << endl;
//    bpevaluep(q[0], BPAIP, F1P, FKP);
    bpevaluep(q[0]);
    cout << "-----------P" << endl;
    for(auto c:q[0])
        cout << c.mark << " ";
    int num = 0;
    double MaxMark = -1000000;
    for(auto c:q[0])
        if(c.mark > MaxMark && c.place == 3)
        {
            num = c.no;
            MaxMark = c.mark;
            cout << "BPP" << endl;
        }
    cout << "the num is " << num << endl;
    return num;
}

int Cal::HighLevelF()
{
    bpevaluef(q[0]);
    cout << "-----------F" << endl;
    for(auto c:q[0])
        cout << c.mark << " ";
    int num = 0;
    double MaxMark = -1000000;
    for(auto c:q[0])
        if(c.mark > MaxMark && c.place == 0)
        {
            num = c.no;
            MaxMark = c.mark;
            cout << "BPF" << endl;
        }
        cout << "the num is " << num << endl;
    return num;
}

void coll(vector<CardForAI> &p)
{
    size_t i, j, k;
    CardForAI t(0, 0);
    for(i = 0; i < p.size(); i ++)
    {
        t = p[i];
        for(j = 0; j < i; j ++)
            if(p[i].no < p[j].no)
            {
                for(k = i; k > j; k --)
                    p[k] = p[k - 1];
                p[j] = t;
                break;
            }
    }
}

void ctab(vector<CardForAI> &p1, vector<CardForAI> &p2,
          vector<CardForAI> &p3, vector<CardForAI> &t)
{
    int i;
    for(i = 0; i < 18; i ++)
    {
        t[p1[i].no] = p1[i];
        t[p2[i].no] = p2[i];
        t[p3[i].no] = p3[i];
    }
}

void ext(vector<CardForAI> &t, vector<CardForAI> &q)
{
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
                ++ l;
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

bool extn(vector<CardForAI> &q)
{
    for(int i = 0; i < 18; i ++)
        if(q[i].place == 3)
            return true;
    return false;
}


int abs(int a)
{
    return a > 0 ? a:-a;
}

bool conti(CardForAI a, CardForAI b)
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

int contdown(int a, vector<CardForAI> &q)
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

int contup(int a, vector<CardForAI> &q)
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

bool folded(int i, vector<CardForAI> &q)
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

void evaluep(vector<CardForAI> &q)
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

void evaluep1(vector<CardForAI> &q)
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

void evaluef(vector<CardForAI> &q)
{
    constexpr int foldedCardMark = 9;
    int i, j;
    for(i = 0; i < 18; i ++)
    {
        float r = 0;
        if(q[i].place == 0)
        {
            if(folded(i,q))
            {
                q[i].mark = foldedCardMark;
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
void bpevaluep(vector<CardForAI> &q, vector<Neuron> &BPAI, double &F1, double &FK)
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

void bpevaluep1(vector<CardForAI> &q, NeuronNet &BPAI,
                double &F1, double &FK, Neuron V7P)
{
    int i, j, k;

    for(i = 0; i < 18; ++ i)
    {
        if(q[i].num == 7)
        {
            vector<double> setIn(12, 0);
            for(j = 0; j < 18; ++ j)
                if(q[j].shape == q[i].shape && q[j].num != 7 &&
                        q[j].place == 0)
                {
                    if(q[j].num < 7)
                        setIn[q[j].num - 1] = 1;
                    else
                        setIn[q[j].num - 2] = 1;
                }
            V7P.Calculate(setIn, q[i].mark);
        }

        if(q[i].shape == 4)
            q[i].mark = FK;

        if(q[i].num == 1 || q[i].num == 13)
            q[i].mark = F1;
    }

    for(j = 0; j < 4; ++ j)
    {
        vector<double> up(5, 0), down(5, 0);

        for(i = 0; i < 18; ++ i)
        {
            if(q[i].place == 3 && q[i].shape == j)
            {
                cout << 1 << endl;
                if(q[i].num < 6)
                    down[q[i].num - 1] = 1;
                else if(q[i].num > 8)
                    up[13 - q[i].num] = 1;
            }
        }

        for(auto c:up)
            cout << c;
        cout << endl;

        vector<double> out_up = BPAI.Calculate(up);
        vector<double> out_down = BPAI.Calculate(down);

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

void bpevaluef(vector<CardForAI> &q, vector<Neuron> &BPAI, double &F1, double &FK)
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
*/

void bpevaluep(vector<CardForAI>& q)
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
        {
            q[i].mark = A_P;
            continue;
        }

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

void bpevaluef(vector<CardForAI>& q)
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

int Cal::SuperAIP()
{
    int num = 0;
    cards back_up = q[0];
    csearch(q[0], q[1], q[2], t, turn, f);
    for(int i = 0; i < 18; ++ i)
        if(back_up[i].place == 3/* || back_up[i].shape == 4*/)
        {
            num = back_up[i].no;
            for(int j = 0; j < 18; ++ j)
                if (q[0][j].no == num && q[0][j].place == 1)
                    return num;
        }
    return num;
}

int Cal::SuperAIF()
{
    int num = 0;
    cards back_up = q[0];
    csearch(q[0], q[1], q[2], t, turn, f);
    for(int i = 0; i < 18; ++ i)
        if(back_up[i].place == 0 || back_up[i].shape == 4)
        {
            num = back_up[i].no;
            for(int j = 0; j < 18; ++ j)
                if (q[0][j].no == num && q[0][j].place == 2)
                    return num;
        }
    return num;
}

void csearch(cards &q1, cards &q2, cards &q3,
             vector<CardForAI> &t, int trn, float f[])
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


void cplay(vector<CardForAI> &q, int trn, float &f)
{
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

void cfold(vector<CardForAI> &q, float &f)
{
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
        f = f + J;
    }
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
