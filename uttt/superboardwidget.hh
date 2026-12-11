/*
 * Tiedostossa määritetään SuperBoardWidget-luokka, eli koko pelilauta.
 * Myös tämä luokka perii BoardWidget-luokan.
 */

#ifndef SUPERBOARDWIDGET_HH
#define SUPERBOARDWIDGET_HH
#include "boardwidget.hh"
#include "smallboardwidget.hh"
#include <array>

class SuperBoardWidget : public BoardWidget
{
    Q_OBJECT

public:
    /**
     * @brief SuperBoardWidget
     * @param parent
     * Luokan rakentaja.
     */
    SuperBoardWidget(QWidget* parent = nullptr);

    /**
     * @brief ~SuperBoardWidget
     * Luokan purkaja.
     */
    virtual ~SuperBoardWidget() = default;

    /**
     * @brief set_won
     * @param pixmap
     * Asettaa pelin voittajan asettamalla parametrina saadun kuvan.
     */
    void set_won(const QPixmap& pixmap) override;

    /**
     * @brief set_forced
     * @param forced
     * Tämä pakotettu metodi on jätetty tyhjäksi tässä luokassa.
     */
    void set_forced(bool forced) override;

    /**
     * @brief set_forced_board
     * @param forced_row
     * @param forced_col
     * Asettaa annettujen koordinaattien perusteella osalaudan pakotetuksi.
     */
    void set_forced_board(int forced_row, int forced_col);

    /**
     * @brief set_cell_mark
     * @param super_row
     * @param super_col
     * @param local_row
     * @param local_col
     * @param player
     * Ohjaa merkkauksen tietylle osalaudan merkattavaksi.
     */
    void set_cell_mark(int super_row, int super_col,
                       int local_row, int local_col, char player);

    /**
     * @brief set_small_board_won
     * @param super_row
     * @param super_col
     * @param player
     * Asettaa osalaudan voitetuksi, jos ruudukko on pelattu läpi.
     */
    void set_small_board_won(int super_row, int super_col, char player);

    /**
     * @brief reset
     * Nollaa kaikki tallennetut osalaudat.
     */
    void reset() override;

signals:
    /**
     * @brief cell_clicked
     * @param super_row
     * @param super_col
     * @param local_row
     * @param local_col
     * Välittää SmallBoardWidgetiltä saadun signaalin, jossa on
     * painetun ruudun sijainti ja välittää tämän MainWindowille.
     */
    void cell_clicked(int super_row, int super_col,
                      int local_row, int local_col);

protected:
    /**
     * @brief build_pixmaps
     * Lataa tiedostoista merkkien kuvat ja tallentaa ne.
     */
    void build_pixmaps() override;

private:
    std::array<std::array<SmallBoardWidget*, BOARD_SIZE>, BOARD_SIZE> small_boards_;
};

#endif // SUPERBOARDWIDGET_HH
