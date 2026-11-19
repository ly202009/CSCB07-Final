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
#include <array>
#include <utility>

using namespace std;


  // vector<unique_ptr<Square>> squares;
  // unordered_map<MonopolyBlock, vector<OwnableProperty*>> monopolyLookup;
  // unordered_map<string, OwnableProperty*> propertyByName;
  


// Create all 40 squares and fill the lookup tables
void Board::initSquares(RimCupManager& cups){
  squares.clear();
  squares.reserve(40);
  monopolyLookup.clear();
  propertyByName.clear();

  // Helper for unownable squares
  auto addSquare(unique_ptr<Square> sq){
    squares.push_back(move(sq));
  };

  // Helper for academic buildings (adds squares, monopolyLookup, and propertyByName)
  auto addBuilding(const string& name, MonopolyBlock block, int cost, int impCost, array<int, 6> tuitions){
    int idx = static_cast<int>(squares.size());
    auto prop = make_unique<CampusBuilding>(name, idx, block, cost, impCost, tuitions);
    OwnableProperty* raw = prop.get();
    squares.push_back(move(prop));
    monopolyLookup[block].push_back(raw);
    propertyByName[name] = raw;
  };

  // Helper for residences
  auto addResidence(const string& name, int cost = 200){
    int idx = static_cast<int>(squares.size());
    auto prop = make_unique<Residence>(name, idx, MonopolyBlock::ResidenceBlock, cost);
    OwnableProperty* raw = prop.get();
    squares.push_back(move(prop));
    monopolyLookup[MonopolyBlock::ResidenceBlock].push_back(raw);
    propertyByName[name] = raw;
  };

  // Helper for athletic facilities
  auto addAthletic(const string& name, int cost = 150){
    int idx = static_cast<int>(squares.size());
    auto prop = make_unique<AthleticFacility>(name, idx, MonopolyBlock::AthleticBlock, cost);
    OwnableProperty* raw = prop.get();
    squares.push_back(move(prop));
    monopolyLookup[MonopolyBlock::AthleticBlock].push_back(raw);
    propertyByName[name] = raw;
  };

  // ---- Indices 0 - 9 (Bottom Row) ----
  addSquare(make_unique<CollectOSAP>("COLLECT OSAP", 0));
  addBuilding("AL", MonopolyBlock::Arts1, 40, 50, {2, 10, 30, 90, 160, 250});
  addSquare(make_unique<SLSquare>("SLC", 2, cups));
  addBuilding("ML", MonopolyBlock::Arts1, 60, 50, {4, 20, 60, 180, 320, 450});
  addSquare(make_unique<TuitionSquare>("TUITION", 4));
  addResidence("MKV");
  addBuilding("ECH", MonopolyBlock::Arts2, 100, 50, {6, 30, 90, 270, 400, 550});
  addSquare(make_unique<AASquare>("NEEDLES HALL", 7, cups));
  addBuilding("PAS", MonopolyBlock::Arts2, 100, 50, {6, 30, 90, 270, 400, 550});
  addBuilding("HH", MonopolyBlock::Arts2, 120, 50, {8, 40, 100, 300, 450, 600});

  // ---- Indices 10 - 19 (Left Column) ----
  addSquare(make_unique<TimsLine>("DC TIMS LINE", 10));
  addBuilding("RCH", MonopolyBlock::Eng, 140, 100, {10, 50, 150, 450, 625, 750});
  addAthletic("PAC");
  addBuilding("DWE", MonopolyBlock::Eng, 140, 100, {10, 50, 150, 450, 625, 750});
  addBuilding("CPH", MonopolyBlock::Eng, 160, 100, {12, 60, 180, 500, 700, 900});
  addResidence("UWP");
  addBuilding("LHI", MonopolyBlock::Health, 180, 100, {14, 70, 200, 550, 750, 950});
  addSquare(make_unique<SLSquare>("SLC", 17, cups));
  addBuilding("BMH", MonopolyBlock::Health, 180, 100, {14, 70, 200, 550, 750, 950});
  addBuilding("OPT", MonopolyBlock::Health, 200, 100, {16, 80, 220, 600, 800, 1000});

  // ---- Indices 20 - 29 (Top Row) ----
  addSquare(make_unique<RaccoonRaid>("RACCOON RAID", 20));
  addBuilding("EV1", MonopolyBlock::Env, 220, 150, {18, 90, 250, 700, 875, 1050});
  addSquare(make_unique<AASquare>("NEEDLES HALL", 22, cups));
  addBuilding("EV2", MonopolyBlock::Env, 220, 150, {18, 90, 250, 700, 875, 1050});
  addBuilding("EV3", MonopolyBlock::Env, 240, 150, {20, 100, 300, 750, 925, 1100});
  addResidence("V1");
  addBuilding("PHYS", MonopolyBlock::Sci1, 260, 150, {22, 110, 330, 800, 975, 1150});
  addBuilding("B1", MonopolyBlock::Sci1, 260, 150, {22, 110, 330, 800, 975, 1150});
  addAthletic("CIF");
  addBuilding("B2", MonopolyBlock::Sci1, 280, 150, {24, 120, 360, 850, 1025, 1200});

  // ---- Indices 30 - 39 (Right Column) ----
  addSquare(make_unique<GoToTims>("GO TO TIMS", 30));
  addBuilding("EIT", MonopolyBlock::Sci2, 300, 200, {26, 130, 390, 900, 1100, 1275});
  addBuilding("ESC", MonopolyBlock::Sci2, 300, 200, {26, 130, 390, 900, 1100, 1275});
  addSquare(make_unique<SLSquare>("SLC", 33, cups));
  addBuilding("C2", MonopolyBlock::Sci2, 320, 200, {28, 150, 450, 1000, 1200, 1400});
  addResidence("REV");
  addSquare(make_unique<AASquare>("NEEDLES HALL", 36, cups));
  addBuilding("MC", MonopolyBlock::Math, 350, 200, {35, 175, 500, 1100, 1300, 1500});
  addSquare(make_unique<CoopFeeSquare>("COOP FEE", 38));
  addBuilding("DC", MonopolyBlock::Math, 400, 200, {50, 200, 600, 1400, 1700, 2000});
}

// Constructor for Board
Board::Board(RimCupManager& cups){
  initSquares(cups);
}

// Move player p's position steps (positive or negative), resetting back to 0 if past 39 and adding collect OSAP
// Resets to 39 if below 0
void movePlayer(Player& p, int steps){
  int newPos = p.getPosition() + steps;
  if(newPos > 39){
    newPos -= 40;
  }

  p.setPosition(newPos);
}

// Set p's position to targetIndex with adding OSAP if collectOSAP is true and targetIndex <= p.position
void sendPlayerTo(Player& p, int targetIndex, bool collectOSAP){
  p
}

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
bool hasProperty(const string& name) const;

// Get property of OwnableProperty with matching name
OwnableProperty& getProperty(const string& name);
const OwnableProperty& getProperty(const string& name) const;

// Return vector of pointers to all ownable properties
vector<OwnableProperty*> getAllOwnableProperties() const;