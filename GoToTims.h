#ifndef GO_TO_TIMS_H
#define GO_TO_TIMS_H
#include "UnownableProperty.h"
#include <string>

class Player;
class GameController;

class GoToTims : public UnownableProperty{
  int timsIndex;
  public:
    // timsIndex is 30 by default, but this is changeable either here or in Board when constructing the square
    GoToTims(const std::string& name, int index, int timsIndex = 30);
    // Use game to send p to TimsLine, set p's inTimsLine to true
    void landOn(Player& p, GameController& game) override;
};

#endif