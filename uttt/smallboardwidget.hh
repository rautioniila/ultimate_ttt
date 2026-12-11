/*
 * Tiedostossa määritellään SmallBoardWidget-luokka, eli osalauta.
 * Luokka perii BoardWidget-luokan.
 */

#ifndef SMALLBOARDWIDGET_HH
#define SMALLBOARDWIDGET_HH
#include "boardwidget.hh"
#include "cellbutton.hh"
#include <QPaintEvent>
#include <array>


class SmallBoardWidget : public BoardWidget
{
    Q_OBJECT

public:
    /**
     * @brief SmallBoardWidget
     * @param super_row
     * @param super_col
     * @param parent
     * Luokan rakentaja.
     */
    SmallBoardWidget(int super_row, int super_col, QWidget* parent = nullptr);

    /**
     * @brief ~SmallBoardWidget
     * Luokan purkaja.
     */
    virtual ~SmallBoardWidget() = default;

    /**
     * @brief set_won
     * @param pixmap
     * Asettaa laudan voitetuksi, voittaja annetaan parametrina.
     */
    void set_won(const QPixmap& pixmap) override;

    /**
     * @brief set_forced
     * @param forced
     * Parametrin mukaan asettaa laudan pakotetuksi tai poistaa pakotuksen.
     */
    void set_forced(bool forced) override;

    /**
     * @brief reset
     * Nollaa laudan alkutilanteeseen poistaen kaikki merkit ja pakotuksen.
     */
    void reset() override;

    /**
     * @brief set_cell_mark
     * @param row
     * @param col
     * @param player
     * Asettaa annettuun ruutuun annetun pelaajan merkin.
     */
    void set_cell_mark(int row, int col, char player);

signals:
    /**
     * @brief cell_clicked
     * @param super_row
     * @param super_col
     * @param local_row
     * @param local_col
     * Välittää CellButtonilta saadun osoitteen signaalin
     * SuperBoardWidgetille.
     */
    void cell_clicked(int super_row, int super_col,
                      int local_row, int local_col);

protected:
    /**
     * @brief build_pixmaps
     * Lataa tiedostoista merkkien kuvat ja tallentaa ne.
     */
    void build_pixmaps() override;

    /**
     * @brief paintEvent
     * @param event
     * Piirtää pakottaessa laudan ympärille keltaisen reunuksen.
     */
    void paintEvent(QPaintEvent* event) override;

private:
    bool is_forced_ = false;
    std::array<std::array<CellButton*, BOARD_SIZE>, BOARD_SIZE> boxes_;
};

#endif // SMALLBOARDWIDGET_HH
