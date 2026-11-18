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
  std::vector<std::unique_ptr<Square>> squares;
  std::unordered_map<MonopolyBlock, std::vector<OwnableProperty*>> monopolyLookup;
  std::unordered_map<std::string, OwnableProperty*> propertyByName;
  
  // Create all 40 squares and fill the lookup tables
  void initSquares(RimCupManager& cups);

  public:
    // Constructor for Board
    explicit Board(RimCupManager& cups);

    // Move player p's position steps (positive or negative), resetting back to 0 if past 39 and adding collect OSAP
    // Resets to 39 if below 0
    void movePlayer(Player& p, int steps);

    // Set p's position to targetIndex with adding OSAP if collectOSAP is true and targetIndex <= p.position
    void sendPlayerTo(Player& p, int targetIndex, bool collectOSAP);

    // Returns true if each property in block is owned by owner.
    bool isMonopolyOwned(MonopolyBlock block, const Player& owner);

    // Return the number of properties in block belonging to owner
    int countOwnedInBlock(MonopolyBlock block, const Player& owner);

    // Return true if anything on the block has improvements
    bool hasMonopolyImprovements(MonopolyBlock block);

    // Get the Square at index of Board.squares in (0-39)
    Square& getSquare(int index);
    const Square& getSquare(int index) const;

    // Get property by name
    OwnableProperty& getProperty(const string& name);
    
    // Return const vector ref of all ownable properties
    const vector<OwnableProperty*>& getAllOwnableProperties();
};

#endif