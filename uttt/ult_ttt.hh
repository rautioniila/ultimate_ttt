/* STUDENT: DO NOT MODIFY THIS FILE! */

#ifndef ULT_TTT_HH
#define ULT_TTT_HH

#include "ttt_logic.hh"
#include <vector>
#include <string>


/**
 * @brief Represents the logic of an Ultimate Tic-Tac-Toe game.
 *
 * Inherits from TttLogic to track the state of the 3x3 super board,
 * while owning nine TttLogic instances for the local boards.
 * Enforces the forcing rule: a move at local cell (r, c) forces the
 * opponent to play on super board (r, c) next turn.
 */
class UltTtt : public TttLogic {
public:

    UltTtt();

    /**
     * @brief Attempts to make a move on the super board.
     *
     * Validates the forced-board constraint, board availability,
     * and cell availability before executing the move. Updates
     * the super board if the local board is won, and recalculates
     * the forced board for the next turn.
     *
     * @param super_row Row of the target local board (0-2)
     * @param super_col Column of the target local board (0-2)
     * @param local_row Row of the cell within the local board (0-2)
     * @param local_col Column of the cell within the local board (0-2)
     * @param player The player making the move ('X' or 'O')
     * @return True if the move was legal and executed, false otherwise.
     */
    bool make_super_move(int super_row, int super_col,
                            int local_row, int local_col,
                            char player);

    /**
     * @brief Checks whether the next player is constrained to a specific board.
     *
     * @return True if a forced board is set, false if any board may be chosen.
     */
    bool is_board_forced() const;

    /**
     * @brief Returns the row of the currently forced local board.
     *
     * @return Row index (0-2), or -1 if no board is forced.
     */
    int get_forced_row() const;

    /**
     * @brief Returns the column of the currently forced local board.
     *
     * @return Column index (0-2), or -1 if no board is forced.
     */
    int get_forced_col() const;

    /**
     * @brief Checks whether a local board can still be played on.
     *
     * A board is available if it has not been won and is not full.
     *
     * @param super_row Row of the local board (0-2)
     * @param super_col Column of the local board (0-2)
     * @return True if the board is available, false otherwise.
     */
    bool is_small_board_available(int super_row, int super_col) const;

    /**
     * @brief Checks whether the game has ended.
     *
     * The game is over when a player has won the super board,
     * or no available boards remain.
     *
     * @return True if no more moves are possible, false otherwise.
     */
    bool is_game_over() const;

    /**
     * @brief Prints the full super board with all local boards to standard output.
     */
    void print_board() const override;

    /**
     * @brief Prints the board followed by a status line (winner, draw, or forced board).
     */
    void print_status() const override;

    /**
     * @brief Resets the entire game: super board, all local boards, and forced state.
     */
    void reset_game();

    // ASCII art for claimed small boards — 5 lines x 11 chars each
    const std::vector<std::string> ART_X = {
        R"(   \   /   )",
        R"(    \ /    )",
        R"(     X     )",
        R"(    / \    )",
        R"(   /   \   )",
    };

    const std::vector<std::string> ART_O = {
        "   OOOOO   ",
        " OO     OO ",
        " O       O ",
        " OO     OO ",
        "   OOOOO   ",
    };

private:
    TttLogic small_boards_[3][3];
    int forced_row_; // -1 = any board may be chosen
    int forced_col_;

    void update_forced(int local_row, int local_col);
    char vsep_char(int super_row, int left_cell) const;
    void print_hsep(int above_row, int below_row) const;
};

#endif // ULT_TTT_HH
