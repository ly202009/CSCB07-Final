#ifndef CAMPUSBUILDING_H
#define CAMPUSBUILDING_H

#include <string>
#include <vector>
#include "OwnableProperty.h"

class Board;

// The 22 academic buildings (CH, HH, LLB, ... MP)
// Tuition comes from a 6-number talbe: 
    // index 0 = no improvements 
    // index 1-4 = study rooms
    // index 5 = cafeteria

class CampusBuilding : public OwnableProperty{
        std::vector<int> tuitions; // the 6 numbers from spec sheet table
        int improvements;
        int improvementCost;
    public:
        CampusBuilding(const std::string &name, int index, MonopolyBlock block, int purchaseCost, int improvementCost, const std::vector<int> &tuitions);
        
        // Needs a full monopoly, not mortgaged, fewer than 5 improvements, and enough money.
        bool buyImprovements(const Board &board);
        
        // Owner gets half the improvement cost back.
        bool sellImprovements(const Board &board);

        int getImprovementCount() const override;
        void setImprovementCount(int count);   // used when loading a saved game
        int getImprovementCost() const;
        int getNetWorthContribution() const override;

        // Going back to the bank also removes all improvements.
        void resetOwner() override;

        int calculateTuition(int diceRoll, const Board &board) const override;
};

#endif