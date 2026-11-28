#include "TuitionSquare.h"
#include "UnownableProperty.h"
#include "Player.h"
#include "GameController.h"
#include <string>
#include <vector>

using namespace std;

TuitionSquare::TuitionSquare(const string& name, int index, int flatFee, double percentageRate):
  UnownableProperty{name, index}, flatFee{flatFee}, percentageRate{percentageRate} {}

void TuitionSquare::landOn(Player& p, GameController& game){
  vector<string> choices = {"fee", "percent"};
  int totalWorth = p.calculateTotalWorth();

  string forcedChoice = game.promptChoice( // Force player to choose between paying 300 or 10% of their total worth
        "Either pay $" + to_string(flatFee) + " or " + to_string(static_cast<int>(percentageRate * 100)) + "% your net worth ($" + to_string(totalWorth) + ") (fee / percent):" ,
        choices);
  
  int amountOwed = (forcedChoice == "fee") ? flatFee : static_cast<int>(totalWorth * percentageRate);

  if(!p.payBank(amountOwed)){
    game.enterBankDebtLoop(p, amountOwed);
  }
  
}