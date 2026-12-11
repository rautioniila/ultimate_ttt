#ifndef BOARDWIDGET_HH
#define BOARDWIDGET_HH

#include <QWidget>
#include <QLabel>
#include <QPixmap>

const int SMALL_BOARD_SIZE = 162;
const int SUPER_BOARD_SIZE = 500;
const int BOARD_SIZE = 3;
const int MARGIN_SIZE = 4;
const int NO_FORCED = -1;

/**
 * @brief Abstract base class for board display widgets.
 *
 * Provides the shared overlay label and player mark pixmaps used by
 * SmallBoardWidget and SuperBoardWidget. Declares the visual interface
 * that all concrete board widgets must implement.
 *
 * Subclass constructors must call build_pixmaps() explicitly after
 * setFixedSize() so that pixmaps are scaled to the correct dimensions.
 */
class BoardWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BoardWidget(QWidget* parent = nullptr);
    virtual ~BoardWidget() = default;

    /**
     * @brief Shows a won-board overlay image covering the entire widget.
     *
     * @param pixmap The image to display (typically the winning player's mark).
     */
    virtual void set_won(const QPixmap& pixmap) = 0;

    /**
     * @brief Highlights or unhighlights this board as the forced board.
     *
     * @param forced True to apply the forced highlight style, false to remove it.
     */
    virtual void set_forced(bool forced) = 0;

    /**
     * @brief Clears the widget to its initial visual state.
     */
    virtual void reset() = 0;

protected:
    QPixmap x_pixmap_;
    QPixmap o_pixmap_;
    QLabel* overlay_;

    /**
     * @brief Builds the scaled X and O pixmaps for this widget's size.
     *
     * Called explicitly by each subclass constructor after setFixedSize(),
     * ensuring pixmaps match the widget's actual dimensions.
     */
    virtual void build_pixmaps() = 0;
};

#endif // BOARDWIDGET_HH
