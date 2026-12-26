#ifndef DUAL_H
#define DUAL_H

#include <string>
#include <vector>
#include "lpmodel.h"

// Od primala (P) pravi i ispisuje dual (D). Dual se ne rjesava.
class Dual{

    bool maks; //tip primala: true - max, false - min
    std::vector<Razlomak> c; //koef. funkcije cilja primala
    std::vector<std::vector<Razlomak>> matrica; //ogranicenja pripremljenog primala
    std::vector<Razlomak> b;
    std::vector<int> tip; //-1 je <=, 0 je =, 1 je >=
    std::vector<bool> pomnozeno; //da li je ogranicenje pomnozeno sa -1
    std::vector<bool> neogranicena; //po jedna za svaku varijablu primala

    void pripremiPrimal(); //min: sva ogranicenja >= ili =, max: <= ili =
    void ispisiPripremu() const;
    void ispisiDual() const;

public:
    Dual(LpModel&);
    void ispisi() const;
};

#endif // DUAL_H
