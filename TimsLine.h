#ifndef TIMS_LINE_H
#define TIMS_LINE_H
#include "UnownableProperty.h"
#include <string>

class Player;
class GameController;

class TimsLine : public UnownableProperty{
  int exitFee;
  int maxTurnsInLine;
  public:
    TimsLine(const std::string& name, int index, int exitFee = 50, int maxTurnsInLine = 3);
    // If p isInTimsLine(), then compare how many turns p has been in the line and either increase or force p to pay.
    // Otherwise, do nothing.
    void landOn(Player& p, GameController& game) override;
};

#endif