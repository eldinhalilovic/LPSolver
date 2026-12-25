#ifndef TABLE_H
#define TABLE_H

#include <vector>
#include "razlomak.h"

// Simplex tablica: podaci, pivotiranje i ispis. Rjesavanje je u klasi Simplex.
// Red 0 je red Z, redovi 1..m su ogranicenja. Kolone (od 0) su varijable x1, x2, ...
class Tablica{
    std::vector<std::vector<Razlomak>> tablica; //zadnja kolona je b
    std::vector<int> baza; //indeks bazne varijable za svako ogranicenje (0 je x1)

public:
    //kZ su koeficijenti funkcije cilja, matrica i b ogranicenja (vec u obliku jednacina)
    Tablica(const std::vector<Razlomak>& kZ,
            const std::vector<std::vector<Razlomak>>& matrica,
            const std::vector<Razlomak>& b,
            const std::vector<int>& pocetnaBaza);

    int brKolona() const; //broj varijabli, bez kolona Z i b
    int brOgranicenja() const;
    const Razlomak& element(int red, int kolona) const;
    const Razlomak& b(int red) const; //u redu 0 stoji -Z
    int baznaVarijabla(int red) const; //red od 1 do m
    bool uBazi(int kolona) const;

    void pivotiraj(int red, int kolona);
    //ako su zadani pivot red i kolona, pivot element je u zagradama
    void ispisi(int pivotRed = -1, int pivotKolona = -1) const;
};

#endif // TABLE_H
