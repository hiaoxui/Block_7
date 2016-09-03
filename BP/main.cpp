#include "process.h"
#include "neuron.h"

ofstream out("log.dat", ofstream::out | ofstream::app);
ofstream NetOut("NetWin.dat", ofstream::out | ofstream::app);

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

int Sum_Win, N;

int TenPower(int i)
{
    if(i > 0)
        return 10 * TenPower(i - 1);

    return 1;
}
/*
void Train_Fx(int n, Neuron &Fx, double &F1, double &FK, vector<Neuron> &BPAI)
{
    int i, j;
    for(i = 0; i < n; ++ i)
    {
        int Max_Win = 0, curr;
        srand(time(NULL));
        double Opti = 0, curr_Fac = 0;
        for(j = 0; j < 5; ++ j)
        {
            if(j != 0)
            {
                curr_Fac = RandomClamped();
                Fx.m_pWeights[i] = curr_Fac;
            }
            else
                curr_Fac = Fx.m_pWeights[i];

            curr = process(BPAI, F1, FK);

            if(curr > Max_Win)
            {
                Max_Win = curr;
                Opti = curr_Fac;
            }
        } //for each possible weight
        Fx.m_pWeights[i] = Opti;
    } //for Fx
}
*/

void Train_Network(NeuronNet &Network, int x, int y, int sign = 1)
{
    int i, j;
    for(i = 0; i < Network.get_nInput(x, y); ++ i)
    {
        int Max_Win = 0, curr;
        srand(time(NULL) + i);
        double Opti = 0, curr_Fac = 0;
        for(j = 0; j < 5; ++ j)
        {
            if(j != 0)
            {
                curr_Fac = RandomClamped() * sign;
                Network.getFac(x, y, i) = curr_Fac;
            }
            else
                curr_Fac = Network.getFac(x, y, i);

            curr = process();

            if(curr > Max_Win)
            {
                Max_Win = curr;
                Opti = curr_Fac;
            }
        }

        Network.getFac(x, y, i) = Opti;
    }
}

void Train_Single(double &Fac)
{
    int Max_Win = 0, curr;
    srand(time(NULL));
    double Opti = 0, curr_Fac = 0;
    for(int j = 5; j < 10; ++ j)
    {
        if(j != 0)
        {
            curr_Fac = 10 * RandomClamped();
            Fac = curr_Fac;
        }
        else
            curr_Fac = Fac;

        curr = process();

        if(curr > Max_Win)
        {
            Max_Win = curr;
            Opti = curr_Fac;
        }
    }
    Fac = Opti;
}

int main()
{
    out << "Log" << "\n" << endl;

    out << "Construction of BP network is finished." << "\n" << endl;

    system("pause");

    int Index = 0, x, y;

    while(true)
    {
        Sum_Win = 0;

        ++ Index;

        if(Index < 3)
            N = TenPower(3);
        else
            N = TenPower(6);

        out << "=================================================\n"
            << "This is the " << Index;

        if(Index % 10 == 1 && Index / 10 != 1)
            out << "st";
        else if (Index % 10 == 2 && Index / 10 != 1)
            out << "nd";
        else out << "th";

        out << " epoch" << endl;

        char tmp[64];
        time_t t = time(NULL);
        strftime(tmp, sizeof(tmp), "%Y/%m/%d %X",localtime(&t));
        out << tmp << "\n" << endl;

//Train of the fold-factor

        for(x = 0; x < Network_F.m_nLyr; ++ x)
        {
            for(y = 0; y < 5; ++ y)
            {
                Train_Network(Network_F ,x, y, 10);
                out << "\nEnd of Network_F(" << x << ", " << y << ")\n";
                Network_F.m_pNeuLyr[x].m_pNeu[y].PrintFactor();
                out << '\n' << endl;
            }
        }

        Train_Single(King_F);

        out << "\nEnd of King_F" << endl;
        out << King_F << "\n" << endl;

        Train_Single(A_F);

        out << "\nEnd of A_F" << endl;
        out << A_F << "\n" << endl;

//Train of the play-factor

        for(x = 0; x < Network_P.m_nLyr; ++ x)
        {
            for(y = 0; y < 6; ++ y)
            {
                Train_Network(Network_P ,x, y, 10);
                out << "\nEnd of Network_P(" << x << ", " << y << ")\n";
                Network_P.m_pNeuLyr[x].m_pNeu[y].PrintFactor();
                out << '\n' << endl;
            }
        }

        Train_Single(A_P);

        out << "\nEnd of A_P" << endl;
        out << A_P << "\n" << endl;

        Train_Single(King_P);

        out << "\nEnd of King_P" << endl;
        out << King_P << "\n" << endl;

        out << "The sum of wined games is " << Sum_Win << "\n" << endl;

        out << "The " << Index;
        NetOut << Sum_Win << endl;

        if(Index % 10 == 1 && Index / 10 != 1)
            out << "st";
        else if (Index % 10 == 2 && Index / 10 != 1)
            out << "nd";
        else out << "th";

        out << " epoch is over" << endl;
    }

    return 0;
}
