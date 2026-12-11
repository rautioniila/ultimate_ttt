/* Tekijä: Niila Rautio
 * Opiskelijanumero: 152972439
 * Sähköposti: niila.rautio@tuni.fi
 * Kurssi: COMP.CS.115 Ohjelmointi 3: rajapinnat
 * Luontipäivä: 6.12.2026
 *
 * Kuvaus:
 * Ohjelma on graafisella käyttöliittymällä toimiva Ultimate ristinolla -peli.
 * Peli on tarkoitettu pelattavaksi kahdella hengellä. Pelin ohjeet löytyvät
 * tiedostosta instructions.txt.
 *
 * Toteutusratkaisut:
 * Käyttöliittymä on jaettu omiin luokkiinsa: MainWindow hallinnoi ikkunaa ja
 * yhdistää klikkaussignaalit UltTtt-pelilogiikkaan, kun taas SuperBoardWidget,
 * SmallBoardWidget ja CellButton muodostavat pelilaudan rakenteen.
 *
 * Loin luokat erikseen osalaudalle ja koko laudalle, koska tämä tekee
 * mielestäni ohjelmani rakenteesta järkevämmän. CellButton perii QPushButton-
 * luokan. Pelilautaluokat perivät abstraktin BoardWidget-luokan.
 * Array toimi tietorakenteina näissä luokissa, koska alkioiden määrä on
 * vakio, jolloin tämä on todella selkeä ja tehokas.
*/




#include "mainwindow.hh"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    MainWindow w;
    w.show();
    return a.exec();
}
