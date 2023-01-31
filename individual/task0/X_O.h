#ifndef INDIVIDUAL_TASK_1_X_O_H
#define INDIVIDUAL_TASK_1_X_O_H
#include <bits/stdc++.h>

using namespace std;

// This class represents a 3 x 3 board
// used in X_O game

class Board {
protected:
    char board[3][3] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    int  n_moves = 0;

public:
    // Return true  if move is valid and put it on board
    // within board boundaries in empty cell
    // Return false otherwise
    bool update_board (int x, int y, char symbol);
    // Returns true if there is any winner
    // either X or O
    // Written in a complex way. DO NOT DO LIKE THIS.
    bool is_winner();
    // Return true if 9 moves are done and no winner
    bool is_draw();
    // Display the board and the pieces on it
    void display_board();

    bool is_winner(char symbol);

    //get empty indexies
    vector<pair<int, int>> emptyIndexies();

};

///////////////////////////////////////////
// This class represents a player who has
// a name and a symbol to put on board
class Player {
protected:
    string name;
    char symbol;
public:
    // Two constructors to initiate player
    // Give player a symbol to use in playing
    // It can be X or O or others
    // Optionally, you can give him ID or order
    // Like Player 1 and Player 2
    Player (char symbol); // Needed for computer players
    Player (int order, char symbol);
    // Get desired move: x y (each between 0 and 2)
    // Virtual (can change for other player types)
    virtual void get_move(int& x, int& y);
    // Give player info as a string
    string to_string();
    // Get symbol used by player
    char get_symbol();
};

///////////////////////////////////////////
// This class represents a random computer player
// that generates random positions x y (0 to 2)
// If invalid, game manager asks to regenerate
class ComputerPlayer: public Player{
public:
    ComputerPlayer(char symbol);
    int minimax(Board brd, char player, vector<pair<int, int>> availSpots);
};



///////////////////////////////////////////
class GameManager {
public:
    void PVP_run();
    // This method creates board and players
    // It displays board
    // While True
    //   For each player
    //      It takes a valid move as x, y pair (between 0 - 2)
    //      It updates board and displays it
    //      If winner, declare so and end
    //      If draw, declare so and end

    void PVC_run();
};

#endif //INDIVIDUAL_TASK_1_X_O_H
