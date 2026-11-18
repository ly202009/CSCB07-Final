#include <Board.h>

using namespace std;

void movePlayer(Player& p, int steps){
  int newPos = p.getPosition() + steps;
  if(newPos > 39){
    newPos -= 40;
  }

  p.setPosition(newPos);
}

void sendPlayerTo(Player& p, int targetIndex, bool collectOSAP);
bool isMonopolyOwned(MonopolyBlock block, const Player& owner);
int countOwnedInBlock(block: MonopolyBlock, owner: const Player&) : int
bool hasMonopolyImprovements(MonopolyBlock block);
Square& getSquare(int index);
OwnableProperty& getProperty(const string& name);
const vector<OwnableProperty*>& getAllOwnableProperties();
void initSquares(RimCupManager& cups);