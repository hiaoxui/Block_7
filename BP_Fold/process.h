#ifndef PROCESS
#define PROCESS

#include <vector>
#include <iostream>
#include <fstream>

#include "play.h"
#include "table.h"
#include "evalue.h"
#include "deal.h"
#include "card.h"
#include "base.h"

#define BP
#define N 1000000

using namespace std;

int process(vector<Neuron>&, double&, double&);

inline void Epoch(int &turn, vector<card> *q,
                  int &curr, float *f, vector<card> &t,
                  vector<Neuron> &BPAI, double &F1, double &FK);

#endif // PROCESS

