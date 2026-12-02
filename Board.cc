#include "Board.h"
#include "OwnableProperty.h"
#include "CampusBuilding.h"
#include "Residence.h"
#include "AthleticFacility.h"
#include "CollectOSAP.h"
#include "TimsLine.h"
#include "GoToTims.h"
#include "RaccoonRaid.h"
#include "TuitionSquare.h"
#include "CoopFeeSquare.h"
#include "SLSquare.h"
#include "AASquare.h"
#include "RimCupManager.h"
#include <utility>
#include <iostream>
#include <stdexcept>

using namespace std;
  
// Helper for unownable squares
void Board::addSquare(unique_ptr<Square> sq){
  squares.push_back(move(sq));
};

// Helper for academic buildings (adds squares, monopolyLookup, and propertyByName)
void Board::addBuilding(const string& name, MonopolyBlock block, int cost, int impCost, const vector<int> &tuitions){
  int idx = static_cast<int>(squares.size());
  auto prop = make_unique<CampusBuilding>(name, idx, block, cost, impCost, tuitions);
  OwnableProperty* raw = prop.get();
  squares.push_back(move(prop));
  monopolyLookup[block].push_back(raw);
  propertyByName[name] = raw;
};

// Helper for residences
void Board::addResidence(const string& name, int cost){
  int idx = static_cast<int>(squares.size());
  auto prop = make_unique<Residence>(name, idx, MonopolyBlock::ResidenceBlock, cost);
  OwnableProperty* raw = prop.get();
  squares.push_back(move(prop));
  monopolyLookup[MonopolyBlock::ResidenceBlock].push_back(raw);
  propertyByName[name] = raw;
};

// Helper for athletic facilities
void Board::addAthletic(const string& name, int cost){
  int idx = static_cast<int>(squares.size());
  auto prop = make_unique<AthleticFacility>(name, idx, MonopolyBlock::AthleticBlock, cost);
  OwnableProperty* raw = prop.get();
  squares.push_back(move(prop));
  monopolyLookup[MonopolyBlock::AthleticBlock].push_back(raw);
  propertyByName[name] = raw;
};

// Create all 40 squares and fill the lookup tables
void Board::initSquares(RimCupManager& cups){
  squares.clear();
  squares.reserve(40);
  monopolyLookup.clear();
  propertyByName.clear();

  // ---- Indices 0 - 9 (Bottom Row) ----
  addSquare(make_unique<CollectOSAP>("COLLECT OSAP", 0));
  addBuilding("CH", MonopolyBlock::Heritage, 40, 50, {2, 10, 30, 90, 160, 250});
  addSquare(make_unique<SLSquare>("SL", 2, cups));
  addBuilding("HH", MonopolyBlock::Heritage, 60, 50, {4, 20, 60, 180, 320, 450});
  addSquare(make_unique<TuitionSquare>("TUITION", 4));
  addResidence("JF");
  addBuilding("LLB", MonopolyBlock::Culture, 100, 50, {6, 30, 90, 270, 400, 550});
  addSquare(make_unique<AASquare>("ARTS & ADMIN", 7, cups));
  addBuilding("DMG", MonopolyBlock::Culture, 100, 50, {6, 30, 90, 270, 400, 550});
  addBuilding("ML", MonopolyBlock::Culture, 120, 50, {8, 40, 100, 300, 450, 600});

  // ---- Indices 10 - 19 (Left Column) ----
  addSquare(make_unique<TimsLine>("Tims Line", 10));
  addBuilding("CF", MonopolyBlock::Outdoors, 140, 100, {10, 50, 150, 450, 625, 750});
  addAthletic("AQ");
  addBuilding("UMG", MonopolyBlock::Outdoors, 140, 100, {10, 50, 150, 450, 625, 750});
  addBuilding("BD", MonopolyBlock::Outdoors, 160, 100, {12, 60, 180, 500, 700, 900});
  addResidence("HC");
  addBuilding("HW", MonopolyBlock::Core, 180, 100, {14, 70, 200, 550, 750, 950});
  addSquare(make_unique<SLSquare>("SL", 17, cups));
  addBuilding("BV", MonopolyBlock::Core, 180, 100, {14, 70, 200, 550, 750, 950});
  addBuilding("AC", MonopolyBlock::Core, 200, 100, {16, 80, 220, 600, 800, 1000});

  // ---- Indices 20 - 29 (Top Row) ----
  addSquare(make_unique<RaccoonRaid>("Raccoon Raid", 20));
  addBuilding("IC", MonopolyBlock::Learning, 220, 150, {18, 90, 250, 700, 875, 1050});
  addSquare(make_unique<AASquare>("ARTS & ADMIN", 22, cups));
  addBuilding("HL", MonopolyBlock::Learning, 220, 150, {18, 90, 250, 700, 875, 1050});
  addBuilding("IA", MonopolyBlock::Learning, 240, 150, {20, 100, 300, 750, 925, 1100});
  addResidence("ASP");
  addBuilding("EV", MonopolyBlock::North, 260, 150, {22, 110, 330, 800, 975, 1150});
  addBuilding("SY", MonopolyBlock::North, 260, 150, {22, 110, 330, 800, 975, 1150});
  addAthletic("TC");
  addBuilding("ETP", MonopolyBlock::North, 280, 150, {24, 120, 360, 850, 1025, 1200});

  // ---- Indices 30 - 39 (Right Column) ----
  addSquare(make_unique<GoToTims>("GO TO TIMS", 30));
  addBuilding("IH", MonopolyBlock::Community, 300, 200, {26, 130, 390, 900, 1100, 1275});
  addBuilding("KW", MonopolyBlock::Community, 300, 200, {26, 130, 390, 900, 1100, 1275});
  addSquare(make_unique<SLSquare>("SL", 33, cups));
  addBuilding("AM", MonopolyBlock::Community, 320, 200, {28, 150, 450, 1000, 1200, 1400});
  addResidence("KOA");
  addSquare(make_unique<AASquare>("ARTS & ADMIN", 36, cups));
  addBuilding("SW", MonopolyBlock::Flagship, 350, 200, {35, 175, 500, 1100, 1300, 1500});
  addSquare(make_unique<CoopFeeSquare>("CO-OP FEE", 38));
  addBuilding("MP", MonopolyBlock::Flagship, 400, 200, {50, 200, 600, 1400, 1700, 2000});
}

// Constructor for Board
Board::Board(RimCupManager& cups){
  initSquares(cups);
}

// Move player p's position steps (positive or negative), resetting back to 0 if past 39 and adding collect OSAP
// Resets to 39 if below 0
//NEW: added Collect OSAP message
void Board::movePlayer(Player& p, int steps, bool announceOSAPMessage){
    int newPos = p.getPosition() + steps;

    while(newPos > 39){
        newPos -= 40;

        int osapPay = dynamic_cast<CollectOSAP&>(*(squares[0])).getPayout();
        p.receive(osapPay);

        if (announceOSAPMessage) {
            cout << p.getName() << (newPos == 0 ? " landed on" : " passed")
                 << " Collect OSAP and received $" << osapPay << ".\n";
        }
    }

    while(newPos < 0){
        newPos += 40;
    }

    p.setPosition(newPos);
    notifyObservers();
}

// Set p's position to targetIndex with adding OSAP if collectOSAP is true and targetIndex < p.position
//NEW: added collect OSAP msg
void Board::sendPlayerTo(Player& p, int targetIndex, bool collectOSAP){
    while(targetIndex > 39 || targetIndex < 0){
        targetIndex += targetIndex > 39 ? -40 : 40;
    }

    if(collectOSAP && targetIndex < p.getPosition()){
        int osapPay = dynamic_cast<CollectOSAP&>(*(squares[0])).getPayout();
        p.receive(osapPay);

        cout << p.getName() << (targetIndex == 0 ? " landed on" : " passed")
             << " Collect OSAP and received $" << osapPay << ".\n";
    }

    p.setPosition(targetIndex);
    notifyObservers();
}

// Returns true if each property in block is owned by owner.
bool Board::isMonopolyOwned(MonopolyBlock block, const Player& owner) const{
  for(auto i : monopolyLookup.at(block)){
    if(i->getOwner() != &owner){ // Check owner addresses do not match
      return false;
    }
  }
  return true;
}

// Return the number of properties in block belonging to owner
int Board::countOwnedInBlock(MonopolyBlock block, const Player& owner) const{
  int count = 0;
  for(auto i : monopolyLookup.at(block)){
    if(i->getOwner() == &owner){ // Check the owner addresses match
      ++count;
    }
  }
  return count;
}

// Return true if anything on the block has improvements
bool Board::hasMonopolyImprovements(MonopolyBlock block) const{
  for(auto i : monopolyLookup.at(block)){
    if(i->getImprovementCount()){ // i has 1 or more improvments
      return true;
    }
  }
  return false; // none of the properties in block had improvements
}

// Get the Square at index of Board squares in (0-39)
Square& Board::getSquare(int index){
  // while(index > 39 || index < 0){ // Shift index until in 0-39 range
  //   index += index > 39 ? -40 : 40;
  // }

  // ^^^ Removed because it allows for undefined behaviour, we want to catch undefined behaviour
  if(index > 39 || index < 0){
    throw runtime_error("Board::getSquare(index) index must be in [0, 39].");
  }

  return *squares[index];
}
const Square& Board::getSquare(int index) const{ // We need this overload in order to allow constant references to use getSquare
  if(index > 39 || index < 0){
    throw runtime_error("Board::getSquare(index) index must be in [0, 39].");
  }

  return *squares[index];
}

// Returns true if ownable property with name exists on the board
bool Board::hasProperty(const string& name) const{
  if(propertyByName.find(name) != propertyByName.end()){
    return true;
  }
  return false;
}

// Get property of OwnableProperty with matching name
OwnableProperty& Board::getProperty(const string& name){
  if(hasProperty(name)){
    return *propertyByName.at(name);
  }
  throw runtime_error("Board::getProperty(name) needs to have an existing name inputted.");
}

const OwnableProperty& Board::getProperty(const string& name) const{
  if(hasProperty(name)){
    return *propertyByName.at(name);
  }
  throw runtime_error("Board::getProperty(name) needs to have an existing name inputted.");
}

// Return vector of pointers to all ownable properties
vector<OwnableProperty*> Board::getAllOwnableProperties() const{
  vector<OwnableProperty*> allProps;
  for(const auto& i : squares){
    if(auto* prop = dynamic_cast<OwnableProperty*>(i.get())){
      allProps.push_back(prop);
    }
  }
  return allProps;
}