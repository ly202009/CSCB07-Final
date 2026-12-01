#include "CampusBuilding.h"
#include "Board.h"
#include "Player.h"

//ctor
CampusBuilding::CampusBuilding(const std::string &name, int index, MonopolyBlock block, int purchaseCost,
                               int improvementCost, const std::vector<int> &tuitions)
    : OwnableProperty{name, index, purchaseCost, block},
      tuitions{tuitions}, improvements{0}, improvementCost{improvementCost} {}

// diceRoll isn't used here as only AthleticFacility requires it.
int CampusBuilding::calculateTuition(int diceRoll, const Board &board) const {
    if (owner == nullptr) return 0;

    // Full monopoly with no improvements: double tuition
    if (improvements == 0 && board.isMonopolyOwned(block, *owner)) {
        return tuitions[0] * 2;
    }
    return tuitions[improvements];
}

bool CampusBuilding::buyImprovements(Board &board) {
    if (owner == nullptr || mortgaged) return false;
    if (!board.isMonopolyOwned(block, *owner)) return false;
    if (improvements >= 5) return false;
    if (!owner->payBank(improvementCost)) return false;
    ++improvements;
    board.notifyObservers();
    return true;
}

// board parameter isn't used yet but it's there in case we add the "even build" rule as a bonus.
bool CampusBuilding::sellImprovements(const Board &board) {
    if (owner == nullptr || improvements <= 0) return false;
    --improvements;
    owner->receive(improvementCost / 2);
    return true;
}

int CampusBuilding::getImprovementCount() const {
    return improvements;
}

void CampusBuilding::setImprovementCount(int count) {
    improvements = count;
}

int CampusBuilding::getImprovementCost() const {
    return improvementCost;
}

// Printed price + what was paid for each improvement (for Tuition's 10% option)
int CampusBuilding::getNetWorthContribution() const {
    return purchaseCost + improvements * improvementCost;
}

void CampusBuilding::resetOwner() {
    OwnableProperty::resetOwner();
    improvements = 0;
}