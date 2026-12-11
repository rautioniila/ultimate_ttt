/*
 * Tiedostossa toteutetaan koko ohjelman graafinen käyttöliittymä.
 * Tässä kutsutaan annettua pelin logiikan määrittelevää luokkaa
 * UltTtt ja luotua luokkaa SuperBoardWidget.
 */

#include "mainwindow.hh"
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow{parent}
{
    QWidget* window = new QWidget(this);
    setCentralWidget(window);

    QGridLayout* layout = new QGridLayout(window);

    board_ = new SuperBoardWidget(window);
    label_ = new QLabel("Turn: X", window);
    reset_button_ = new QPushButton("Reset", window);
    quit_button_ = new QPushButton("Quit", window);

    layout->addWidget(board_, 0, 0, 1, 2);
    layout->addWidget(label_, 1, 0, 1, 2);
    layout->addWidget(reset_button_, 2, 0);
    layout->addWidget(quit_button_, 2, 1);

    connect(quit_button_, &QPushButton::clicked,
            this, &MainWindow::close);
    connect(reset_button_, &QPushButton::clicked,
            this, &MainWindow::reset_game);
    connect(board_, &SuperBoardWidget::cell_clicked,
            this, &MainWindow::handle_click);
}

void MainWindow::reset_game()
{
    board_->reset();
    game_.reset_game();
    current_player_ = 'X';

    label_->setStyleSheet("");
    label_->setText("Turn: X");
}

void MainWindow::handle_click(int super_row, int super_col,
                              int local_row, int local_col)
{
    if (!game_.is_game_over()) {
        if (game_.make_super_move(super_row, super_col, local_row,
                                  local_col, current_player_)) {

            board_->set_forced_board(game_.get_forced_row(),
                                     game_.get_forced_col());
            board_->set_cell_mark(super_row, super_col, local_row,
                                  local_col, current_player_);

            // Poistetaan mahdollinen voiton/virheen tyyli
            label_->setStyleSheet("");

            // Get_cell palauttaa ' ', jos on tasapeli
            if (game_.get_cell(super_row, super_col) != ' ') {
                board_->set_small_board_won(super_row, super_col,
                                            current_player_);
            }

            if (game_.is_game_over()) {
                char game_check = game_.check_winner();

                if (game_check == ' ') {
                    label_->setStyleSheet
                        ("color: yellow; border: 2px solid yellow ; padding: 2px;");
                    label_->setText("It's a draw!");
                } else {
                    label_->setStyleSheet
                        ("color: green; border: 2px solid green; padding: 2px;");
                    label_->setText(QString("Winner: ") + game_check);
                }

                // Siirretään korostus koko laudalta pois ja lopetetaan peli
                board_->set_forced_board(NO_FORCED, NO_FORCED);
                return;
            }

            // Vaihdetaan vuoroa
            current_player_ = (current_player_ == 'X') ? 'O' : 'X';
            label_->setText(QString("Turn: ") + current_player_);

        // Jos ei ole laillinen siirto, metodi antaa vain virheilmoituksen
        } else {
            label_->setStyleSheet
                ("color: red; border: 2px solid red; padding: 2px;");
            label_->setText
                (QString("Invalid move! Turn: ") + current_player_);
        }
    }
}
