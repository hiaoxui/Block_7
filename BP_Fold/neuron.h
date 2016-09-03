#ifndef NEURON
#define NEURON

#include <vector>
#include <random>
#include <time.h>
#include <math.h>
#include <iostream>
#include <fstream>

#include "base.h"

#define BIAS 1
#define WEIGHT_FACTOR 1

using namespace std;

inline double RandFloat()
{
    return(rand())/(RAND_MAX+1.0);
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

    Neuron(int nInput);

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
        if(!m_pWeights)
            delete []m_pWeights;
        cout << "Destroy success" << endl;
    }

    void PrintFactor();
};

double Sigmoid(double netinput);

#endif // NEURON
