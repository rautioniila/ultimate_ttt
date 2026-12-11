/* STUDENT: DO NOT MODIFY THIS FILE! */

#ifndef TTT_LOGIC_HH
#define TTT_LOGIC_HH

#include <vector>
#include <string>

/**
 * @brief Represents the logic of a single 3x3 Tic-Tac-Toe board.
 *
 * Stores the board state and provides methods for making moves,
 * checking for a winner, and producing display output.
 * Intended as a base class for UltTtt.
 */
class TttLogic {
public:
    TttLogic();
    virtual ~TttLogic() = default;

    /**
     * @brief Checks whether a cell is available to play.
     *
     * @param row Row index (0-2)
     * @param col Column index (0-2)
     * @return True if the cell is empty, false otherwise.
     */
    bool is_valid_move(int row, int col) const;

    /**
     * @brief Checks whether every cell on the board has been played.
     *
     * @return True if no empty cells remain, false otherwise.
     */
    bool is_board_full() const;

    /**
     * @brief Places a player's mark on the given cell.
     *
     * Does nothing if the cell is already occupied or the board is full.
     *
     * @param row Row index (0-2)
     * @param col Column index (0-2)
     * @param player The player mark ('X' or 'O')
     */
    void make_move(int row, int col, char player);

    /**
     * @brief Clears all cells, resetting the board to its initial state.
     */
    void reset();

    /**
     * @brief Returns the mark stored in a given cell.
     *
     * @param row Row index (0-2)
     * @param col Column index (0-2)
     * @return The character at that cell (' ', 'X', or 'O').
     */
    char get_cell(int row, int col) const;

    /**
     * @brief Checks whether a player has won the board.
     *
     * @return The winning player's mark ('X' or 'O'), or ' ' if no winner yet.
     */
    char check_winner() const;

    /**
     * @brief Prints the board to standard output.
     */
    virtual void print_board() const;

    /**
     * @brief Prints the board followed by a status line (winner, draw, or in progress).
     */
    virtual void print_status() const;

    /**
     * @brief Returns the board as a vector of display-ready strings.
     *
     * Produces 5 lines in the format " X | O |   " / "---+---+---".
     *
     * @return Vector of 5 strings representing the board rows and separators.
     */
    std::vector<std::string> get_display_lines() const;

private:
    char game_board_[3][3];
};

#endif // TTT_LOGIC_HH
