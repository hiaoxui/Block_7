#include "expertai.h"

#include <algorithm>
#include <bitset>
#include <limits>

namespace block7 {

CardSet playableCards(CardSet played)
{
    if (!played)
        return cardBit(openingCard);

    constexpr CardSet suitMask = cardBit(suitSize) - 1;
    CardSet playable = 0;
    for (int start = 0; start < firstJoker; start += suitSize) {
        const CardSet suit = (played >> start) & suitMask;
        const CardSet adjacent = (suit << 1) | (suit >> 1);
        const CardSet openRanks = suit ? (adjacent & ~suit & suitMask) : cardBit(openingCard);
        playable |= openRanks << start;
    }
    return playable;
}

namespace {

struct Deal
{
    CardSet played;
    CardSet folded;
    std::array<CardSet, 3> hands;
    std::array<int, 3> points;

    void move(int player, int card, bool play)
    {
        hands[player] &= ~cardBit(card);
        if (play) {
            played |= cardBit(card);
        } else {
            folded |= cardBit(card);
            points[player] += foldPoints(card);
        }
    }
};

int countCards(CardSet cards)
{
    return static_cast<int>(std::bitset<deckSize>(cards).count());
}

int estimateMove(int card, CardSet hand, CardSet played, CardSet folded, bool play)
{
    if (card >= firstJoker)
        return 24;

    const int rank = card % suitSize;
    const int suitStart = card - rank;
    const CardSet bit = cardBit(card);
    if (play) {
        const CardSet opened = playableCards(played | bit) & ~playableCards(played);
        return 7 * countCards(opened & hand) - 3 * countCards(opened & ~(hand | folded));
    }

    // A folded card blocks every card farther out on its side of the seven.
    const int outward = rank < openingCard ? -1 : 1;
    int value = 0;
    for (int next = rank - outward; next >= 0 && next < suitSize; next -= outward) {
        const CardSet nextBit = cardBit(suitStart + next);
        if (folded & nextBit) {
            value += 15;
            break;
        }
        if (played & nextBit)
            break;
        value += 2;
        if (next == openingCard)
            break;
    }
    for (int next = rank + outward; next >= 0 && next < suitSize; next += outward) {
        const CardSet nextBit = cardBit(suitStart + next);
        if (folded & nextBit)
            break;
        value += hand & nextBit ? -6 : 2;
    }
    return value;
}

int rollout(Deal deal, int firstMove, bool play, std::mt19937 &random)
{
    deal.move(0, firstMove, play);
    std::uniform_int_distribution<int> noise(0, 5);
    for (int player = 1; deal.hands[0] | deal.hands[1] | deal.hands[2]; player = (player + 1) % 3) {
        const CardSet hand = deal.hands[player];
        if (!hand)
            continue;

        const CardSet plays = hand & playableCards(deal.played);
        const CardSet candidates = plays ? plays : hand;
        int bestCard = -1;
        int bestValue = std::numeric_limits<int>::min();
        for (int card = 0; card < deckSize; ++card) {
            if (!(candidates & cardBit(card)))
                continue;
            const int value = estimateMove(card, hand, deal.played, deal.folded, plays) + noise(random);
            if (value > bestValue) {
                bestCard = card;
                bestValue = value;
            }
        }
        deal.move(player, bestCard, plays);
    }
    // The game compares each player's fold points with the table average.
    return deal.points[1] + deal.points[2] - 2 * deal.points[0];
}

} // namespace

int chooseExpertMove(const AiPosition &position, std::mt19937 &random)
{
    const CardSet plays = position.hand & playableCards(position.played);
    const CardSet candidates = plays ? plays : position.hand;
    if (!candidates)
        return -1;

    std::array<int, deckSize> choices{};
    int choiceCount = 0;
    for (int card = 0; card < deckSize; ++card) {
        if (candidates & cardBit(card))
            choices[choiceCount++] = card;
    }
    if (choiceCount == 1)
        return choices[0];

    std::array<int, deckSize> unseen{};
    int unseenCount = 0;
    const CardSet known = position.hand | position.played | position.folded;
    for (int card = 0; card < deckSize; ++card) {
        if (!(known & cardBit(card)))
            unseen[unseenCount++] = card;
    }

    std::array<int, deckSize> results{};
    std::array<int, deckSize> margins{};
    constexpr int samples = 64;
    for (int sample = 0; sample < samples; ++sample) {
        // Compare all candidates against the same sampled deal.
        std::shuffle(unseen.begin(), unseen.begin() + unseenCount, random);
        Deal deal{position.played, position.folded, {position.hand, 0, 0}, {}};
        int assigned = 0;
        for (int opponent = 0; opponent < 2; ++opponent) {
            for (int i = 0; i < position.opponentHandSizes[opponent]; ++i)
                deal.hands[opponent + 1] |= cardBit(unseen[assigned++]);
            for (int i = 0; i < position.opponentFoldCounts[opponent]; ++i) {
                const int card = unseen[assigned++];
                deal.folded |= cardBit(card);
                deal.points[opponent + 1] += foldPoints(card);
            }
        }
        // Earlier folds by the AI count toward its final result, too.
        deal.points[0] = 2 * countCards(position.folded) - countCards(position.folded >> firstJoker);

        const auto seed = random();
        for (int i = 0; i < choiceCount; ++i) {
            std::mt19937 rolloutRandom(seed);
            const int margin = rollout(deal, choices[i], plays, rolloutRandom);
            results[i] += (margin > 0) + (margin >= 0);
            margins[i] += margin;
        }
    }

    int best = 0;
    for (int i = 1; i < choiceCount; ++i) {
        if (results[i] > results[best] || (results[i] == results[best] && margins[i] > margins[best]))
            best = i;
    }
    return choices[best];
}

} // namespace block7
