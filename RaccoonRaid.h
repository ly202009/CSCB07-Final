#ifndef RACCOON_RAID_H
#define RACCOON_RAID_H
#include "UnownableProperty.h"

class Player;
class GameController;

class RaccoonRaid : public UnownableProperty{
  int exitFee;
  int maxTurnsInLine;
  public:
    RaccoonRaid(const std::string& name, int index, int exitFee = 50, int maxTurnsInLine = 3);
    // Nothing happens
    void landOn(Player& p, GameController& game) override;
};

#endif