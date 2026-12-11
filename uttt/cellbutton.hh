/*
 * Tiedostossa määritellään CellButton-luokka, joka perii
 * QPushButton-luokan. Luokka tekee peliin itse ruutujen logiikan.
 */

#ifndef CELLBUTTON_HH
#define CELLBUTTON_HH
#include <QPushButton>

const int BUTTON_SIZE = 50;

class CellButton : public QPushButton
{
    Q_OBJECT

public:
    /**
     * @brief CellButton
     * @param super_row
     * @param super_col
     * @param local_row
     * @param local_col
     * @param parent
     * Luokan rakentaja.
     */
    CellButton(int super_row, int super_col, int local_row,
               int local_col, QWidget* parent = nullptr);

    /**
     * @brief ~CellButton
     * Luokan purkaja.
     */
    virtual ~CellButton() = default;

    /**
     * @brief set_marking
     * @param pixmap
     * Asettaa merkin ruutuun, eli "itsensä päälle".
     */
    void set_marking(const QPixmap& pixmap);

    /**
     * @brief reset
     * Tyhjentää ruutuun tallennetun merkin.
     */
    void reset();

signals:
    /**
     * @brief cell_clicked
     * @param super_row
     * @param super_col
     * @param local_row
     * @param local_col
     * Signaali, joka välittää ruutua painaessa tämän sijainnin.
     */
    void cell_clicked(int super_row, int super_col, int local_row,
                      int local_col);

private slots:
    /**
     * @brief handle_click
     * Suorittaa signaalin saapuessa cell_clicked-signaalin.
     */
    void handle_click();

private:
    int super_row_ = 0;
    int super_col_ = 0;
    int local_row_ = 0;
    int local_col_ = 0;
};

#endif // CELLBUTTON_HH
