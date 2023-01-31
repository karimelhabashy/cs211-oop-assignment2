#include "X_O.h"
#include <bits/stdc++.h>


using namespace std;

// Return true  if move is valid and put it on board
// within board boundaries in empty cell
// Return false otherwise
bool Board::update_board (int x, int y, char symbol){
    // Only update if move is valid
    if (!(x < 0 || x > 2 || y < 0 || y > 2) && (board[x][y] == 0)) {
        board[x][y] = toupper(symbol);
        n_moves++;
        return true;
    }
    else
        return false;
}

// Display the board and the pieces on it
void Board::display_board()
{

    cout << "Player 1 (X)  -  Player 2 (O)" << endl << endl;
    cout << endl;

    cout << "     |     |     " << endl;
    cout << "  " << board[0][0] << "  |   " << board[0][1] << "  |  " << board[0][2] << endl;

    cout << "_____|_____|_____" << endl;
    cout << "     |     |     " << endl;

    cout << "  " << board[1][0] << "  |   " << board[1][1] << "  |  " << board[1][2] << endl;

    cout << "_____|_____|_____" << endl;
    cout << "     |     |     " << endl;

    cout << "  " << board[2][0] << "  |   " << board[2][1] << "  |  " << board[2][2] << endl;

    cout << "     |     |     " << endl << endl;
}

// Returns true if there is any winner
// either X or O
// Written in a complex way. DO NOT DO LIKE THIS.
bool Board::is_winner() {
    char row_win[3], col_win[3], diag_win[2];
    for (int i:{0,1,2}) {
        row_win[i] = board[i][0] & board[i][1] & board[i][2];
        col_win[i] = board[0][i] & board[1][i] & board[2][i];
    }
    diag_win[0] = board[0][0] & board[1][1] & board[2][2];
    diag_win[1] = board[2][0] & board[1][1] & board[0][2];

    for (int i:{0,1,2}) {
        if ( (row_win[i] && (row_win[i] == board[i][0])) ||
             (col_win[i] && (col_win[i] == board[0][i])) )
        {return true;}
    }
    if ((diag_win[0] && diag_win[0] == board[1][1]) ||
        (diag_win[1] && diag_win[1] == board[1][1]))
    {return true;}
    return false;
}

// Return true if 9 moves are done and no winner
bool Board::is_draw() {
    return (n_moves == 9 && !is_winner());
}

bool Board::is_winner(char symbol) {

    for (int i = 0; i < 3; i++){

        //checks horizontal
        if (board[i][0] == symbol  && symbol == board[i][2] && board[i][1] == symbol){
            return true;
        }
        //checks vertical
        if (board[0][i] == symbol  && symbol == board[2][i] &&  symbol == board[1][i]) {
            return true;
        }
    }

    //checks diagonal
    if (board[0][0] == symbol && symbol == board[2][2] &&  board[1][1] == symbol) {
        return true;
    }

    //checks anti-diagonal
    if (board[2][0] == symbol && board[1][1] ==symbol && symbol == board[0][2]){
        return true;
    }

    //if none of the above then there is no winner
    return false;
}

vector<pair<int, int>> Board::emptyIndexies() {

    vector<pair<int, int>> availSpots;

    for (int i = 0; i < 3; i++){

        for (int j = 0; j < 3; j++){

            if (board[i][j] != 'X' && board[i][j] != 'O'){

                availSpots.push_back(make_pair(i, j));
            }
        }
    }

    return availSpots;

}


// Give player a symbol to use in playing
// It can be X or O or others
// This is needed for computer players
// as it does not ask for a name
Player::Player(char symbol) {
    this->symbol = symbol;
}

// Optionally, you can give him ID or order
// Like Player 1 and Player 2
Player::Player (int order, char symbol) {
    cout << "Welcome player " << order << endl;
    cout << "Please enter your name: ";
    cin >> name;
    this->symbol = symbol;
}

// Get desired move: x y (each between 0 and 2)
// Virtual (can change for other player types)
void Player::get_move (int& x, int& y) {
    cout << "\nPlease enter your move x and y (0 to 2) separated by spaces: ";
    cin >> x >> y;
}

// Give player info as a string
string Player::to_string(){
    return "Player: " + name ;
}

// Get symbol used by player
char Player::get_symbol() {
    return symbol;
}


ComputerPlayer::ComputerPlayer(char symbol) : Player(symbol) {
    this->symbol = symbol;
}


int ComputerPlayer::minimax(Board brd,char player, vector<pair<int, int>> availSpots) {

    vector<int> movesScores;
    for (int i = 0; i < availSpots.size(); i++){
        cout << "\n" << availSpots[i].first << '\n' << availSpots[i].second << '\n';
    }

    char AI_Player = 'X', Player = 'O';


    if (brd.is_winner(Player)){
        return -10;
    }
    if (brd.is_winner(AI_Player)){
        return 10;
    }
    if (availSpots.size() == 0){
        return 0;
    }



    for (int i = 0; i < availSpots.size(); i++){

        int x = availSpots[i].first;
        int y = availSpots[i].second;
        brd.update_board(x, y, player);
        int result;

        availSpots = brd.emptyIndexies();

        if (player == 'X'){
            result += minimax(brd, 'O', availSpots);;
            movesScores.push_back(result);
        }
        else{

            result += minimax(brd, 'X', availSpots);;
            movesScores.push_back(result);
        }

        brd.update_board(x, y, 0);
    }




    int bestMove;
    if (player == 'X'){
        int bestScore = -100000000;
        for (int i = 0; i < movesScores.size(); i++){
            if (movesScores[i] > bestScore){
                bestScore = movesScores[i];
                bestMove = i;
            }
        }
    }
    if (player == 'O'){
        int bestScore = 100000000;
        for (int i = 0; i < movesScores.size(); i++){
            if (movesScores[i] < bestScore){
                bestScore = movesScores[i];
                bestMove = i;
            }
        }
    }


    return bestMove;
}

void GameManager::PVP_run() {
    Board x_o;
    int x, y;
    Player players[2] = {Player (1, 'x'), Player (2, 'o')};
    x_o.display_board();
    while (true) {
        for (int i:{0,1}) {
            players[i].get_move(x, y);
            while (!x_o.update_board (x, y, players[i].get_symbol())){
                players[i].get_move(x, y);
            }
            x_o.display_board();
            if (x_o.is_winner()){
                cout  << players[i].to_string() << " wins\n";
                return;
            }
            if (x_o.is_draw()){
                cout << "Draw!\n";
                return;
            }
        }
    }
}

void GameManager::PVC_run() {

    Board AI_x_o;
    string name;
    int x, y;


    cout << "Please enter your name:" << endl << ">>";
    getline(cin, name);


    Player humanPlayer('O');
    ComputerPlayer CPU('X');


    cout << "Game Started\n" << endl;

    for (int i = 0; i < 9; i++) {

        if (i % 2 == 0) {

            vector<pair<int, int>> availSpots = AI_x_o.emptyIndexies();

            cout << "Its the Computer turn" << endl;
            int bestMove = CPU.minimax(AI_x_o, CPU.get_symbol(), availSpots);
            x = availSpots[bestMove].first;
            y = availSpots[bestMove].second;
            AI_x_o.update_board(x, y, 'X');
            AI_x_o.display_board();
            if (AI_x_o.is_winner()) {
                cout << "YOU LOST :(, Hard luck" << endl;
                break;
            }
        } else {

            while (true) {

                cout << "Its your turn" << endl;

                humanPlayer.get_move(x, y);

                if ((0 > x or x > 2) or (0 > y or y > 2)) {
                    cout << "The entered value of the row or the column is invalid." << endl <<
                         "Please make sure the values entered is between 1 and 3";
                } else if (!AI_x_o.update_board(x, y, 'O')) {
                    cout << "The chosen space is already occupied" << endl <<
                         "Please enter a the location of a free space" << endl;
                } else {
                    break;
                }


            }
            if (AI_x_o.is_winner(humanPlayer.get_symbol())) {
                AI_x_o.display_board();
                cout << "CONGRATULATIONS!!!! YOU WON THE GAME. HURRAYY!!" << endl;
                break;

            }
        }


    }

    if (AI_x_o.is_draw()){
        cout << "Its a tie! Good luck next time <3\n\n\n";
    }



}