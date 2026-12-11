#include "boardwidget.hh"

BoardWidget::BoardWidget(QWidget* parent)
    : QWidget(parent), overlay_(new QLabel(this))
{
    overlay_->setAlignment(Qt::AlignCenter);
    overlay_->setStyleSheet("background-color: transparent;");
    overlay_->hide();
}
