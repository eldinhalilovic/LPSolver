#ifndef SIMPLEX_H
#define SIMPLEX_H

#include <string>
#include "table.h"

// Simplex iteracije nad vec pripremljenom tablicom (pocetna baza je dopustiva).
// Red cilja moze sadrzavati M. Vjestacke varijable su tada zadnje kolone.
class Simplex{
    Tablica& tablica;
    bool maksimizacija; //true - max, false - min
    int brVjestackih; //samo za metodu velikog M, inace 0

    int nadjiUlaznu() const; //kolona koja ulazi u bazu, -1 ako je rjesenje optimalno
    int nadjiIzlazni(int kolona) const; //red koji izlazi iz baze, -1 ako takvog nema
    int vjestackaUBazi() const; //red u kojem je vjestacka veca od 0, -1 ako takvog nema
    void ispisiNemaRjesenja(int red) const;
    void ispisiDegeneraciju(int red, int kolona) const; //poruka prije pivotiranja
    void ispisiNapomene() const; //degenerisano i visestruko rjesenje

public:
    Simplex(Tablica&, bool maksimizacija, int brVjestackih = 0);
    //iteracije do optimalne tablice; false ako je rjesenje neograniceno ili simplex kruzi
    bool iteriraj(const std::string& naslovPocetne = "Pocetna tablica:");
    //iteracije i ispis rjesenja; true ako je nadjeno optimalno rjesenje
    bool rijesi(const std::string& naslovPocetne = "Pocetna tablica:");
    void ispisiRjesenje() const; //iz optimalne i dopustive tablice
};

#endif // SIMPLEX_H
