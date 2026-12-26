#ifndef RJESAVAC_H
#define RJESAVAC_H

#include <vector>
#include "lpmodel.h"

//DUAL i SENZITIVNA nisu nacini rjesavanja nego oznake gotovih primjera
enum Metoda{ PITAJ = 0, DVOFAZNA = 1, VELIKO_M = 2, DUAL = 3, DUALNI_SIMPLEX = 4, SENZITIVNA = 5 };

// Kako je red standardnog oblika nastao od ogranicenja modela
struct RedOblika{
    int ogranicenje; //redni broj ogranicenja (od 0)
    int znak; //-1 ako je pomnozeno sa -1, inace 1
    int dopunska; //1 - dodana dopunska, -1 - oduzeta viskovna, 0 - nema je (jednacina)
};

// Ishod rjesavanja, potreban za senzitivnu analizu
struct Rezultat{
    bool optimalno = false; //ostalo vazi samo ako je true
    std::vector<RedOblika> redovi;
    //Bazne varijable po redovima posljednje tablice. Vjestacka iz reda i (od 0) ima indeks
    //(broj ostalih varijabli) + i. Moze ih biti manje nego redova, jer dvofazna uklanja zavisne redove.
    std::vector<int> baza;
    bool dopunskeU = false; //dopunske se zovu u1, u2, ... (dualni simplex)
};

// Sama bira metodu, ili pita korisnika ako ih ima vise. Ispisuje cijeli postupak.
Rezultat rijesi(LpModel&, int zadanaMetoda = PITAJ);

#endif // RJESAVAC_H
