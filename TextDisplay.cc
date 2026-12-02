#include <memory>
#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include "Observer.h"
#include "CampusBuilding.h"
#include "Board.h"
#include "Player.h"
#include "Subject.h"
#include "TextDisplay.h"
#include "OwnableProperty.h"

using namespace std;

// As long as borders are only 1 characters thick and consistently drawn in EMPTY_BOARD
// And also as long as the widths and heights are consistent and reasonable (i.e. >2), this is flexible
// for any board dimension.

// Square internal content size
const int SQUARE_CELL_WIDTH = 8;
const int SQUARE_CELL_HEIGHT = 4;

// Squares along each side of the board
const int BOARD_WIDTH = 11;
const int BOARD_HEIGHT = 11;

const string EMPTY_BOARD = R"(
____________________________________________________________________________________________________
|Raccoon |        |ARTS &  |        |        |ASP     |        |        |TC      |        |GO TO   |
|Raid    |--------|ADMIN   |--------|--------|        |--------|--------|        |--------|TIMS    |
|        |IC      |        |HL      |IA      |        |EV      |SY      |        |ETP     |        |
|        |        |        |        |        |        |        |        |        |        |        |
|________|________|________|________|________|________|________|________|________|________|________|
|        |                                                                                |        |
|--------|                                                                                |--------|
|AC      |                                                                                |IH      |
|        |                                                                                |        |
|________|                                                                                |________|
|        |                                                                                |        |
|--------|                                                                                |--------|
|BV      |                                                                                |KW      |
|        |                                                                                |        |
|________|                                                                                |________|
|SL      |                                                                                |SL      |
|        |                                                                                |        |
|        |                                                                                |        |
|        |              ___________________________________________________               |        |
|________|             |                                                   |              |________|
|        |             |  ###  ###  ##  ###  ###   ##  ###   ##  #    #  # |              |        |
|--------|             | #    #    #  # #  # #  # #  # #  # #  # #    #  # |              |--------|
|HW      |             |  ##  #    #### ###  ###  #  # ###  #  # #     ##  |              |AM      |
|        |             |    # #    #  # # #  #  # #  # #    #  # #     ##  |              |        |
|________|             | ###   ### #  # #  # ###   ##  #     ##  ####  ##  |              |________|
|HC      |             |___________________________________________________|              |KOA     |
|        |                                                                                |        |
|        |                                                                                |        |
|        |                                                                                |        |
|________|                                                                                |________|
|        |                                                                                |ARTS &  |
|--------|                                                                                |ADMIN   |
|BD      |                                                                                |        |
|        |                                                                                |        |
|________|                                                                                |________|
|        |                                                                                |        |
|--------|                                                                                |--------|
|UMG     |                                                                                |SW      |
|        |                                                                                |        |
|________|                                                                                |________|
|AQ      |                                                                                |CO-OP   |
|        |                                                                                |FEE     |
|        |                                                                                |        |
|        |                                                                                |        |
|________|                                                                                |________|
|        |                                                                                |        |
|--------|                                                                                |--------|
|CF      |                                                                                |MP      |
|        |                                                                                |        |
|________|________________________________________________________________________________|________|
|Tims    |        |        |ARTS &  |        |JF      |TUITION |        |SL      |        |COLLECT |
|Line    |--------|--------|ADMIN   |--------|        |        |--------|        |--------|OSAP    |
|        |ML      |DMG     |        |LLB     |        |        |HH      |        |CH      |        |
|        |        |        |        |        |        |        |        |        |        |        |
|________|________|________|________|________|________|________|________|________|________|________|)";

//Helper
//Return the owner name for an ownable property, or an empty string if unowned
string TextDisplay::formatOwner(int squareIndex) const {
    if (squareIndex < 0 || squareIndex > 39) {
        return "";
    }

    const auto* property =
        dynamic_cast<const OwnableProperty*>(&board.getSquare(squareIndex));

    if (!property || property->getOwner() == nullptr) {
        return "";
    }

    return property->getOwner()->getName();
}

// Helper function to quickly fill up remaining slots of some set string size with filler
// Similar to iomanip's setfill() but for strings
string fillIn(string curr, int max, char filler){
  string s = curr;
  for(int i = 0; i < max-static_cast<int>(curr.length()); i++){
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
  if(squareIndex <= (BOARD_WIDTH - 1) || (squareIndex >= (BOARD_WIDTH + BOARD_HEIGHT - 2) && squareIndex <= (BOARD_WIDTH*2+BOARD_HEIGHT-3))){ // Check if squareIndex is on top or bottom of grid
    squareRow = squareIndex > BOARD_WIDTH - 1 ? 0: BOARD_WIDTH - 1;
    squareColumn = squareIndex > BOARD_WIDTH - 1 ? squareIndex - (BOARD_WIDTH + BOARD_HEIGHT - 2) : BOARD_WIDTH - 1 - squareIndex;
  }else{ // squareIndex is in between top and bottom
    squareColumn = squareIndex >= BOARD_HEIGHT + BOARD_WIDTH*2 - 2 ? BOARD_WIDTH - 1 : 0;// Check left or right side of board
    squareRow = squareIndex >= BOARD_HEIGHT + BOARD_WIDTH*2 - 2  ? squareIndex - (BOARD_WIDTH*2 + BOARD_HEIGHT - 3): BOARD_WIDTH + BOARD_HEIGHT - 2 - squareIndex;
  }

  // Now we know we want to edit indices squareColumn * 8 + 1 to squareColumn * 8 + 7 within a string in grid
  // We also know we want to edit strings squareRow * 5 + 1 to squareRow * 5 + 4
  // First we check if the square has bar for improvements, then set the tokens and improvements
  int x = squareRow*(SQUARE_CELL_HEIGHT+1) + 1;
  int y = squareColumn*(SQUARE_CELL_WIDTH+1) + 1;
  if(const auto* campusBuild = dynamic_cast<const CampusBuilding*>(&board.getSquare(squareIndex))){ // Check if this square can have improvements (is of CampusBuilding type)
    // At row x of grid, replace 7 chars starting from col y with the improvements filled to a max of SQUARE_CELL_WIDTH
    grid[x].replace(y, SQUARE_CELL_WIDTH, fillIn(formatImprovements(campusBuild->getImprovementCount()), SQUARE_CELL_WIDTH, ' '));
  }

  // Put tokens in
  // Display the property owner's name and player tokens
  string ownerAndTokens = formatOwner(squareIndex);
  string tokens = formatPlayersOnSquare(squareIndex);

  if (!ownerAndTokens.empty()) {
      //square is 8 chars wide
      if (ownerAndTokens.length() > 6) {
          ownerAndTokens = ownerAndTokens.substr(0, 6);
      }

      ownerAndTokens += tokens;
  } else {
      ownerAndTokens = tokens;
  }

  grid[x+SQUARE_CELL_HEIGHT-1].replace(y, SQUARE_CELL_WIDTH, fillIn(ownerAndTokens, SQUARE_CELL_WIDTH, ' '));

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
  if(squareIndex < 0 || squareIndex > 39) return "";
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
  for (int i = 0; i < 40; ++i) {
    updateSquareCell(i);
  }

}

// Update display when called by Subject
void TextDisplay::notify(const Subject& whoNotified){
  // For now, update all 40 cells every time.
  for (int i = 0; i < 40; ++i) {
    updateSquareCell(i);
  }
}

// Output current board
void TextDisplay::printBoard(ostream& out) const {
    // Refresh all squares using the current ownership and player positions
    auto* self = const_cast<TextDisplay*>(this);

    for (int i = 0; i < 40; ++i) {
        self->updateSquareCell(i);
    }

    for (auto i : grid) {
        out << i << '\n';
    }

    out.flush();
}
// Print status or game message to out
void TextDisplay::printMessage(ostream& out, const string& msg) const{
  out << msg << endl;
}