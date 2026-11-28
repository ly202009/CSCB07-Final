#ifndef RESIDENCE_H
#define RESIDENCE_H

#include <string>
#include "OwnableProperty.h"

class Board;

// JF, HC, ASP and KOA. Each costs $200.
// Rent depends on how many residences the owner has: 1 = $25, 2 = $50, 3 = $100, 4 = $200.
class Residence : public OwnableProperty {
    int baseRent;   // rent when the owner has 1 residence

public:
    //ctor
    Residence(const std::string &name, int index, MonopolyBlock block, int purchaseCost);

    int calculateTuition(int diceRoll, const Board &board) const override;
};

#endif