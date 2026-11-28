#include "RimCupManager.h"
#include "Player.h"
#include <unordered_map>
#include <cstdlib>

using namespace std;

RimCupManager::RimCupManager(int maxActiveCups):
    activeCupsTotal{0}, maxActiveCups{maxActiveCups}{

    }
    
// Try to give p an award cup
bool RimCupManager::tryAwardCup(Player& p){
  if(activeCupsTotal >= maxActiveCups){
    return false;
  }

  if(rand()%100 == 0){ // 1 in 100 odds
    char token = p.getToken();
    ++cupCountsByPlayer[token];
    ++activeCupsTotal;
    p.setRimCups(cupCountsByPlayer[token]);
    return true;
  }
  return false;
}

// Cup should get player p out of jail
bool RimCupManager::useCup(Player& p){
  if(p.getRimCups() <= 0 || cupCountsByPlayer[p.getToken()] <= 0){
    return false;
  }
  char token = p.getToken();
  --activeCupsTotal;
  --cupCountsByPlayer[token];
  p.setRimCups(cupCountsByPlayer[token]);
  p.setInTimsLine(false);
  p.setTurnsInTimsLine(0); // Technically redundant but it might be nice to keep
  return true;
}

// Get rid of all of p's cups (bc of bankruptcy)
void RimCupManager::destroyPlayerCups(Player& p){
  char token = p.getToken();
  activeCupsTotal -= cupCountsByPlayer[token];
  cupCountsByPlayer[token] = 0;
  p.setRimCups(0);
}

// Return active cup count
int RimCupManager::getActiveCupsTotal() const{
  return activeCupsTotal;
}


void RimCupManager::setPlayerCups(Player& p, int count){
  char token = p.getToken();
  int diff = count - cupCountsByPlayer[token];
  activeCupsTotal += diff;
  cupCountsByPlayer[token] = count;
  p.setRimCups(count);
}