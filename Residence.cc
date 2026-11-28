#include "Residence.h"
#include "Board.h"
#include "Player.h"

//ctor
Residence::Residence(const std::string &name, int index, MonopolyBlock block, int purchaseCost)
    : OwnableProperty{name, index, purchaseCost, block}, baseRent{25} {}


int Residence::calculateTuition(int diceRoll, const Board &board) const {
    if (owner == nullptr) return 0;

    int owned = board.countOwnedInBlock(MonopolyBlock::ResidenceBlock, *owner);

    // Rent doubles for each extra residence: 25, 50, 100, 200
    int rent = baseRent;
    for (int i = 1; i < owned; ++i) {
        rent = rent * 2;
    }
    return rent;
}