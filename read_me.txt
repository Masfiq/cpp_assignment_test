"game_of_life.h" this is a header file , works like an interface like the interface in java. If I look at the file whatever constructor/ method I need to implement can be seen



///////////////////////////////////////////
code - 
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




Here we are passing value from one constructor to another constructor. At final all the value is being passed to the main constructor. The main constructor is reading the row and column and the string lines from the file. 


////////////////////////////////////
code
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



this code is getting the board from the file and insert it in a string array which looks like its an 1D array and works as one 

///////////////////////////////////////
code 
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


These are just functions/methods for the game. :: means this functions belongs to GameOfLife class. 


/////////////////////////////////////
code 
 for (int row = 0; row < this->height_; ++row) {
    for (int col = 0; col < this->width_; ++col) {
	  //Compute Current Cell Status
      short neighbor_count = 0;
      int tr, br, lc, rc;
      // tr = ((row - 1) + this->height_) % this->height_;
      // br = ((row + 1) + this->height_) % this->height_;
      // lc = ((col - 1) + this->width_) % this->width_;
      // rc = ((col + 1) + this->width_) % this->width_;
      // int neighbors[8] = {tr * this->width_ + lc,  tr * this->width_ + col,
      //                     tr * this->width_ + rc,  row * this->width_ + lc,
      //                     row * this->width_ + rc, br * this->width_ + lc,
      //                     br * this->width_ + col, br * this->width_ + rc};
      // for (size_t j = 0; j < 8; j++) {
      //   if (this->current_[neighbors[j]] == '*') ++neighbor_count;
      // }
      for (int dr = -1; dr <= 1; ++dr) {
    for (int dc = -1; dc <= 1; ++dc) {
        if (dr == 0 && dc == 0) continue; // Skip the current cell itself

        int nr = row + dr;  // Neighbor row
        int nc = col + dc;  // Neighbor column

        // checking if the neighbour is within the grid
        if (nr >= 0 && nr < this->height_ && nc >= 0 && nc < this->width_) {
            int idx = nr * this->width_ + nc;  // this converting 2d to 1d    
            if (this->current_[idx] == this->live_cell_) {
                ++neighbor_count;
            }
        }
    }
}




here the commented out code was considering the edges of the board , consideration of the edges code is in the "cpp_assignment" folder. in the "cpp_asisgnment_version_1" folder,  I replaced it using the for loop which do not consider the edges. It consider the board as normal board. 