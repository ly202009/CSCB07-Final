#include "GoToTims.h"
#include "UnownableProperty.h"
#include "Player.h"
#include "GameController.h"
#include "Board.h"

// timsIndex is 30 by default, but this is changeable either here or in Board when constructing the square
GoToTims::GoToTims(const std::string& name, int index, int timsIndex): UnownableProperty{name, index}, timsIndex{timsIndex}{}
// Use game to send p to TimsLine, set p's inTimsLine to true
void GoToTims::landOn(Player& p, GameController& game){
  p.setInTimsLine(true);
  p.setTurnsInTimsLine(0);
  game.getBoard().sendPlayerTo(p, timsIndex, false);
}