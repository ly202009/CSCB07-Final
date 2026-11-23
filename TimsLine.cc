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
  if(p.getIsInTimsLine())
}