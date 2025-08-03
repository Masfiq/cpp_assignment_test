#include "game_of_life.h"
#include <iostream>
#include <fstream>


int main() {
    try {
        GameOfLife game("corners.txt");

        std::cout << "Initial State:\n" << game << std::endl;

        // game after 1 generation
        game.NextGen();
        std::cout << "After 1 Generation:\n" << game << std::endl;

        game.NextGen();
        std::cout << "After 2 Generation:\n" << game << std::endl;

        game.NextGen();
        std::cout << "After 3 Generation:\n" << game << std::endl;

        // generation 4
        // game.NextNGen(3);
        // std::cout << "After 3 more Generations:\n" << game << std::endl;

        // rollback
        game -= 2;
        std::cout << "After rollback of 2 Generations:\n" << game << std::endl;

        // Still life check
        std::cout << "Is Still Life: " << (game.IsStillLife() ? "Yes" : "No") << "\n";

        // it will check the sub game from the latest game
        // board as game object has the latest game board.
        GameOfLife sub = game.GenSubGame(2, 2, 3, 3);
        std::cout << "3x3 Subgame from (2,2):\n" << sub << std::endl;
    }
    catch (std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}
