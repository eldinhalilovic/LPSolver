#ifndef VELIKOM_H
#define VELIKOM_H

#include <vector>
#include "table.h"

// Metoda velikog M: vjestacke varijable ulaze u funkciju cilja sa -M (max) ili +M (min).
class VelikoM{
    Tablica& tablica;
    std::vector<Razlomak> kZ; //originalna funkcija cilja
    bool maksimizacija; //true - max, false - min
    int brVjestackih; //to su zadnje kolone tablice

public:
    VelikoM(Tablica&, const std::vector<Razlomak>& kZ, bool maksimizacija, int brVjestackih);
    bool rijesi(); //true ako je nadjeno optimalno rjesenje
};

#endif // VELIKOM_H
