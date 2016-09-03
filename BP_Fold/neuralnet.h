#ifndef NEURALNET
#define NEURALNET

#include <vector>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <malloc.h>
#include <stdlib.h>
#include <assert.h>
#include <random>
#include <time.h>
#include <iostream>

#include "neuron.h"

#define BIAS 1 //bias term's coefficient w0
#define WEIGHT_FACTOR 0.1 //used to confineinitial weights

using namespace std;

typedef vector<double> iovector;

//return a random float between 0 to 1
inline double RandFloat()
{
    return(rand())/(RAND_MAX+1.0);
}

//return a random float between -1 to 1
inline double RandomClamped()
{
    return WEIGHT_FACTOR*(RandFloat() - RandFloat());
}

class CNeuralNet
{
private:
//Initialparameters, can not be changed throghout the whole training.
    int m_nInput; //number of inputs
    int m_nOutput; //number of outputs
    int m_nNeuronsPerLyr; //unit number of hidden layer
    int m_nHiddenLayer; //hidden layer, not including the output

//Dinamic parameters

    SNeuronLayer *m_pHiddenLyr; //hidden layer
    SNeuronLayer *m_pOutLyr; //output layer

public:
    CNeuralNet(int nInput, int nOutput, int nNeuronsPerLyr,
               int nHiddenLayer);
    ~CNeuralNet();

//compute output of network, feedforward
    bool CalculateOutput(vector<double> input, vector<double> &output);

    SNeuronLayer *GetHiddenLyr()
    {
        return m_pHiddenLyr;
    }

    SNeuronLayer *GetOutLyr()
    {
        return m_pOutLyr;
    }
private:
//Biuldnetwork, allocate memory for each layer.
    void CreateNetwork();

//Initializenetwork.
    void InitializeNetwork();

//Sigmoidencourage fuction.
    double Sigmoid(double netinput)
    {
        double response = 1.0;  //control steep degreeof sigmoid function
        return(1 / ( 1 + exp(-netinput / response) ) );
    }
};

#endif // NEURALNET

