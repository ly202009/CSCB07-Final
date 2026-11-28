#ifndef BOARD_H
#define BOARD_H
#include <memory>
#include <unordered_map>
#include <vector>
#include <string>
#include "Subject.h"
#include "Square.h"
#include "Player.h"
#include "MonopolyBlock.h"

// Forward declarations
class OwnableProperty;
class RimCupManager;

class Board : public Subject{
  std::vector<std::unique_ptr<Square>> squares;
  std::unordered_map<MonopolyBlock, std::vector<OwnableProperty*>> monopolyLookup;
  std::unordered_map<std::string, OwnableProperty*> propertyByName;
  
  // Create all 40 squares and fill the lookup tables
  void initSquares(RimCupManager& cups);

  // Private helpers for initSquares
  void addSquare(std::unique_ptr<Square> sq);
  void addBuilding(const std::string& name, MonopolyBlock block, int cost, int impCost, const std::vector<int>& tuitions);
  void addResidence(const std::string& name, int cost = 200);
  void addAthletic(const std::string& name, int cost = 150);
  
  public:
    // Constructor for Board
    explicit Board(RimCupManager& cups);

    // Move player p's position steps (positive or negative), resetting back to 0 if past 39 and adding collect OSAP
    // Resets to 39 if below 0
    void movePlayer(Player& p, int steps);

    // Set p's position to targetIndex with adding OSAP if collectOSAP is true and targetIndex <= p.position
    void sendPlayerTo(Player& p, int targetIndex, bool collectOSAP);

    // Returns true if each property in block is owned by owner.
    bool isMonopolyOwned(MonopolyBlock block, const Player& owner) const;

    // Return the number of properties in block belonging to owner
    int countOwnedInBlock(MonopolyBlock block, const Player& owner) const;

    // Return true if anything on the block has improvements
    bool hasMonopolyImprovements(MonopolyBlock block) const;

    // Get the Square at index of Board squares in (0-39)
    Square& getSquare(int index);
    const Square& getSquare(int index) const; // We need this overload in order to allow constant references to use getSquare

    // Returns true if ownable property with name exists on the board
    bool hasProperty(const std::string& name) const;

    // Get property of OwnableProperty with matching name
    OwnableProperty& getProperty(const std::string& name);
    const OwnableProperty& getProperty(const std::string& name) const;
    
    // Return vector of pointers to all ownable properties
    std::vector<OwnableProperty*> getAllOwnableProperties() const;
};

#endif