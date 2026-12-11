#include "ult_ttt.hh"
#include <iostream>

using namespace std;

UltTtt::UltTtt() : TttLogic(), forced_row_(-1), forced_col_(-1) {}

void UltTtt::reset_game()
{
    TttLogic::reset();

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            small_boards_[row][col].reset();
        }
    }

    forced_row_ = -1;
    forced_col_ = -1;
}

bool UltTtt::is_board_forced() const
{
    return forced_row_ != -1;
}

int UltTtt::get_forced_row() const
{
    return forced_row_;
}

int UltTtt::get_forced_col() const
{
    return forced_col_;
}

bool UltTtt::is_small_board_available(int super_row, int super_col) const
{
    return get_cell(super_row, super_col) == ' ' &&
           !small_boards_[super_row][super_col].is_board_full();
}

bool UltTtt::is_game_over() const
{
    if (check_winner() != ' ') {
        return true;
    }

    for (int row = 0; row < 3; row++) {
        for (int col = 0; col < 3; col++) {
            if (is_small_board_available(row, col)) {
                return false;
            }
        }
    }

    return true;
}

void UltTtt::update_forced(int local_row, int local_col)
{
    if (is_small_board_available(local_row, local_col)) {
        forced_row_ = local_row;
        forced_col_ = local_col;
    } else {
        forced_row_ = -1;
        forced_col_ = -1;
    }
}

bool UltTtt::make_super_move(int super_row, int super_col,
                                  int local_row, int local_col,
                                  char player)
{
    // validate: forced board, availability, cell empty
    if (is_board_forced()) {
        if (super_row != forced_row_ || super_col != forced_col_) {
            return false;
        }
    }
    if (!is_small_board_available(super_row, super_col)) {
        return false;
    }
    if (!small_boards_[super_row][super_col]
            .is_valid_move(local_row, local_col)) {
        return false;
    }

    // execute move and update small board state
    small_boards_[super_row][super_col].make_move(local_row, local_col, player);
    char small_winner = small_boards_[super_row][super_col].check_winner();

    if (small_winner != ' ') {
        TttLogic::make_move(super_row, super_col, small_winner);
    }

    update_forced(local_row, local_col);
    return true;
}

char UltTtt::vsep_char(int super_row, int left_cell) const
{
    if (!is_board_forced() || forced_row_ != super_row)
        return '|';
    if (left_cell == forced_col_ - 1 || left_cell == forced_col_)
        return '!';
    return '|';
}

void UltTtt::print_hsep(int above_row, int below_row) const
{
    cout << "   +";
    for (int col = 0; col < 3; col++) {
        bool forced = is_board_forced() && forced_col_ == col &&
                      (forced_row_ == above_row || forced_row_ == below_row);
        cout << (forced ? "===========" : "-----------") << "+";
    }
    cout << "\n";
}

void UltTtt::print_board() const
{
    cout << "   |     1     |     2     |     3     |\n";
    print_hsep(-1, 0);

    for (int super_row = 0; super_row < 3; super_row++) {

        // collect display lines for each small board in this row
        vector<vector<string>> cell_lines(3);
        for (int super_col = 0; super_col < 3; super_col++) {
            char board_winner = get_cell(super_row, super_col);
            if (board_winner == 'X') {
                cell_lines[super_col] = ART_X;
            } else if (board_winner == 'O') {
                cell_lines[super_col] = ART_O;
            } else {
                cell_lines[super_col] =
                    small_boards_[super_row][super_col].get_display_lines();
            }
        }

        // print 5 display lines across all three small boards
        for (int line = 0; line < 5; line++) {
            if (line == 2)
                cout << " " << (3 - super_row) << " ";
            else
                cout << "   ";
            cout << vsep_char(super_row, -1);
            for (int super_col = 0; super_col < 3; super_col++) {
                cout << cell_lines[super_col][line];
                cout << vsep_char(super_row, super_col);
            }
            cout << "\n";
        }

        int next_row = (super_row < 2) ? super_row + 1 : -1;
        print_hsep(super_row, next_row);
    }
}

void UltTtt::print_status() const
{
    print_board();

    char winner = check_winner();

    if (winner != ' ') {
        cout << "Player " << winner << " wins the game!\n";
    } else if (is_game_over()) {
        cout << "It's a draw!\n";
    } else if (is_board_forced()) {
        cout << "Forced board: (" << (forced_col_ + 1) << ","
                                  << (3 - forced_row_) << ")\n";
    } else {
        cout << "Any board may be chosen.\n";
    }
}
