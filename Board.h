#ifndef BOARD_H
#define BOARD_H
#include <memory>
#include <iostream>
#include <unordered_map>

using namespace std;

class Board{
  vector<unique_ptr<Square>> squares;
  unordered_map<MonopolyBlock, vector<OwnableProperty*>> monopolyLookup;
  unordered_map<string, vector<OwnableProperty*>> propertyByName;

  public:
    void movePlayer(Player& p, int steps);
    void sendPlayerTo(Player& p, int targetIndex, bool collectOSAP);
    bool isMonopolyOwned(MonopolyBlock block, const Player& owner);
    int countOwnedInBlock(block: MonopolyBlock, owner: const Player&) : int
    bool hasMonopolyImprovements(MonopolyBlock block);
    Square& getSquare(int index);
    OwnableProperty& getProperty(const string& name);
    const vector<OwnableProperty*>& getAllOwnableProperties();
    void initSquares(RimCupManager& cups);
}

#endif