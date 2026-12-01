#include "TimsLine.h"
#include "UnownableProperty.h"
#include "Player.h"
#include "Dice.h"
#include "GameController.h"
#include "RimCupManager.h"
#include "Board.h"
#include <vector>
#include <string>

using namespace std;

TimsLine::TimsLine(const string& name, int index, int exitFee, int maxTurnsInLine): 
UnownableProperty{name, index}, exitFee{exitFee}, maxTurnsInLine{maxTurnsInLine}{}
// Upon landing on this square, nothing should happen.
void TimsLine::landOn(Player& p, GameController& game){
  return;
}

// Return true if p is allowed a roll after this turn, false o/w
// Also progresses tims escape loop (pay 50, roll doubles, or use roll up the rim)
// This function is called by GameController, and it is how we run through a turn in the line.
bool TimsLine::turnInLine(Player& p, Dice& dice, RimCupManager& cups, GameController& game){
  // Go through the full turn in line
  // 1. Ask player if they want to use 50$ or a cup to leave or to just roll
  // 2. Roll for doubles, if success, then move forward by total of that roll
  // 3. If third turn then force player to choose 50$ or cup to leave
  // 4. Resolve debt
  vector<string> choices = {"roll"};
  if (p.canAfford(exitFee)) {
    choices.push_back("pay 50");
  }
  if (p.getRimCups() > 0) {
    choices.push_back("use cup");
  }

  string choice = game.promptChoice("You are in Tims Line. Choose an action (roll / pay 50 / use cup):", choices);

  if(choice == "pay 50"){
    p.payBank(exitFee);
    p.setInTimsLine(false);
    p.setTurnsInTimsLine(0);
    game.printMessage(p.getName() + " paid 50! They have escaped Tims!");
    return true; // Left before rolling -> Take normal roll
  }

  if(choice == "use cup"){
    cups.useCup(p);
    p.setInTimsLine(false);
    p.setTurnsInTimsLine(0);
    game.printMessage(p.getName() + " used a rim cup! They have escaped Tims!");
    return true;  // Left before rolling -> Take normal roll
  }

  // 2. Roll for doubles
  int total = dice.roll();

  if(dice.isDoubles()){
    // Player is now free
    dice.resetStreak(); // No bonus roll
    p.setInTimsLine(false);
    p.setTurnsInTimsLine(0);
    game.printMessage(p.getName() + " rolled doubles! They have escaped Tims!");

    Board& board = game.getBoard();
    board.movePlayer(p, total);
    board.getSquare(p.getPosition()).landOn(p, game);
    return false;
  }

  // 3. Check if it's the 3rd turn
  // Did not roll doubles
  int turns = p.getTurnsInTimsLine() + 1;
  p.setTurnsInTimsLine(turns);

  if(turns < maxTurnsInLine){
    return false; // Player did not leave tims, roll is spent
  }

  string forcedChoice = "pay";
  if (p.getRimCups() > 0) {
    forcedChoice = game.promptChoice(
        "Third turn in Tims Line. Pay $50 or use a Rim Cup? (pay / cup):",
        {"pay", "cup"});
  }

  if(forcedChoice == "cup"){
    cups.useCup(p);
    p.setInTimsLine(false);
    p.setTurnsInTimsLine(0);

    Board& board = game.getBoard();
    board.movePlayer(p, total);
    board.getSquare(p.getPosition()).landOn(p, game);
    game.printMessage(p.getName() + " used a rim cup! They have escaped Tims!");
    return false; // No roll if forced
  }

  // 4. Pay $50 or resolve debt
  if (p.canAfford(exitFee)) {
    p.payBank(exitFee);
  } else {
    game.enterBankDebtLoop(p, exitFee);
    if (p.isBankrupt()) {
      return false; // No roll if forced
    }
  }

  // Debt resolved (or paid upfront on turn 3) -> leave line and move by this roll
  p.setInTimsLine(false);
  p.setTurnsInTimsLine(0);
  game.printMessage(p.getName() + " paid 50! They have escaped Tims!");

  Board& board = game.getBoard();
  board.movePlayer(p, total);
  board.getSquare(p.getPosition()).landOn(p, game);
  return false; // No roll if forced
}