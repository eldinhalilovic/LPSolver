#ifndef DVOFAZNA_H
#define DVOFAZNA_H

#include <vector>
#include "table.h"

// Simplex u dvije faze, za modele sa vjestackim varijablama.
// Faza 1: minW = y1 + y2 + ...   Faza 2: originalna funkcija cilja.
class DvofaznaMetoda{
    Tablica& tablica;
    std::vector<Razlomak> kZ; //originalna funkcija cilja
    bool maksimizacija; //true - max, false - min (vazi za fazu 2)
    int brX; //broj kolona koje nisu vjestacke; vjestacke su desno od njih

    bool prvaFaza(); //false ako se ne moze preci na fazu 2
    void izbaciVjestacke();
    bool drugaFaza();

public:
    DvofaznaMetoda(Tablica&, const std::vector<Razlomak>& kZ, bool maksimizacija, int brVjestackih);
    bool rijesi(); //true ako je nadjeno optimalno rjesenje
};

#endif // DVOFAZNA_H
