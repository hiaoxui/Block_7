#include "process.h"
#include "neuron.h"
#include "base.h"

ofstream out("log.dat", ofstream::out | ofstream::app);
ofstream NetOut("NetWin.dat", ofstream::out | ofstream::app);

int Sum_Win;

void Train_Fx(int n, Neuron &Fx, double &F1, double &FK, vector<Neuron> &BPAI)
{
    int i, j;
    for(i = 0; i < n; ++ i)
    {
        double Curr_Weight = Fx.m_pWeights[i];
        int Max_Win = 0, curr = 0, Opti;
        for(j = -5; j < 6; ++ j)
        {
            Fx.m_pWeights[i] = Curr_Weight * exp(j / 1.7);
            curr = process(BPAI, F1, FK);
            if(curr > Max_Win)
            {
                Max_Win = curr;
                Opti = j;
            }
        } //for each possible weight
        Fx.m_pWeights[i] = Curr_Weight * exp(Opti / 1.7);
    } //for Fx
}

int main()
{
    out << "Log" << "\n" << endl;

    system("pause");

    double F1 = 0.5;
    double FK = 0.5;

    vector<Neuron> BPAI = {Neuron(5), Neuron(4), Neuron(3), Neuron(2), Neuron(1)};

    system("pause");

    Neuron &F6 = BPAI[0];
    Neuron &F5 = BPAI[1];
    Neuron &F4 = BPAI[2];
    Neuron &F3 = BPAI[3];
    Neuron &F2 = BPAI[4];

    out << "Construction of BP network is finished." << "\n" << endl;

    system("pause");

    int Index = 0;

    while(true)
    {
        Sum_Win = 0;

        ++ Index;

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

        Train_Fx(6, F6, F1, FK, BPAI);

        out << "\nEnd of F6" << endl;

        F6.PrintFactor();
        out << "\n" << endl;

        Train_Fx(5, F5, F1, FK, BPAI);

        out << "\nEnd of F5" << endl;
        F5.PrintFactor();
        out << "\n" << endl;

        Train_Fx(4, F4, F1, FK, BPAI);

        out << "\nEnd of F4" << endl;
        F4.PrintFactor();
        out << "\n" << endl;

        Train_Fx(3, F3, F1, FK, BPAI);

        out << "\nEnd of F3" << endl;
        F3.PrintFactor();
        out << "\n" << endl;

        Train_Fx(2, F2, F1, FK, BPAI);

        out << "\nEnd of F2" << endl;
        F2.PrintFactor();
        out << "\n" << endl;

        int i, j;

        for(i = 0; i < 1; ++ i)
        {
            double Curr_Weight = F1;
            int Max_Win = 0, curr = 0, Opti;
            for(j = 0; j < 11; ++ j)
            {
                F1 = Curr_Weight * exp(j / 1.7);
                curr = process(BPAI, F1, FK);
                if(curr > Max_Win)
                {
                    Max_Win = curr;
                    Opti = j;
                }
            } //for each possible weight
            F1 = Curr_Weight * exp(Opti / 1.7);
        } //for F1

        out << "\nEnd of F1" << endl;
        out << F1 << "\n" << endl;

        for(i = 0; i < 1; ++ i)
        {
            double Curr_Weight = FK;
            int Max_Win = 0, curr = 0, Opti;
            for(j = -5; j < 6; ++ j)
            {
                FK = Curr_Weight * exp(j / 1.7);
                curr = process(BPAI, F1, FK);
                if(curr > Max_Win)
                {
                    Max_Win = curr;
                    Opti = j;
                }
            } //for each possible weight
            FK = Curr_Weight * exp(Opti / 1.7);
        } //for FK

        out << "\nEnd of FK" << endl;
        out << FK << "\n" << endl;

        out << "The sum of winned games is " << Sum_Win << "\n" << endl;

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
