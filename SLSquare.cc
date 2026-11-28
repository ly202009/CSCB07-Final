#include "SLSquare.h"
#include "UnownableProperty.h"
#include "RimCupManager.h"
#include "Player.h"
#include "GameController.h"
#include "Board.h"
#include <string>
#include <cstdlib>
#include <vector>

using namespace std;

// Random money event
int SLSquare::rollMovementOffset(){
  // Back 3 1/8
  // Back 2 1/6
  // Back 1 1/6
  // Forward 1 1/8
  // Forward 2 1/6
  // Forward 3 1/6
  // Go to Tims Line 1/24
  // Advance to Collect OSAP 1/24
  vector<int> odds = {-3,-3,-3,  
                      -2,-2,-2,-2,
                      -1,-1,-1,-1,
                      1,1,1,
                      2,2,2,2,
                      3,3,3,3};

  // Get a number between 0 and 21
  int pick = rand()%22;
  return odds[pick];
}

SLSquare::SLSquare(const string& name, int index, RimCupManager& rimCupManager): 
                UnownableProperty{name, index}, rimCupManager{rimCupManager}{}

void SLSquare::landOn(Player& p, GameController& game){
  // First try to give p a rollUpTheRim
  if(rimCupManager.tryAwardCup(p)){
    game.printMessage(p.getName() + " won a Roll Up the Rim Cup!");
    return; // Successfully got an award
  }

  // Try to send p to jail or to OSAP
  // The statistics is basically 1/24 overall, BUT since we have split up
  // the first and second probabilities, we need to keep in mind mutual
  // exclusiveness. FINALLY MY STAB52 KNOWLEDGE IS USEFUL.
  // The odds we want to reflect is 1/24 for any of the outcomes in its singular form
  // If we have a 22/24 chance of not getting either Go To Tims or Advance To OSAP,
  // Then 22/24 * 1/22 = 1/24, which is correct.
  // We also have 1/24 for both options.

  int roll = rand()%24;
  Board& board = game.getBoard();
  if(roll == 0){ // Consider this Go To Tims
    board.sendPlayerTo(p, 10, false);
    p.setInTimsLine(true);
    p.setTurnsInTimsLine(0);
    game.printMessage(p.getName() + " was sent to Tims Line!");
    // Turn should just end just like go to jail in Monopoly
    return;
  }else if(roll == 1){ // Consider this Advance To OSAP
    board.sendPlayerTo(p, 0, true); // Board should handle OSAP collection itself
    game.printMessage(p.getName() + " advanced to Collect OSAP!");
    return;
  }

  // Failed to get severe punishments, move p by some steps
  int steps = rollMovementOffset();
  board.movePlayer(p, steps);
  // We also need to broadcast the message of how many steps the player moved and where they are:
  game.printMessage("Moved " + to_string(steps) + " steps. " + p.getName() + " is now on " + board.getSquare(p.getPosition()).getName() + ".");
  board.getSquare(p.getPosition()).landOn(p, game);
}