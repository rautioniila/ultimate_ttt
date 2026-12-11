/*
 * Tiedosto määrittelee ohjelman graafisen käyttöliittymän luokan metodit ja
 * jäsenmuutujat. Tämä perii QMainWindow luokan.
 */

#ifndef MAINWINDOW_HH
#define MAINWINDOW_HH

#include "superboardwidget.hh"
#include "ult_ttt.hh"
#include <QMainWindow>

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    /**
     * @brief MainWindow
     * @param parent
     * Luokan rakentaja.
     */
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    /**
     * @brief reset_game
     * Suorittaa nollaukseen liittyvät toimenpiteet signaalin saapuessa.
     */
    void reset_game();

    /**
     * @brief handle_click
     * @param super_row
     * @param super_col
     * @param local_row
     * @param local_col
     * Suorittaa painallussignaalin saapuessa pelin mukaisen toimenpiteen.
     */
    void handle_click(int super_row, int super_col,
                      int local_row, int local_col);

private:
    SuperBoardWidget* board_ = nullptr;
    QLabel* label_ = nullptr;
    QPushButton* reset_button_ = nullptr;
    QPushButton* quit_button_ = nullptr;
    UltTtt game_;
    char current_player_ = 'X';
};

#endif // MAINWINDOW_HH
