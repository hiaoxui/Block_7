#ifndef NEURON
#define NEURON

#include <vector>
#include <random>
#include <time.h>
#include <math.h>
#include <iostream>
#include <fstream>

#define BIAS 1
#define WEIGHT_FACTOR 1

using namespace std;

using factor = vector<double>;

extern ofstream out;
extern int Sum_Win, N;
extern ofstream NetOut;

inline double RandFloat()
{
    return (rand())/(RAND_MAX + 1.0);
}

inline double RandomClamped()
{
    return WEIGHT_FACTOR*(RandFloat() - RandFloat());
}

class Neuron
{
public:
    int m_nInput;
    double *m_pWeights;
    double m_dActivation;

    void Init(int nInput);

    bool Calculate(vector<double> &setIn, double &setOut);
    double Calculate(vector<double> &setIn);

    Neuron(int nInput);

    Neuron(int nInput, vector<double> factor);

    Neuron(const Neuron& neuron)
    {
        Init(neuron.m_nInput - 1);
        for(int i = 0; i < m_nInput; ++ i)
            m_pWeights[i] = neuron.m_pWeights[i];
        cout << "Copy construct success" << endl;
    }

    Neuron &operator=(const Neuron &neuron)
    {
        if(!m_pWeights)
            delete []m_pWeights;
        for(int i = 0; i < m_nInput; ++ i)
            m_pWeights[i] = neuron.m_pWeights[i];
        cout << "Copy success" << endl;
        return *this;
    }

    ~Neuron()
    {
        if(m_pWeights)
            delete []m_pWeights;
        cout << "Destroy success" << endl;
    }

    void PrintFactor();
};

class NeuronLyr
{
public:
    int m_nNeu;
    int m_nInput;
    vector<Neuron> m_pNeu;

    NeuronLyr(vector<factor> fac);

    NeuronLyr(int nLyr);

    vector<double> Calculate(vector<double> &setIn);
};

class NeuronNet
{
public:
    int m_nLyr;
    int m_nInput;
    vector<NeuronLyr> m_pNeuLyr;

    NeuronNet(vector<vector<factor> > fac);

    double &getFac(int x, int y, int z);

    int get_nInput(int x, int y);

    vector<double> Calculate(vector<double> &setIn);
};

double Sigmoid(double netinput);

#endif // NEURON
