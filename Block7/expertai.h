#ifndef BLOCK7_EXPERTAI_H
#define BLOCK7_EXPERTAI_H

#include <array>
#include <cstdint>
#include <random>

namespace block7 {

using CardSet = std::uint64_t;
constexpr int suitSize = 13;
constexpr int suitCount = 4;
constexpr int firstJoker = suitSize * suitCount;
constexpr int deckSize = firstJoker + 2;
constexpr int openingCard = 6;
constexpr int expertMode = 4;

constexpr CardSet cardBit(int card)
{
    return CardSet{1} << card;
}

CardSet playableCards(CardSet played);

inline CardSet legalMoves(CardSet hand, CardSet played)
{
    const CardSet plays = hand & playableCards(played);
    return plays ? plays : hand;
}

constexpr int foldPoints(int card)
{
    return card < firstJoker ? 2 : 1;
}

struct AiPosition
{
    CardSet played;
    CardSet hand;
    CardSet folded;
    std::array<int, 2> opponentHandSizes;
    std::array<int, 2> opponentFoldCounts;
};

int chooseExpertMove(const AiPosition &position, std::mt19937 &random);

} // namespace block7

#endif
