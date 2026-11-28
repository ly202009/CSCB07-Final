#ifndef SL_SQUARE_H
#define SL_SQUARE_H
#include "UnownableProperty.h"
#include <string>
class RimCupManager;
class Player;
class GameController;

class SLSquare: public UnownableProperty{
  RimCupManager& rimCupManager;
  int rollMovementOffset();
  public:
    SLSquare(const std::string& name, int index, RimCupManager& rimCupManager);

    void landOn(Player& p, GameController& game) override;
};

#endif