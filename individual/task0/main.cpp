#include <bits/stdc++.h>
#include "X_O.h"

using namespace std;
int main() {
    system("CLS");
    GameManager x_o_game;
    cout << "Welcome to our AI Tic Tac Toe Game\n\n";

    while (true) {

        string ans;
        while (true) {
            cout << "What game would you like to play?\n1- PVP\n2- Player vs. CPU\n" << ">>";
            getline(cin, ans);
            if (ans == "1" or ans == "2") {
                break;
            }
        }

        if (ans == "1") {
            x_o_game.PVP_run();
        } else {
            x_o_game.PVC_run();
        }

        while (true) {
            cout << "Do you like to play another round?\n1- Yes\n2- No\n" << ">>";
            getline(cin, ans);
            if (ans == "1" or ans == "2") {
                break;
            }
        }
        if (ans == "2"){
            break;
        }

    }
    cout << "We will be happy to see you again <3\nHave a nice day";
    system ("pause");
}