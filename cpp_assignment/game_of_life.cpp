#include "game_of_life.h"
//header file , works like an interface like the interface in java 

#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <cmath>

using namespace std;
// Starter File
// NETID: 

// String Constructor
GameOfLife::GameOfLife(string filename) : GameOfLife(filename, 0) {}// 0 here is previous generations 
// String Int Constructor
GameOfLife::GameOfLife(std::string filename, int pregens)
    : GameOfLife(filename, '*', '-', pregens) {}
// String Char Char Constructor
GameOfLife::GameOfLife(std::string filename, char live_cell, char dead_cell)
    : GameOfLife(filename, live_cell, dead_cell, 0) {}
// Complete Constructor
GameOfLife::GameOfLife(std::string filename, char live_cell, char dead_cell,
                       int pregens) {
  if (live_cell == dead_cell) {
    throw(runtime_error("ERROR FINISH ERROR MESSAGE"));
  } else {
    this->SetLiveCell(live_cell);
    this->SetDeadCell(dead_cell);
  }
  fstream file_in(filename);
  //File Reading Init
  if (!file_in) {
    throw(runtime_error("ERROR FINISH ERROR MESSAGE"));
  }
  if (!(file_in >> this->width_ >> this->height_)) {
    throw(runtime_error("ERROR FINISH ERROR MESSAGE"));
  }
  //String PreInit
  this->current_ = string(this->width_ * this->height_, '-');
  string line;
  getline(file_in, line);
  //Filling String
  for (int row = 0; row < this->height_; ++row) {
    getline(file_in, line);
    for (int col = 0; col < this->width_; ++col) {
      if (line[col] == '*') {
        this->current_[col + (row * this->width_)] = '*';
      }
    }
  }
  //Execute Pregens
  if (pregens > 0) this->NextNGen(pregens);
}
void GameOfLife::SetLiveCell(char new_live_cell) {
  if (new_live_cell == this->dead_cell_) {
    throw(runtime_error("ERROR FINISH ERROR MESSAGE"));
  }
  this->live_cell_ = new_live_cell;
}
void GameOfLife::SetDeadCell(char new_dead_cell) {
  if (new_dead_cell == this->live_cell_) {
    throw(runtime_error("ERROR FINISH ERROR MESSAGE"));
  }
  this->dead_cell_ = new_dead_cell;
}
int GameOfLife::GetGenerations() { return this->generations_; }
void GameOfLife::NextGen() {
  ++this->generations_;

  ////////////////////////////////
  // Saving current state before updating
if (available_gens_ < 100) {
    prev_states_[available_gens_].game_board = current_;
    prev_states_[available_gens_].live = live_cell_;
    prev_states_[available_gens_].dead = dead_cell_;
    ++available_gens_;
} else {
    // shifting all states left discard oldest
    for (int i = 1; i < 100; ++i) {
        prev_states_[i - 1] = prev_states_[i];
    }
    prev_states_[99] = {current_, live_cell_, dead_cell_};
}

/////////////////////////////////////////
  string next = this->current_;
  //Copy Current String
  for (int row = 0; row < this->height_; ++row) {
    for (int col = 0; col < this->width_; ++col) {
	  //Compute Current Cell Status
      short neighbor_count = 0;
      int tr, br, lc, rc;
      tr = ((row - 1) + this->height_) % this->height_;
      br = ((row + 1) + this->height_) % this->height_;
      lc = ((col - 1) + this->width_) % this->width_;
      rc = ((col + 1) + this->width_) % this->width_;
      int neighbors[8] = {tr * this->width_ + lc,  tr * this->width_ + col,
                          tr * this->width_ + rc,  row * this->width_ + lc,
                          row * this->width_ + rc, br * this->width_ + lc,
                          br * this->width_ + col, br * this->width_ + rc};
      for (size_t j = 0; j < 8; j++) {
        if (this->current_[neighbors[j]] == '*') ++neighbor_count;
      }
//       for (int dr=-1;dr <=1;++dr) {
//     for (int dc=-1;dc<=1;++dc) {
//         if (dr==0&& dc==0) continue; // Skip the current cell itself

//         int nr=row+dr;  // Neighbor row
//         int nc=col+dc;  // Neighbor column

//         // checking if the neighbour is within the grid
//         if (nr>=0&& nr<this->height_ && nc >=0 && nc < this->width_) {
//             int idx = nr*this->width_+nc;  // this is converting 2d to 1d    
//             if (this->current_[idx]==this->live_cell_) {
//                 ++neighbor_count;
//             }
//         }
//     }
// }

	  //Apply Game Rules
      int curr = col + (row * this->width_);
      if (this->current_[curr] == '*') {
        if (neighbor_count == 2 || neighbor_count == 3)
          next[curr] = '*';
        else
          next[curr] = '-';
      } else {
        if (neighbor_count == 3)
          next[curr] = '*';
        else
          next[curr] = '-';
      }
    }
  }
  //Update game string
  this->current_ = next;
}
void GameOfLife::NextNGen(int n) {
  while (n-- > 0) {
    this->NextGen();
  }
}
GameOfLife& GameOfLife::operator++() {
  this->NextGen();
  return *this;
}
GameOfLife GameOfLife::operator++(int) {
  auto old = *this;
  ++*this;
  return old;
}
GameOfLife GameOfLife::operator+(int gens) const {
  auto cp(*this);
  if (gens > 0)
    return cp += gens;
  else
    return cp;
}
GameOfLife& GameOfLife::operator+=(int gens) {
  if (gens > 0) {
    this->NextNGen(gens);
    return *this;
  } else
    return *this;
}

///////////////////////////////////
GameOfLife& GameOfLife::operator-=(int gens) {
    if (available_gens_ == 0) {
        throw std::domain_error("No generations available to rollback.");
    }
    if (gens > available_gens_) {
        throw std::range_error("Rollback exceeds available generation history.");
    }

    // Roll back gens steps
    available_gens_ -= gens;
    game_save_state& restore = prev_states_[available_gens_];

    current_ = restore.game_board;
    live_cell_ = restore.live;
    dead_cell_ = restore.dead;
    generations_ -= gens;

    return *this;
}
/////////////////////////////////////

////////////////////////////////////////
// Pre-decrement (--g)
GameOfLife& GameOfLife::operator--() {
    return *this -= 1;
}

// Post-decrement (g--)
GameOfLife GameOfLife::operator--(int) {
    GameOfLife copy = *this;
    *this -= 1;
    return copy;
}
/////////////////////////////////
//Helper Method for comparisons
double GameOfLife::PercentLiving() const {
  double count = 0;
  for (size_t i = 0; i < current_.length(); ++i)
    if (current_[i] == '*') ++count;
  return (count / current_.length());
}
bool GameOfLife::operator<(const GameOfLife& rhs) const {
  return this->PercentLiving() < rhs.PercentLiving();
}
bool GameOfLife::operator<=(const GameOfLife& rhs) const {
  return (*this < rhs) || (*this == rhs);
}
bool GameOfLife::operator>(const GameOfLife& rhs) const {
  return (rhs < *this);
}
bool GameOfLife::operator>=(const GameOfLife& rhs) const {
  return (rhs < *this) || (rhs == *this);
}
bool GameOfLife::operator==(const GameOfLife& rhs) const {
  return std::fabs(PercentLiving() - rhs.PercentLiving()) <= 0.005;
}
ostream& operator<<(ostream& os, const GameOfLife& game) {
  string out = "Generation: ";
  out += to_string(game.generations_);
  out += '\n';
  for (int row = 0; row < game.height_; ++row) {
    for (int col = 0; col < game.width_; ++col) {
      out += (game.current_[col + (row * game.width_)] == '*' ? game.live_cell_ : game.dead_cell_);
    }
    out += '\n';
  }
  return os << out;
}

///////////////////////////////////////////


int GameOfLife::GetAvailableGens() const {
    return available_gens_;
}

bool GameOfLife::IsStillLife() const {
    if (available_gens_ == 0) return false;
    return current_ == prev_states_[available_gens_ - 1].game_board;
}


void GameOfLife::ToggleCell(int index) {
    if (index < 0 || index >= current_.size()) return;
    current_[index] = (current_[index] == live_cell_) ? dead_cell_ : live_cell_;
}


void GameOfLife::ToggleCell(int row, int col) {
    int index = row * width_ + col;
    ToggleCell(index);
}


std::string GameOfLife::GenWindow(int row, int col, int height, int width) {
    std::string result;
    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c) {
            int index = (row + r) * width_ + (col + c);
            if (index < current_.size())
                result += current_[index];
        }
        result += '\n';
    }
    return result;
}

GameOfLife GameOfLife::GenSubGame(int row, int col, int height, int width) {
    std::string sub;
    for (int r = 0; r < height; ++r) {
        for (int c = 0; c < width; ++c) {
            int index = (row + r) * width_ + (col + c);
            if (index < current_.size())
                sub += current_[index];
        }
    }
    return GameOfLife(sub, width, live_cell_, dead_cell_, 0); 
}


GameOfLife GameOfLife::operator-() const {
    GameOfLife copy = *this;
    for (char& ch : copy.current_) {
        if (ch == live_cell_) ch = dead_cell_;
        else if (ch == dead_cell_) ch = live_cell_;
    }
    return copy;
}


GameOfLife GameOfLife::operator-(int gens) const {
    if (gens > available_gens_) throw std::range_error("Rollback exceeds history.");
    GameOfLife copy = *this;
    copy -= gens; // reuse operator-=
    return copy;
}
/////////////////////////
// GameOfLife::GameOfLife() {
//     
//     width_ = height_ = generations_ = available_gens_ = 0;
//     live_cell_ = '*';
//     dead_cell_ = '-';
//     current_ = "";
// }
/////////////////////////////
GameOfLife::~GameOfLife() {
    // No dynamic memory to release, but it was giving error if I dont define it as this was mentioned in the header file
}

////////////////////
GameOfLife::GameOfLife(const GameOfLife& other) {
    current_ = other.current_;
    width_ = other.width_;
    height_ = other.height_;
    generations_ = other.generations_;
    live_cell_ = other.live_cell_;
    dead_cell_ = other.dead_cell_;
    available_gens_ = other.available_gens_;
    prev_states_ = other.prev_states_;
}
///////////////////////////
GameOfLife::GameOfLife(const std::string& board, int width, char live, char dead, int gens)
  : current_(board), width_(width), live_cell_(live), dead_cell_(dead), generations_(gens)
{
    height_ = board.size() / width;
    available_gens_ = 0;
}

