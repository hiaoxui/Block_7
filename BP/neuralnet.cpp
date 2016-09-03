#include "neuralnet.h"

CNeuralNet::CNeuralNet(int nInput, int nOutput, int nNeuronsPerLyr, int nHiddenLayer)
{   
    assert(nInput > 0 && nOutput > 0 && nNeuronsPerLyr > 0 && nHiddenLayer > 0);
    m_nInput = nInput;
    m_nOutput = nOutput;
    m_nNeuronsPerLyr = nNeuronsPerLyr;
    if(nHiddenLayer != 1)
       m_nHiddenLayer = 1;
    else
       m_nHiddenLayer = nHiddenLayer; //temporarily surpport only one hidden layer

    m_pHiddenLyr = NULL;
    m_pOutLyr = NULL;

    CreateNetwork();   //allocate for each layer
    InitializeNetwork();  //initialize the whole network
}

CNeuralNet::~CNeuralNet()
{
    if(m_pHiddenLyr != NULL)
        delete m_pHiddenLyr;
    if(m_pOutLyr != NULL)
        delete m_pOutLyr;
}

void CNeuralNet::CreateNetwork()
{
    m_pHiddenLyr = new SNeuronLayer(m_nNeuronsPerLyr, m_nInput);
    m_pOutLyr = new SNeuronLayer(m_nOutput, m_nNeuronsPerLyr);
}

void CNeuralNet::InitializeNetwork()
{
    int  i, j;  //variables for loop

    //use present time as random seed, so every time runs this programm can produce different random sequence
    //srand((unsigned)time(NULL) );

    //initialize hidden layer's weights
    for(i = 0; i < m_pHiddenLyr->m_nNeuron; ++ i)
    {
       for(j = 0; j < m_pHiddenLyr->m_pNeurons[i].m_nInput; ++ j)
       {
           m_pHiddenLyr->m_pNeurons[i].m_pWeights[j] = RandomClamped();
#ifdef NEED_MOMENTUM
           //when the first epoch train started, there is no previous weights update
           m_pHiddenLyr->m_pNeurons[i].m_pPrevUpdate[j] = 0;
#endif
       }
     }
     //initialize output layer's weights*/
     for(i = 0; i < m_pOutLyr->m_nNeuron; ++ i)
         {
         for(int j = 0; j < m_pOutLyr->m_pNeurons[i].m_nInput; ++ j)
            {
                m_pOutLyr->m_pNeurons[i].m_pWeights[j] = RandomClamped();
#ifdef NEED_MOMENTUM
                //whenthe first epoch train started, there is no previous weights update
                m_pOutLyr->m_pNeurons[i].m_pPrevUpdate[j]= 0;
#endif
            }
         }
}

bool CNeuralNet::CalculateOutput(vector<double> input, vector<double> &output)
{
    if(input.size() != m_nInput)
    { //input feature vector's dimention not equals to input of network
       return false;
    }
    int i, j;
    double nInputSum;  //sum term

    //compute hidden layer output
    for(i = 0; i < m_pHiddenLyr->m_nNeuron; ++ i)
    {
       nInputSum = 0;
       for(j = 0; j < m_pHiddenLyr->m_pNeurons[i].m_nInput - 1; ++ j)
       {
          nInputSum += m_pHiddenLyr->m_pNeurons[i].m_pWeights[j] * input[j];
       }
       //plus bias term
       nInputSum += m_pHiddenLyr->m_pNeurons[i].m_pWeights[j] * BIAS;
       //compute sigmoid fuction's output
       m_pHiddenLyr->m_pNeurons[i].m_dActivation = Sigmoid(nInputSum);
    }

    //compute output layer's output
    for(i = 0; i < m_pOutLyr->m_nNeuron; ++ i)
    {
        nInputSum = 0;
        for(j = 0; j < m_pOutLyr->m_pNeurons[i].m_nInput - 1; ++ j)
        {
           nInputSum += m_pOutLyr->m_pNeurons[i].m_pWeights[j]
                  * m_pHiddenLyr->m_pNeurons[j].m_dActivation;
        }
        //plus bias term
        nInputSum += m_pOutLyr->m_pNeurons[i].m_pWeights[j] * BIAS;
        //compute sigmoid fuction's output
        m_pOutLyr->m_pNeurons[i].m_dActivation = Sigmoid(nInputSum);
        //save it to the output vector
        output.push_back(m_pOutLyr->m_pNeurons[i].m_dActivation);
    }
    return true;
}
