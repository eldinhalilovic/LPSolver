#ifndef STANDARDNI_OBLIK_H
#define STANDARDNI_OBLIK_H

#include <string>
#include <vector>
#include "lpmodel.h"

// Model pretvoren u jednacine sa b >= 0.
// Varijable se numerisu od 0 (0 je x1): prvo originalne, zatim dopunske i viskovne
// redom po ogranicenjima (x), a vjestacke na kraju.
// Vjestacke se u dvofaznoj metodi zovu y1, y2, ..., a u metodi velikog M nastavljaju numeraciju x.
struct StandardniOblik{
    std::vector<std::vector<Razlomak>> matrica;
    std::vector<Razlomak> b;
    std::vector<int> baza; //pocetna bazna varijabla za svako ogranicenje

    std::vector<int> dopunske;  //dodane za <=
    std::vector<int> viskovne;  //oduzete za >=
    std::vector<int> vjestacke; //dodane za >= i =
    std::vector<int> pomnozeni; //ogranicenja pomnozena sa -1

    std::vector<std::string> nazivi(bool vjestackeY) const; //imena svih varijabli po kolonama
    void ispisi(LpModel&, bool vjestackeY) const;
};

StandardniOblik napraviStandardniOblik(LpModel&);

#endif // STANDARDNI_OBLIK_H
