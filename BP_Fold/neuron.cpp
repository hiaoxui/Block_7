#include "neuron.h"

Neuron::Neuron(int nInput)
{
    Init(nInput);
    cout << "Construct success" << endl;
}

void Neuron::Init(int nInput)
{
    m_nInput = nInput + 1;
    m_pWeights = new double[m_nInput];

    int i;
    for(i = 0; i < m_nInput; ++ i)
        m_pWeights[i] = RandomClamped();

    m_dActivation = 0;
}

bool Neuron::Calculate(vector<double> &setIn, double &setOut)
{
    if(setIn.size() != (unsigned)(m_nInput - 1))
        return false;

    int i, sum(0);

    for(i = 0; i < (int)setIn.size() - 1; ++ i)
        sum += m_pWeights[i] * setIn[i];

    sum += m_pWeights[i] * BIAS;

    m_dActivation = Sigmoid(sum);
    setOut = m_dActivation;
    return true;
}

void Neuron::PrintFactor()
{
    for(int i = 0; i < m_nInput; ++ i)
        out << m_pWeights[i] << " ";
}

double Sigmoid(double netinput)
{
    double response = 1.0;
    return(1 / (1 + exp(-netinput / response)));
}
