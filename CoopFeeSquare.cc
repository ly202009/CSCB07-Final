#include "CoopFeeSquare.h"
#include "UnownableProperty.h"
#include "Player.h"
#include "GameController.h"
#include <string>

using namespace std;

CoopFeeSquare::CoopFeeSquare(const string& name, int index, int coopFee):
    UnownableProperty{name, index}, coopFee{coopFee}{}

void CoopFeeSquare::landOn(Player& p, GameController& game){ // Immediately pay 150 to university
  if(!p.payBank(coopFee)){
    game.enterBankDebtLoop(p, coopFee);
  }
}