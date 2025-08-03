//this is to ensure that the header file can be defined once only. So if teh other file define it again it wonr cause problem. It means if the header file is not defined then define it once 

#ifndef GAME_OF_LIFE_H_DEFINED
#define GAME_OF_LIFE_H_DEFINED
#include <iostream>
#include <string>
#include <array> 


/////////////////
struct game_save_state {
    std::string game_board;
    char live;
    char dead;
};
///////////////////////

class GameOfLife {
  // Necessary Data Member Variables
  int height_, width_;
  int generations_ = 0;
  char live_cell_ = '*', dead_cell_ = '-';
  std::string current_;
  // Private Helper Method for Comparison Operators
  double PercentLiving() const;



////////////////////////////
private:
  int available_gens_ = 0;  // Tracks how many rollbacks are available
  std::array<game_save_state, 100> prev_states_;  // Stores past generations

/////////////////////////////

// the code was not working had to delete teh "default" from a few
 public:
  // No Default Contructor
  GameOfLife() = delete;
  // Defaulting Big 5
  GameOfLife(const GameOfLife &);
  GameOfLife &operator=(const GameOfLife &);
  GameOfLife(GameOfLife &&) = default;
  GameOfLife &operator=(GameOfLife &&) = default;
  ~GameOfLife();
  // Constructor Declarations
  GameOfLife(std::string);
  GameOfLife(std::string, int);
  GameOfLife(std::string, char, char);
  GameOfLife(std::string, char, char, int);
  // GameOfLife(std::string, int, char, char, int);
  //i ADDED this
  GameOfLife(const std::string& board, int width, char live, char dead, int gens);

  // Basic Getter
  int GetGenerations();
  // Integral Next Gen
  void NextGen();
  void NextNGen(int);
  // Setters for Live and Dead Cells.
  void SetLiveCell(char);
  void SetDeadCell(char);
  GameOfLife operator+(int) const;    // Simple addition
  GameOfLife &operator+=(int);  // Add and Assign Operator
  GameOfLife &operator++();     // Pre-increment
  GameOfLife operator++(int);   // Post-increment



  //My adding ///////////////////////////////
  // Rollback Support
GameOfLife &operator-=(int);
GameOfLife operator-(int) const;
GameOfLife &operator--();         // Pre-decrement
GameOfLife operator--(int);       // Post-decrement
GameOfLife operator-() const;     // Unary minus (negate)

// New Features
std::string GenWindow(int row, int col, int height, int width);
GameOfLife GenSubGame(int row, int col, int height, int width);
void ToggleCell(int index);
void ToggleCell(int row, int col);
bool IsStillLife() const;
int GetAvailableGens() const;

/////////////////////////////////////////////


bool operator<(const GameOfLife &) const; // Less Than Operator
bool operator<=(const GameOfLife &) const; // Less Than EQ Operator
  bool operator>(const GameOfLife &) const; // Greater Than Operator
  bool operator>=(const GameOfLife &) const; // Greater Than EQ Operator
  bool operator==(const GameOfLife &) const; // Equality Operator
  // Friend command for Ostream operator
  friend std::ostream &operator<<(std::ostream &, const GameOfLife &);
};
// Output Stream operator
std::ostream &operator<<(std::ostream &, const GameOfLife &);
#endif