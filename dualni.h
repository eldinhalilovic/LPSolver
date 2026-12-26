#ifndef DUALNI_H
#define DUALNI_H

#include <string>
#include <vector>
#include "lpmodel.h"
#include "table.h"

// Model u kojem su sva ogranicenja <= (slobodni clanovi smiju biti negativni).
// Jednacina daje dva ogranicenja: <= i >= pomnozeno sa -1.
struct SvedeniModel{
    LpModel model;
    std::vector<std::string> opisi; //sta je uradjeno sa svakim redom
    std::vector<int> izvor; //od kojeg je ogranicenja (od 0) nastao red
    std::vector<int> znak; //-1 ako je red pomnozen sa -1, inace 1
    bool promijenjen = false; //false ako su sva ogranicenja vec bila <=
};

SvedeniModel svediNaManjeJednako(LpModel&);
void ispisiSvodjenje(SvedeniModel&);

bool ciljOptimalan(LpModel&); //min: svi cj >= 0, max: svi cj <= 0
bool imaNegativanB(LpModel&);

// Dualni simplex: red Z je optimalan, a iteracije traju dok ne bude svako b >= 0.
class DualniSimplex{
    Tablica& tablica;
    bool maksimizacija; //true - max, false - min

    int nadjiIzlazni() const; //red sa najnegativnijim b, -1 ako su svi b >= 0
    int nadjiUlaznu(int red) const; //kolona sa najmanjim |cj/aij| za aij < 0, -1 ako takve nema
    void ispisiOmjere(int red) const;

public:
    DualniSimplex(Tablica&, bool maksimizacija);
    //true ako je nadjeno optimalno rjesenje
    bool rijesi(const std::string& naslovPocetne = "Pocetna tablica:");
};

#endif // DUALNI_H
