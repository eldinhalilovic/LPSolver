#include "primjeri.h"

// Pravi model. Ako tipovi ogranicenja nisu zadani, sva su tipa <=
static LpModel napravi(const std::string& tip,
                       const std::vector<Razlomak>& z,
                       const std::vector<std::vector<Razlomak>>& a,
                       const std::vector<Razlomak>& b,
                       std::vector<int> tip_ogr = {},
                       const std::vector<int>& neogranicene = {}){
    if(tip_ogr.empty()) tip_ogr.assign(a.size(), -1);
    LpModel lp;
    lp.seter_tipZx(tip);
    lp.seter_koefZx(z);
    lp.seter_koefAij(a);
    lp.seter_tipOgr(tip_ogr);
    lp.seter_koefB(b);
    lp.seter_neogranicene(neogranicene);
    return lp;
}

std::vector<Primjer> gotoviPrimjeri(){
    return {
        {"Simplex metod, max",
         napravi("max", {2, 3}, {{-1, 1}, {1, 3}, {1, 0}}, {5, 35, 20})},

        {"Simplex metod, min",
         napravi("min", {-4, -3}, {{2, 1}, {1,1}, {1, 0}}, {10, 8, 4})},

        {"Simplex metod, degenerisano rjesenje, max",
         napravi("max", {1, 1}, {{1, 0}, {1, 1}}, {1, 1})},

        {"Simplex metod, neograniceno rjesenje, max",
         napravi("max", {1, 1}, {{-1, 1}}, {1})},

        {"Dvofazna metoda, min",
         napravi("min", {2, 3}, {{1, 1}, {1, 0}}, {4, 3}, {1, -1}), 1},

        {"Metoda velikog M, min",
         napravi("min", {40, 60, 25, 30}, {{1, 2, 1, 0}, {1, 1, 0, 1}}, {40, 30}, {1, 1}), 2},

        {"Pisanje duala, min u max",
         napravi("min", {1, -2, 1, -1, 1},
                 {{1, -2, 1, 3, 2}, {2, 3, -2, -1, 1}, {1, 3, 0, 0, -4}},
                 {6, 4, 1}, {0, -1, 1}, {2, 4}), 3},

        {"Dualni simplex metod, min",
         napravi("min", {9, 1, 1}, {{3, -1, 2}, {4, 2, -1}}, {-1, 5}, {1, 1}), 4},

        {"Senzitivna analiza, vjezbe 8 zadatak 1, max",
         napravi("max", {2, 3}, {{-1, 1}, {1, 3}, {1, 0}}, {5, 35, 20}), 5}

    };
}
