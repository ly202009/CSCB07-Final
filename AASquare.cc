#include "AASquare.h"
#include "UnownableProperty.h"
#include "RimCupManager.h"
#include "Player.h"
#include "GameController.h"
#include <string>
#include <cstdlib>
#include <vector>

using namespace std;

// Random money event
int AASquare::rollFinancialEvent(){
  // −200 1/18
  // −100 1/9
  // −50 1/6
  // 25 1/3
  // 50 1/6
  // 100 1/9
  // 200 1/18
  vector<int> odds = {-200,
                      -100,-100,
                      -50,-50,-50,
                      25,25,25,25,25,25,
                      50,50,50,
                      100,100,
                      200};

  // Get a number between 0 and 17
  int pick = rand()%18;
  return odds[pick];
}

AASquare::AASquare(const string& name, int index, RimCupManager& rimCupManager): UnownableProperty{name, index}, rimCupManager{rimCupManager}{}

void AASquare::landOn(Player& p, GameController& game){
  // First try to give p a rollUpTheRim
  if(rimCupManager.tryAwardCup(p)){
    return; // Successfully got an award
  }

  int given = rollFinancialEvent();

  if(given >= 0){
    //Failed to get an award, give or take p's money
    p.receive(given);
    game.printMessage(p.getName() + " was given $" + to_string(given) + " by AA.");
  }
  else{
    // lose money: pay the bank or go into debt if they cannot afford it
    int loss = -given;
    game.printMessage(p.getName() + " lost $" + to_string(loss) + " to AA.");
    if(!p.payBank(loss)){
      game.enterBankDebtLoop(p, loss);
    }
  }

  
  
}