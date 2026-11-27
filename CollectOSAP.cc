#include "CollectOSAP.h"
#include "UnownableProperty.h"
#include "Player.h"
#include "GameController.h"

CollectOSAP::CollectOSAP(const std::string& name, int index, int payout): UnownableProperty{name, index}, osapPayout{payout}, {}
// Landing or passing OSAP is harmless. The payout is handled by Board since unlike other properties, OSAP is dealt even when passed.
void CollectOSAP::landOn(Player& p, GameController& game){
  return;
}
// Returns payout for OSAP
int CollectOSAP::getPayout(){
  return osapPayout;
}