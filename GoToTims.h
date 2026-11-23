#ifndef GO_TO_TIMS_H
#define GO_TO_TIMS_H
#include "UnownableProperty.h"

class Player;
class GameController;

class GoToTims : public UnownableProperty{
  int exitFee;
  int maxTurnsInLine;
  public:
    GoToTims(const std::string& name, int index, int exitFee = 50, int maxTurnsInLine = 3);
    // If p isInTimsLine(), then compare how many turns p has been in the line and either increase or force p to pay.
    // Otherwise, do nothing.
    void landOn(Player& p, GameController& game) override;
};

#endif