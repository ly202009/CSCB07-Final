#ifndef CAMPUS_BUILDING_H
#define CAMPUS_BUILDING_H
#include "OwnableProperty.h"
#include "MonopolyBlock.h"
#include <string>

using namespace std;
class CampusBuilding : public OwnableProperty{
  int impCost;
  vector<int> tuitions;
  int improvements = 0;
  public:
    CampusBuilding(string name, int index, MonopolyBlock block, int cost, int impCost, vector<int> tuitions): 
    OwnableProperty{name, index, cost, block}, impCost{impCost}, tuitions{tuitions}{}

    int getImprovementCount() const{
      return improvements;
    }

    int calculateTuition(int diceRoll, const Board& board) const {
      return 0;
    }

    void addImprovement(){
      ++improvements;
    }
    void removeImprovement(){
      --improvements;
    }
};
#endif