#ifndef SIMPLEX_H
#define SIMPLEX_H

#include "table.h"

// Obicni simplex nad vec pripremljenom tablicom (pocetna baza je dopustiva)
class Simplex{
    Tablica& tablica;
    bool maksimizacija; //true - max, false - min

    int nadjiUlaznu() const; //kolona koja ulazi u bazu, -1 ako je rjesenje optimalno
    int nadjiIzlazni(int kolona) const; //red koji izlazi iz baze, -1 ako takvog nema
    void ispisiRjesenje() const;
    void ispisiDegeneraciju(int red, int kolona) const; //poruka prije pivotiranja
    void ispisiNapomene() const; //degenerisano i visestruko rjesenje

public:
    Simplex(Tablica&, bool maksimizacija);
    void rijesi();
};

#endif // SIMPLEX_H
