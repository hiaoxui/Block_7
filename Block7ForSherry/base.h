#ifndef BASE
#define BASE

#include <QLabel>
#include <vector>

#include "cardforcopy.h"
#include "neuron.h"

using namespace std;

extern vector<double> scores;

extern vector<CardForCopy> LastTwo;

const float markss[128] =
{
    -600/*////0////*/,
    0,
    -102,
    0,
    -201,
    100,
    0,
    0,
    -300/*8*/,
    50,
    2,
    300,
    0,
    75,
    0,
    0,
    -400/*/16/*/,
    3,
    -52,
    250,
    -101,
    200,
    199,
    500,
    0/*24*/,
    25,
    -26,
    275,
    0,
    49,
    0,
    0,
    -500/*//32//*/,
    -50,
    -100,
    198,
    -151,
    150,
    149,
    450,
    -200/*40*/,
    99,
    98,
    400,
    97,
    399,
    398,
    700,
    0/*/48/*/,
    -25,
    -75,
    225,
    -125,
    175,
    174,
    475,
    0/*56*/,
    1,
    -51,
    249,
    0,
    24,
    0,
    0,
    -600/*///64///*/,
    -98,
    -148,
    153,
    -199,
    102,
    101,
    401,
    -249/*72*/,
    53,
    52,
    350,
    51,
    349,
    348,
    650,
    -299/*/80/*/,
    8,
    7,
    306,
    6,
    305,
    304,
    604,
    5/*88*/,
    303,
    302,
    603,
    301,
    602,
    601,
    900,
    0/*//96//*/,
    -74,
    -124,
    176,
    -174,
    127,
    126,
    426,
    -224/*104*/,
    78,
    77,
    378,
    76,
    377,
    376,
    675,
    0/*/112/*/,
    -49,
    -99,
    201,
    -149,
    152,
    151,
    451,
    0/*120*/,
    -23,
    -24,
    603,
    0,
    4,
    0,
    0
};

extern vector<double> V5F;
extern vector<double> V4F;
extern vector<double> V3F;
extern vector<double> V2F;
extern vector<double> V1F;

extern double F1F;
extern double FKF;

extern vector<double> V7P;
extern vector<double> V5P;
extern vector<double> V4P;
extern vector<double> V3P;
extern vector<double> V2P;
extern vector<double> V1P;

extern double F1P;
extern double FKP;

extern vector<Neuron> BPAIF;

extern vector<Neuron> BPAIP;

#endif // BASE
