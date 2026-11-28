#ifndef COLLECT_OSAP_H
#define COLLECT_OSAP_H
#include "UnownableProperty.h"
#include <string>

class Player;
class GameController;

class CollectOSAP : public UnownableProperty{
  int osapPayout;
  public:
    CollectOSAP(const std::string& name, int index, int payout = 200);
    // Landing or passing OSAP is harmless. The payout is handled by Board since unlike other properties, OSAP is dealt even when passed.
    void landOn(Player& p, GameController& game) override;
    // Returns payout for OSAP
    int getPayout();
};

#endif