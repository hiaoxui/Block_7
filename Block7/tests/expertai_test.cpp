#include "../expertai.h"

#include <cassert>

using namespace block7;

int main()
{
    std::mt19937 random(7);
    const CardSet spadeSeven = cardBit(openingCard);
    const CardSet heartSeven = cardBit(suitSize + openingCard);
    const CardSet clubSeven = cardBit(2 * suitSize + openingCard);
    const CardSet diamondSeven = cardBit(3 * suitSize + openingCard);
    const CardSet jokers = cardBit(firstJoker) | cardBit(firstJoker + 1);

    assert(playableCards(0) == spadeSeven);
    assert(legalMoves(spadeSeven | heartSeven | jokers, 0) == spadeSeven);
    assert(playableCards(spadeSeven | cardBit(5)) ==
           (cardBit(4) | cardBit(7) | heartSeven | clubSeven | diamondSeven));

    // Completing a suit must not create playable ranks in the neighboring suits.
    const CardSet allSpades = cardBit(suitSize) - 1;
    assert(playableCards(allSpades) == (heartSeven | clubSeven | diamondSeven));
    assert(legalMoves(heartSeven | jokers, allSpades) == heartSeven);
    assert(legalMoves(cardBit(13) | jokers, allSpades) == (cardBit(13) | jokers));

    // Hearts are complete through the queen. The AI can play its king, then fold
    // either of its two distinct jokers on later turns.
    const CardSet almostComplete = (cardBit(firstJoker) - 1) & ~cardBit(25);
    const AiPosition kingTurn{almostComplete, cardBit(25) | jokers, 0, {}, {}};
    assert(chooseExpertMove(kingTurn, random) == 25);
    const AiPosition bothJokers{cardBit(firstJoker) - 1, jokers, 0, {}, {}};
    const int firstFold = chooseExpertMove(bothJokers, random);
    assert(firstFold == firstJoker || firstFold == firstJoker + 1);
    const AiPosition lastJoker{
        bothJokers.played, jokers & ~cardBit(firstFold), cardBit(firstFold), {}, {}
    };
    assert(chooseExpertMove(lastJoker, random) == (2 * firstJoker + 1 - firstFold));
    assert(foldPoints(firstFold) == 1);
    assert(foldPoints(25) == 2);
}
