/*
 * Tiedostossa määritellään SmallBoardWidget-luokan metodit, eli
 * osalaudan logiikka käyttöliittymään. Käytännössä siis yksittäinen
 * ristinolla-peli.
 */

#include "smallboardwidget.hh"
#include <QGridLayout>
// Käytetään korostamaan pelattava ruudukko
#include <QPainter>
#include <QPen>

SmallBoardWidget::SmallBoardWidget(int super_row, int super_col,
                                   QWidget *parent):
    BoardWidget(parent)

{
    QGridLayout* layout = new QGridLayout(this);
    layout->setContentsMargins
        (MARGIN_SIZE, MARGIN_SIZE, MARGIN_SIZE, MARGIN_SIZE);

    // Tehdään napit osalautaan
    for (int row = 0; row < BOARD_SIZE; ++row) {
        for (int col = 0; col < BOARD_SIZE; ++col) {
            CellButton* btn = new CellButton(
                super_row, super_col, row, col, this);
            boxes_[row][col] = btn;
            layout->addWidget(btn, row, col);

            // Yhdistetään signaali menemään SuperBoardWidgetille
            connect(btn, &CellButton::cell_clicked, this,
                    &SmallBoardWidget::cell_clicked);
        }
    }

    setFixedSize(SMALL_BOARD_SIZE, SMALL_BOARD_SIZE);
    build_pixmaps();
}

void SmallBoardWidget::set_won(const QPixmap &pixmap)
{
    overlay_->setPixmap(pixmap);
    overlay_->setGeometry(rect());
    overlay_->show();
}

void SmallBoardWidget::set_forced(bool forced)
{  
    is_forced_ = forced;
    update();
}

void SmallBoardWidget::reset()
{
    overlay_->hide();
    set_forced(false);

    for (const auto& big_box : boxes_) {
        for (const auto& box : big_box) {
            box->reset();
        }
    }
}

void SmallBoardWidget::set_cell_mark(int row, int col, char player)
{
    if (player == 'X') {
        boxes_[row][col]->set_marking(x_pixmap_);
    } else {
        boxes_[row][col]->set_marking(o_pixmap_);
    }
}

void SmallBoardWidget::build_pixmaps()
{
    x_pixmap_ = QPixmap(":/images/x.png");
    o_pixmap_ = QPixmap(":/images/o.png");
}

void SmallBoardWidget::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);

    if (is_forced_) {
        QPainter painter(this);
        painter.setPen(QPen(Qt::yellow, MARGIN_SIZE));
        painter.drawRect(rect());
    }
}
