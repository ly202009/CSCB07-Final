#ifndef TUITION_SQUARE_H
#define TUITION_SQUARE_H
#include "UnownableProperty.h"
#include <string>
class Player;
class GameController;

class TuitionSquare: public UnownableProperty{
  int flatFee;
  double percentageRate;
  public:
    TuitionSquare(const std::string& name, int index, int flatFee = 300, double percentageRate = 0.1);

    void landOn(Player& p, GameController& game) override;
};

#endif