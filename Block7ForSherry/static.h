#ifndef STATIC
#define STATIC

#include <vector>
#include <QLabel>

#include "card.h"

using namespace std;

typedef QLabel *PQLabel;

extern vector<Card> P1Cards;
static vector<Card> P2Cards(18, Card(0, 0, 0, 0));
static vector<Card> P3Cards(18, Card(0, 0, 0, 0));

static vector<Card> PlayedCards;

static vector<Card> P1FoldedCards;
static vector<Card> P2FoldedCards;
static vector<Card> P3FoldedCards;

#endif // STATIC
