#ifndef COOP_FEE_SQUARE_H
#define COOP_FEE_SQUARE_H
#include "UnownableProperty.h"
#include <string>
class Player;
class GameController;

class CoopFeeSquare: public UnownableProperty{
  int coopFee;
  public:
    CoopFeeSquare(const std::string& name, int index, int coopFee = 150);

    void landOn(Player& p, GameController& game) override;
};

#endif