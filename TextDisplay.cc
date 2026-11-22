#include <memory>
#include <vector>
#include <string>
#include <iostream>
#include <stdexcept>
#include <fstream>
#include "Observer.h"
#include "Board.h"
#include "Player.h"
#include "Subject.h"
#include "TextDisplay.h"

using namespace std;

// Helper function to get all the chars belonging to a square in grid
char*** getCharsInSquare(int row, int col, vector<string>& grid){
  // We know the dimensions of grid and each box, we only need to alter content within each box.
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

  // Generally, we only want to edit the lines so we convert the row and column into sections of each grid string to edit
  
}
// Return a string with the number of improvements, improvements max out at 5
string TextDisplay::formatImprovements(int count) const{
  if(count < 0 || count >= 5) return "";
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
  for(int i = 0; i < 56; i++){
    grid.push_back("");
  }

  for(int i = 0; i < 89; i++){
    grid[0] += '-';
  }


  for(int i = 0; i < 89; i++){ // Generate top horizontal of board

  }

  // Generate sides of board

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