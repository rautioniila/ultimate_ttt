#include "ttt_logic.hh"
#include <iostream>

using namespace std;

TttLogic::TttLogic()
{
    reset();
}

bool TttLogic::is_valid_move(int row, int col) const
{
    return game_board_[row][col] == ' ';
}

bool TttLogic::is_board_full() const
{
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (game_board_[row][col] == ' ') {
                return false;
            }
        }
    }
    return true;
}

void TttLogic::make_move(int row, int col, char player)
{
    if (is_valid_move(row, col) && !is_board_full()) {
        game_board_[row][col] = player;
    }
}

void TttLogic::reset()
{
    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            game_board_[row][col] = ' ';
        }
    }
}

char TttLogic::get_cell(int row, int col) const
{
    return game_board_[row][col];
}

char TttLogic::check_winner() const
{
    // rows and columns
    for (int i = 0; i < 3; i++) {
        if (game_board_[i][0] != ' ' &&
            game_board_[i][0] == game_board_[i][1] &&
            game_board_[i][1] == game_board_[i][2]) {
            return game_board_[i][0];
        }
        if (game_board_[0][i] != ' ' &&
            game_board_[0][i] == game_board_[1][i] &&
            game_board_[1][i] == game_board_[2][i]) {
            return game_board_[0][i];
        }
    }

    // diagonals
    if (game_board_[0][0] != ' ' &&
        game_board_[0][0] == game_board_[1][1] &&
        game_board_[1][1] == game_board_[2][2]) {
        return game_board_[0][0];
    }
    if (game_board_[0][2] != ' ' &&
        game_board_[0][2] == game_board_[1][1] &&
        game_board_[1][1] == game_board_[2][0]) {
        return game_board_[0][2];
    }
    return ' ';
}

vector<string> TttLogic::get_display_lines() const
{
    vector<string> lines;
    for (int row = 0; row < 3; row++) {

        string line = " ";
        line += game_board_[row][0];
        line += " | ";
        line += game_board_[row][1];
        line += " | ";
        line += game_board_[row][2];
        line += " ";
        lines.push_back(line);

        if (row < 2) {
            lines.push_back("---+---+---");
        }
    }
    return lines;
}

void TttLogic::print_board() const
{
    for (const string& line : get_display_lines()) {
        cout << line << "\n";
    }
}

void TttLogic::print_status() const
{
    print_board();

    char winner = check_winner();
    if (winner != ' ') {
        cout << "Player " << winner << " wins!\n";
    } else if (is_board_full()) {
        cout << "It's a draw!\n";
    } else {
        cout << "Game in progress.\n";
    }
}
