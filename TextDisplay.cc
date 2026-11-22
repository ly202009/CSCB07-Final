#include <memory>
#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include "Observer.h"
#include "Board.h"
#include "Player.h"
#include "Subject.h"
#include "TextDisplay.h"

using namespace std;

const string EMPTY_BOARD = R"(
_________________________________________________________________________________________
|Raccoon|       |ARTS & |       |       |ASP    |       |       |TC     |       |GO TO  |
|Raid   |-------|ADMIN  |-------|-------|       |-------|-------|       |-------|TIMS   |
|       |IC     |       |HL     |IA     |       |EV     |SY     |       |ETP    |       |
|       |       |       |       |       |       |       |       |       |       |       |
|_______|_______|_______|_______|_______|_______|_______|_______|_______|_______|_______|
|       |                                                                       |       |
|-------|                                                                       |-------|
|AC     |                                                                       |IH     |
|       |                                                                       |       |
|_______|                                                                       |_______|
|       |                                                                       |       |
|-------|                                                                       |-------|
|BV     |                                                                       |KW     |
|       |                                                                       |       |
|_______|                                                                       |_______|
|SL     |                                                                       |SL     |
|       |                                                                       |       |
|       |                                                                       |       |
|       |            ______________________________________________             |       |
|_______|           |                                              |            |_______|
|       |           |  ###  ###  ##  ###   ##  ###   ##  #    #  # |            |       |
|-------|           | #    #    #  # #  # #  # #  # #  # #    #  # |            |-------|
|HW     |           |  ##  #    #### ###  #  # ###  #  # #     ##  |            |AM     |
|       |           |    # #    #  # #  # #  # #    #  # #     ##  |            |       |
|_______|           | ###   ### #  # ###   ##  #     ##  ####  ##  |            |_______|
|HC     |           |______________________________________________|            |KOA    |
|       |                                                                       |       |
|       |                                                                       |       |
|       |                                                                       |       |
|_______|                                                                       |_______|
|       |                                                                       |ARTS & |
|-------|                                                                       |ADMIN  |
|BD     |                                                                       |       |
|       |                                                                       |       |
|_______|                                                                       |_______|
|       |                                                                       |       |
|-------|                                                                       |-------|
|UMG    |                                                                       |SW     |
|       |                                                                       |       |
|_______|                                                                       |_______|
|AQ     |                                                                       |CO-OP  |
|       |                                                                       |FEE    |
|       |                                                                       |       |
|       |                                                                       |       |
|_______|                                                                       |_______|
|       |                                                                       |       |
|-------|                                                                       |-------|
|CF     |                                                                       |MP     |
|       |                                                                       |       |
|_______|_______________________________________________________________________|_______|
|Tims   |       |       |ARTS & |       |JF     |TUITION|       |SL     |       |COLLECT|
|Line   |-------|-------|ADMIN  |-------|       |       |-------|       |-------|OSAP   |
|       |ML     |DMG    |       |LLB    |       |       |HH     |       |CH     |       |
|       |       |       |       |       |       |       |       |       |       |       |
|_______|_______|_______|_______|_______|_______|_______|_______|_______|_______|_______|)";


// Helper function to quickly fill up remaining slots of some set string size with filler
// Similar to iomanip's setfill() but for strings
string fillIn(string curr, int max, char filler){
  string s = curr;
  for(int i = curr.length() - 1; i < max; i++){
    s += filler;
  }
  return s;
}

// Refresh only single cell in grid with new state, check index is in [0, 39]
void TextDisplay::updateSquareCell(int squareIndex){
  if(squareIndex < 0 || squareIndex > 39) return;
  
  // Get the square row and column from squareIndex
  int squareRow = -1;
  int squareColumn = -1;
  if(squareIndex <= 10 || (squareIndex >= 20 && squareIndex <= 30)){ // Check if squareIndex is on top or bottom of grid
    squareRow = squareIndex > 10? 0: 10;
    squareColumn = squareIndex > 10? squareIndex - 20 : 11 - squareIndex;
  }else{ // squareIndex is in between top and bottom
    squareColumn = squareIndex >= 31 ? 10 : 0;// Check left or right side of board
    squareRow = squareIndex >= 31 ? squareIndex - 30: 20 - squareIndex;
  }

  // Now we know we want to edit indices squareColumn * 8 + 1 to squareColumn * 8 + 7 within a string in grid
  // We also know we want to edit strings squareRow * 5 + 1 to squareRow * 5 + 4
  // First we check if the square has bar for improvements, then set the tokens and improvements
  int x = squareRow*5 + 1;
  int y = squareColumn*8 + 1;
  if(grid[x][y+1] == '-'){ // Check if this square can have improvements
    // At row x of grid, replace 7 chars starting from col y with the improvements filled to a max of 7 
    grid[x].replace(y, 7, fillIn(formatImprovements(board.getSquare(squareIndex).getImprovementCount()), 7, ' '));
  }

  

}
// Return a string with the number of improvements, improvements max out at 5
string TextDisplay::formatImprovements(int count) const{
  if(count < 0 || count > 5) return "";
  string imp = "";
  for(int i = 0; i < count; i++){
    imp += 'I';
  }
  return imp;
}

// Return string of all player chars on current square
string TextDisplay::formatPlayersOnSquare(int squareIndex) const{
  if(squareIndex < 0 || squareIndex > 39) return;
  string tokens = "";
  // Check all players current index position, if matching, then add their token to tokens
  for(const auto& player : players){
    if(player){
      int pos = player->getPosition();
      if(pos == squareIndex){
        tokens += player->getToken();
      }
    }
  }
  return tokens;
}

// Initialize display data with board and player data
TextDisplay::TextDisplay(Board& board, vector<unique_ptr<Player>>& players): board{board}, players{players}{
  // 56 lines, 89 characters each
  // Each grid is 7x5
  // Board is 11 squares per side, since 4 corners are shared, totals 40 squares
  grid.clear();
  istringstream iss(EMPTY_BOARD);
  string line;

  // Skip leading newline after R"( if present
  if (getline(iss, line) && !line.empty()) {
    grid.push_back(line);
  }
  while (getline(iss, line)) {
    grid.push_back(line);
  }
}
// Update display when called by Subject
void TextDisplay::notify(const Subject& whoNotified);
// Output current board
void TextDisplay::printBoard() const{
  for(auto i : grid){
    cout << i;
  }
}
// Print status or game message to cout
void TextDisplay::printMessage(const string& msg) const{
  cout << msg << endl;
}


// Reference:
// _________________________________________________________________________________________
// |       |       |       |       |       |       |       |       |       |       |       |
// |       |       |       |       |       |       |       |       |       |       |       |
// |       |       |       |       |       |       |       |       |       |       |       |
// |       |       |       |       |       |       |       |       |       |       |       |
// |_______|_______|_______|_______|_______|_______|_______|_______|_______|_______|_______|
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |_______|                                                                       |_______|
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |_______|                                                                       |_______|
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |            ______________________________________________             |       |
// |_______|           |                                              |            |_______|
// |       |           |  ###  ###  ##  ###   ##  ###   ##  #    #  # |            |       |
// |       |           | #    #    #  # #  # #  # #  # #  # #    #  # |            |       |
// |       |           |  ##  #    #### ###  #  # ###  #  # #     ##  |            |       |
// |       |           |    # #    #  # #  # #  # #    #  # #     ##  |            |       |
// |_______|           | ###   ### #  # ###   ##  #     ##  ####  ##  |            |_______|
// |       |           |______________________________________________|            |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |_______|                                                                       |_______|
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |_______|                                                                       |_______|
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |_______|                                                                       |_______|
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |_______|                                                                       |_______|
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |       |                                                                       |       |
// |_______|_______________________________________________________________________|_______|
// |       |       |       |       |       |       |       |       |       |       |       |
// |       |       |       |       |       |       |       |       |       |       |       |
// |       |       |       |       |       |       |       |       |       |       |       |
// |       |       |       |       |       |       |       |       |       |       |       |
// |_______|_______|_______|_______|_______|_______|_______|_______|_______|_______|_______|