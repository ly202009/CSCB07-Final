#include "SLSquare.h"
#include "UnownableProperty.h"
#include "RimCupManager.h"
#include "Player.h"
#include "GameController.h"
#include <string>
#include <cstdlib>
#include <vector>

using namespace std;

// Random money event
int SLSquare::rollNewPosition(){
  // −200 1/18
  // −100 1/9
  // −50 1/6
  // 25 1/3
  // 50 1/6
  // 100 1/9
  // 200 1/18
  vector<int> odds = {−200,
                      −100,−100,
                      −50,−50,−50,
                      25,25,25,25,25,25,
                      50,50,50,
                      100,100,
                      200};

  // Get a number between 0 and 17
  int pick = rand()%18;
  return odds[pick];
}

SLSquare::SLSquare(string& name, int index, RimCupManager& rimCupManager): UnownableProperty{name, index}, rimCupManager{RimCupManager}{}

void SLSquare::landOn(Player& p, GameController& game){
  // First try to give p a rollUpTheRim
  if(rimCupManager.tryAward(p)){
    return; // Successfully got an award
  }

  // Failed to get an award, move p by some squares
  game.getBoard().sendPlayerTo(rollNewPosition());
}