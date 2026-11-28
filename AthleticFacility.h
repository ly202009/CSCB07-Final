#ifndef ATHLETICFACILITY_H
#define ATHLETICFACILITY_H

#include <string>
#include "OwnableProperty.h"

class Board;

// AQ and TC. Each costs $150.
// Fee = dice total x 4 if the owner has 1 facility, x 10 if they have both.
class AthleticFacility : public OwnableProperty {
    int oneOwnedMultiplier;
    int twoOwnedMultiplier;

public:
    // ctor
    AthleticFacility(const std::string &name, int index, MonopolyBlock block, int purchaseCost);

    int calculateTuition(int diceRoll, const Board &board) const override;
};

#endif