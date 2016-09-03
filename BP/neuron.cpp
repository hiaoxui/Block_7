#include "neuron.h"

Neuron::Neuron(int nInput)
{
    Init(nInput);
    cout << "Construct success" << endl;
}

Neuron::Neuron(int nInput, vector<double> fac)
{
    if(fac.size() != nInput + 1)
        return;

    m_nInput = nInput + 1;
    m_pWeights = new double[m_nInput];

    int i;
    for(i = 0; i < m_nInput; ++ i)
        m_pWeights[i] = fac[i];

    m_dActivation = 0;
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

    int i;
    double sum(0);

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

double Neuron::Calculate(vector<double> &setIn)
{
    double setOut;

    int i;

    double sum(0.);

    int Index_Max = setIn.size() < (m_nInput - 1) ? setIn.size() : (m_nInput - 1);

    for(i = 0; i < Index_Max; ++ i)
    {
        sum += m_pWeights[i] * setIn[i];
    }

    sum += m_pWeights[i] * BIAS;

    m_dActivation = Sigmoid(sum);

    setOut = m_dActivation;

    return setOut;
}

NeuronLyr::NeuronLyr(vector<factor> fac)
{
    m_nInput = fac[0].size();

    for(int i = 0; i < fac.size(); ++ i)
    {
        Neuron temp(fac[i].size() - 1, fac[i]);
        m_pNeu.push_back(temp);
    }

    m_nNeu = fac.size();
}

vector<double> NeuronLyr::Calculate(vector<double> &setIn)
{
    vector<double> setOut;

    int Index_Max = m_nNeu < setIn.size() ? m_nNeu : setIn.size();

    for(int i = 0; i < Index_Max; ++ i)
    {
        setOut.push_back(m_pNeu[i].Calculate(setIn));
    }

    return setOut;
}

NeuronNet::NeuronNet(vector<vector<factor> > fac)
{
    for(int i = 0; i < fac.size(); ++ i)
    {
        NeuronLyr temp(fac[i]);
        m_pNeuLyr.push_back(temp);
    }

    m_nInput = m_pNeuLyr[0].m_nInput;
    m_nLyr = fac.size();
}

double &NeuronNet::getFac(int x, int y, int z)
{
    return m_pNeuLyr[x].m_pNeu[y].m_pWeights[z];
}

vector<double> NeuronNet::Calculate(vector<double> &setIn)
{
    vector<double> In;
    vector<double> Out = setIn;

    for(int i = 0; i < m_nLyr; ++ i)
    {
        In = Out;
        Out = m_pNeuLyr[i].Calculate(In);
    }

    return Out;
}

int NeuronNet::get_nInput(int x, int y)
{
    return m_pNeuLyr[x].m_pNeu[y].m_nInput;
}
