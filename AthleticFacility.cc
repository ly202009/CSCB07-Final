#include "AthleticFacility.h"
#include "Board.h"
#include "Player.h"

AthleticFacility::AthleticFacility(const std::string &name, int index)
    : OwnableProperty{name, index, 150, MonopolyBlock::AthleticBlock},
      oneOwnedMultiplier{4}, twoOwnedMultiplier{10} {}

int AthleticFacility::calculateTuition(int diceRoll, const Board &board) const {
    if (owner == nullptr) return 0;

    int owned = board.countOwnedInBlock(MonopolyBlock::AthleticBlock, *owner);

    if (owned >= 2) {
        return diceRoll * twoOwnedMultiplier;
    }
    return diceRoll * oneOwnedMultiplier;
}