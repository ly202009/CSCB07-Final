#ifndef AA_SQUARE_H
#define AA_SQUARE_H
#include "UnownableProperty.h"
#include <string>
class RimCupManager;
class Player;
class GameController;

class AASquare: public UnownableProperty{
  RimCupManager& rimCupManager;
  int rollFinancialEvent();
  public:
    AASquare(const std::string& name, int index, RimCupManager& rimCupManager);

    void landOn(Player& p, GameController& game) override;
};

#endif