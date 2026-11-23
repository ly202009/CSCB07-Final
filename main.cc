#include "TextDisplay.h"
#include "Board.h"
#include "Player.h"
#include "CampusBuilding.h"
#include <vector>
#include <memory>
#include <iostream>

using namespace std;

int main(){
  Board board;
  vector<unique_ptr<Player>> players = {};

  const char tokens[8] = {'R', 'B', 'D', 'P', 'S', '$', 'L', 'H'};
  for (int i = 0; i < 8; ++i) {
    players.push_back(make_unique<Player>("P" + to_string(i), tokens[i], 0));
  }

  TextDisplay txt(board, players);
  board.attach(&txt);
  board.notifyObservers();
  txt.printBoard();

  string word;
  while(cin >> word){
    if(word == "quit"){
      break;
    }else if(word == "move"){
      int playeridx, boardidx = 0;
      cin >> playeridx;
      cin >> boardidx;
      board.sendPlayerTo(*players[playeridx], boardidx, false);
    }else if(word == "improve"){
      int boardidx = 0;
      cin >> boardidx;
      if(auto* building = dynamic_cast<CampusBuilding*>(&board.getSquare(boardidx))){
        building->addImprovement();
      }
    }else if(word == "unimprove"){
      int boardidx = 0;
      cin >> boardidx;
      if(auto* building = dynamic_cast<CampusBuilding*>(&board.getSquare(boardidx))){
        building->removeImprovement();
      }
    }else{
      txt.printBoard();
      cout << "Invalid command\n";
      continue;
    }
    txt.notify(board);
    txt.printBoard();
  }
  return 0;
}