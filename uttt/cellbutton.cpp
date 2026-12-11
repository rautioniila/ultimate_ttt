/*
 * Tiedostossa toteutetaan CellButton-luokan metodit.
 */

#include "cellbutton.hh"

CellButton::CellButton(int super_row, int super_col, int local_row,
                       int local_col, QWidget* parent):
    QPushButton(parent),
    super_row_(super_row),
    super_col_(super_col),
    local_row_(local_row),
    local_col_(local_col)
{
    setFixedSize(BUTTON_SIZE, BUTTON_SIZE);

    connect(this, &QPushButton::clicked,
            this, &CellButton::handle_click);
}

void CellButton::set_marking(const QPixmap &pixmap)
{
    setIcon(QIcon(pixmap));
}

void CellButton::reset()
{
    setIcon(QIcon());
}

void CellButton::handle_click()
{
    // Emit lähettää signaalin eteenpäin SmallBoardWidgetille
    emit cell_clicked(super_row_, super_col_, local_row_, local_col_);
}
