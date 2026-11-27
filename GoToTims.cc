#include "GoToTims.h"
#include "UnownableProperty.h"
#include "Player.h"
#include "GameController.h"

// timsIndex is 30 by default, but this is changeable either here or in Board when constructing the square
GoToTims(const std::string& name, int index, int timsIndex): UnownableProperty{name, index}, timsIndex{timsIndex}{}
// Use game to send p to TimsLine, set p's inTimsLine to true
void landOn(Player& p, GameController& game){
  p.setInTimsLine(true);
  p.setTurnsInTimsLine(0);
  game.getBoard().sendPlayerTo(p, timsIndex, false);
}