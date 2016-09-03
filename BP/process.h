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

using namespace std;

int process();

inline void Epoch(int &turn, vector<card> *q,
                  int &curr, float *f, vector<card> &t);

#endif // PROCESS
