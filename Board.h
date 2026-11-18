#ifndef BOARD_H
#define BOARD_H
#include <memory>
#include <unordered_map>
#include <vector>
#include <string>
#include "Subject.h"
#include "Square.h"
#include "MonopolyBlock.h"

using namespace std;

// Forward declarations
class OwnableProperty;
class Player;
class RimCupManager;

class Board : Subject{
  vector<unique_ptr<Square>> squares;
  unordered_map<MonopolyBlock, vector<OwnableProperty*>> monopolyLookup;
  unordered_map<string, vector<OwnableProperty*>> propertyByName;
    // idk please fill
    void initSquares(RimCupManager& cups);

  public:
    // Move player p's position steps forward, resetting back to 0 if past 39 and adding collect OSAP
    void movePlayer(Player& p, int steps);

    // Set p's position to targetIndex with adding OSAP if collectOSAP is true and targetIndex < p.position
    void sendPlayerTo(Player& p, int targetIndex, bool collectOSAP);

    // Check in block if each property in the block is owned by owner.
    bool isMonopolyOwned(MonopolyBlock block, const Player& owner);

    // Count the properties in block belonging to owner
    int countOwnedInBlock(MonopolyBlock block, const Player& owner);

    // Check if anything on the block has improvements
    bool hasMonopolyImprovements(MonopolyBlock block);

    // Get the Square at index of Board.squares
    Square& getSquare(int index);

    // Get property by name
    OwnableProperty& getProperty(const string& name);
    
    // Return const vector ref of all ownable properties
    const vector<OwnableProperty*>& getAllOwnableProperties();
}

#endif