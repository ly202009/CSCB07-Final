#include "TimsLine.h"
#include "UnownableProperty.h"
#include "Player.h"
#include "GameController.h"

class Player;
class GameController;

TimsLine(const std::string& name, int index, int exitFee, int maxTurnsInLine): 
UnownableProperty{name, index}, exitFee{exitFee}, maxTurnsInLine{maxTurnsInLine}{}
// If p isInTimsLine(), then compare how many turns p has been in the line and either increase or force p to pay.
// Otherwise, do nothing.
void landOn(Player& p, GameController& game){
  if(p.getIsInTimsLine()){
    
  }
}

// Return true if p is still in tims, otherwise return false
// Also progresses tims escape loop (pay 50, roll doubles, or use roll up the rim)
bool turnInLine(Player& p, Dice& dice, RimCupManager& cups, GameController& game){
  if()
}