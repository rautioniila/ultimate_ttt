/*
 * Tiedostossa toteutetaan SuperBoardWidget-luokan metodit.
 */

#include "superboardwidget.hh"
#include <QGridLayout>
#include <QPixmap>

SuperBoardWidget::SuperBoardWidget(QWidget *parent):
    BoardWidget(parent)
{
    QGridLayout* layout = new QGridLayout(this);

    layout->setContentsMargins
        (MARGIN_SIZE, MARGIN_SIZE, MARGIN_SIZE, MARGIN_SIZE);

    // Lisätään alilaudat tietorakenteeseen
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            SmallBoardWidget* board = new SmallBoardWidget(row, col, this);
            small_boards_[row][col] = board;
            layout->addWidget(board, row, col);

            // Yhdistetään saatu signaali menemään eteenpäin
            connect(board, &SmallBoardWidget::cell_clicked,
                    this, &SuperBoardWidget::cell_clicked);
        }
    }

    setFixedSize(SUPER_BOARD_SIZE, SUPER_BOARD_SIZE);
    build_pixmaps();
}

void SuperBoardWidget::set_won(const QPixmap &pixmap)
{
    overlay_->setPixmap(pixmap);
    overlay_->setGeometry(rect());
    overlay_->show();
}

void SuperBoardWidget::set_forced(bool /*forced*/)
{
    // Tällä ei tehdä mitään tässä luokassa, mutta on pakko sisällyttää
}

void SuperBoardWidget::set_forced_board(int forced_row, int forced_col)
{
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            // Tallennetaan totuusarvo sille, onko kyseessä korostettava
            // Samalla nollataan aiempi korostus, kun käydään koko lauta läpi
            bool is_target = (row == forced_row && col == forced_col);
            small_boards_[row][col]->set_forced(is_target);
        }
    }
}

void SuperBoardWidget::set_cell_mark
    (int super_row, int super_col, int local_row, int local_col, char player)
{
    small_boards_[super_row][super_col]->
        set_cell_mark(local_row, local_col, player);
}

void SuperBoardWidget::set_small_board_won
    (int super_row, int super_col, char player)
{
    if (player == 'X') {
        small_boards_[super_row][super_col]->set_won(x_pixmap_);
    } else {
        small_boards_[super_row][super_col]->set_won(o_pixmap_);
    }
}

void SuperBoardWidget::reset()
{
    overlay_->hide();

    for (const auto& row : small_boards_) {
        for (const auto& board : row) {
            board->reset();
        }
    }
}

void SuperBoardWidget::build_pixmaps()
{
    x_pixmap_ = QPixmap(":/images/x.png");
    o_pixmap_ = QPixmap(":/images/o.png");
}
