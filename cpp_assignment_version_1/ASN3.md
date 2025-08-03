# ASN3 - Game of Life ++ but *Classy* now with comparisons and more operators!
For this assignment you will be expanding on the code of ASN2. In order to start this assignment you have the choice of either working from your ASN2 Code or Requesting a starter file for a completed version of ASN2 from the instructor.


### Assignment Basics

For this assignment you will be expanding the code stored in game\_of\_life.cc & game\_of\_life.h

There are 2 full replacement changes from HW3, operator+ and operator<<. These will be explained in the section on operators

Your goal for this assignment is to add functionality for working with and playing with the game of life.

The first key mechanic is keeping track of previous generation. You will be saving the states of games BEFORE incrementing them. You will storing up to the last 100 generations. You may want to look into using the std::array or a C style array. You may also want to use a Struct to store the data relating to a previous generation.

An example might be this:

    struct game_save_state {
        std::string game_board;
        char live;
        char dead;
    };

#### Hint
You can add private helper methods and helper constructors as you need, just be sure not to add any new public methods or constructors that are not listed here.

You will need to implement the big 3 if you have not already. Remember the big 3 are, Copy Constructor, Copy Assignment Operator, and the Destructor. Now that you are storing complex data structure you may need to more thoroughly define your copy and assignment operators to ensure you are ***NOT*** making shallow copies of the data.

#### Data Members

You will need 2 new data members. One to keep track of the safe number of generations you can rollback to using the '-' operators and a data structure to hold the previous generations. It should be limited to no more than 100 previous generations and it should not cause a stack overflow from storing unecessary generations.

### Operators

There are many new operators to implement for HW5.

**GameOfLife& operator+=(int gens);**
Acts the same as ASN2 but, if the gens is negative then this acts equivalent to calling the "-=" operator instead. Returns a reference to the object after incrementing

**GameOfLife& operator-=(int gens);**
Decrement Equals. Decrements the game by that many generations. This method throws a domain error if there are no generations available to roll back to (Aka a freshly generated game or a game that has been rolled back to its limits). This method will instead throw a range error if the number of generations passed is greater than the number of available generations to rollback to, assuming there is a number of generations to rollback to that is greater than 0. Otherwise, roll back the current game to the game state "gens" generations back. After rolling back return a reference to the current game.

**GameOfLife operator+(int gens);**
Functions the same as ASN2 but, If passed a negative number then it acts like the '-' operator.

**GameOfLife operator-(int gens);**
Simple Decrement operator. Decrements the game by that many generations. This method throws errors identically to the "-=" method. Otherwise, return a new game that is the equivalent of rolling back the current game "gens" generations.

**GameOfLife& operator--();** 
Simple Pre-decrement. Acts like decrementing the current game by 1 and returns the current game state AFTER the decrement. This method throws a domain error if there are no generations available to roll back to (Aka a freshly generated game or a game that has been rolled back to its limits).

**GameOfLife operator--(int)**
Simple Post-decrement. Like operator-- but instead returns the a copy of the game state PRIOR to the decrementation. This method throws a domain error if there are no generations available to roll back to (Aka a freshly generated game or a game that has been rolled back to its limits).

**GameOfLife operator-()**
This is the Unary minus operator or the "negative" operator. For this operator you will be "negating" your game. You will return a ***COPY*** of the game where all cells have swapped live/dead states. So a live cell in the original is now a dead cell in the negated game. It is called like so "GameOfLife game_neg = -game;" It throws no errors and takes no input.

### Basic Methods

**std::string GenWindow(int row,int col,int height,int width);**
This method returns a 1d string array representing a window of the game of life. This method throws 2 errors. It throws a domain error if Height or Width is greater than the height or width of the game table respectively. It throws a range error if row or col are out of bounds for the table. Otherwise create a string that represents a window into the game. The Windows start at the index of row and col as the upper left corner of the window. Then you create a string as a 1d array representing the game from that perspective. Width goes to the right and height goes down. For example if you have a 10 by 10 game, and pass the values (8,9,3,4) then your upper left corner will be at index row 8 col 9 and include the 4 columns to the right and the 3 rows below. So you would include (in order) columns 9,0,1,2 and rows 8,9,0.

See the below images for another explanation
# Table with Wrap Around
![<img src="https://www.cs.colostate.edu/~ct301/CurrentSemester/assignments/ASN3/GenWindowWrap.png" width="100"/>](https://www.cs.colostate.edu/~ct301/CurrentSemester/assignments/ASN3/GenWindowWrap.png)
# Table Without Wrap Around
![<img src="https://www.cs.colostate.edu/~ct301/CurrentSemester/assignments/ASN3/GenWindowNoWrap.png" width="100"/>](https://www.cs.colostate.edu/~ct301/CurrentSemester/assignments/ASN3/GenWindowNoWrap.png)

# Remaining Methods

**GameOfLife GenSubGame(int row,int col,int height,int width);** 
Create a new game from a GameOfLife window. This method will return a new game of life with the same rules and logic as the GenWindow method. HINT: you may want to make a ***PRIVATE*** constructor for creating your subgames. They should be a **BRAND NEW** game and have no floating data from the original game it is a window of. This method throws the same errors as GenWindow.

**void ToggleCell(int index);**
Throws a range error if index is out of bounds. This method sets a live_cell at the index to a dead_cell and vice versa.

**void ToggleCell(int row, int col);**
Same as ToggleCell(index). It throws a range error if either row or column are out of bounds.

**bool IsStillLife();**
This method checks to see if the current generation of the game is a Still Life. Meaning that no cells change between the current generation and the next generation. Note that this should ***NOT*** advanced the current generations of the game, only check to see if the next step of the game is the same, note that this is a CELL wise comparison not a comparison of live or dead.

**int GetAvailableGens();**
A rudimentary getter that returns the count of the available gens for rollback for the '-' operators. You can change the return type to match the datatype used for your variable.


### Comments
Comments follow the same rules as ASN2.

Comments on I/O go in the game of life header file

Comments on implementation go in the game_of_life.cpp file.

Note that the Starter code DOES NOT CONTAIN THESE FORMATTED COMMENTS. You will need to add your own comments for the methods. This is to get you to understand the given implementation.

#### Extra Credit Option : 5 Points
Convert your comments to Doxygen Comments. Doxygen is a tool that reads your code and comments and converts it into a markdown file that can be read online

Doxygen comments are formatted similarly to the comments as you have already done. Here are some of the key changes. First the format of the comment block

    /** Function/Class/Method Name
     * @Param
     * @Return
     */
    Function/Class/Method in the .h file

This is How the Doxygen program looks for your comments 

Next for input and output

    @Param var_name Descirption of Variable
    @Return description of what gets returned or None if nothing gets returned.

In your .cpp file You do not need to include the @params and @returns. Instead just the name of the method and the description of how you implemented it

    /** Function/Class/Method Name
     *
     * Explanation of the function
     *
     */


## Starting Code
For this assignment in order to get a starter file you must email the professor and he will send you a starting file. Note if you are caught sharing this starter file with anyone you and the person it was shared with will automatically recieve negative points totally the entire worth of the assignment. This will fail the class automatically.

If you do not request a starter file then your code will recieve an additional 25 points of extra credit applied to the Style grade.

## How to run the program.
You will need to compile your code with a test.cpp file. The minimum set up is

    g++ -Wall -O3 -Werror -Wfatal-errors -o ASN3 test_file.cc ASN3.a

This will generate an executable file called "ASN3" it will run the code contained in the main of "test_file.cc"

Additionally, Do not add your testing cc files to the tar file. The only files that should be included in your tar file are:

1. Your game of life implementation file that needs to be named "game_of_life.cc" or you will lose style points
2. Your game of life header file that needs to be called "game_of_life.h" if it is not called this the grader will not be able to compile your assignment and you will be marked as 0 on the assignment
3. Makefile, containing the code needed to generate a compiled "game_of_life.o" and "ASN3.a" files

Anything beyond these 3 files are unecessary and should not be included. If you have additional files in your tar file and they cause a conflict with the autograder files then the score earned will reflect the conflict in files.

### File formatting
Files contain an int for the width and an int for the height. The rest of the file will be correctly formatted. We will ***NOT*** be testing your code's ability to function on an incorrectly formatted file. Live cells will always be marked as '*' and dead cells will be marked as '-'

    10 5
    *--------*
    --**--**--
    --**--**--
    ----------
    *--------*


## Submission
You will be submitting a tar file for this assignment containing your .cpp, .h, and cmake file that when compiled using the command "make" generates a .a file called "ASN3.a"

We will be grading your code by compiling your archive file with our test code.

Please be sure to submit an "ASN3.tar" file

### Preliminary Grading
Preliminary grader is online as of 3:20pm 4/9.

It has a standard 20 minute delay period between submission grades. Note that it does not queue your submissions, it will grade your most recent submission after a ~20 minute delay after your last submission completed. Note that during times where many students are submitting to the grader the delay between grading submissions can be longer than 20 minutes.