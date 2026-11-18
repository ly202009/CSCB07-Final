#ifndef BOARD_H
#define BOARD_H
#include <memory>
#include <unordered_map>
#include <vector>
#include <string>

using namespace std;

// Forward declarations
class OwnableProperty;
class Player;
class RimCupManager;

class Board{
  vector<unique_ptr<Square>> squares;
  unordered_map<MonopolyBlock, vector<OwnableProperty*>> monopolyLookup;
  unordered_map<string, vector<OwnableProperty*>> propertyByName;

  public:
    // Move player p's position steps forward, resetting back to 0 if past 39 and adding collect OSAP
    void movePlayer(Player& p, int steps);

    // Set p's position to targetIndex with adding OSAP if collectOSAP is true and targetIndex < p.position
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