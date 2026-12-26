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
        {"Zadatak maksimizacija",
         napravi("max", {2, 3}, {{-1, 1}, {1, 3}, {1, 0}}, {5, 35, 20})},

        {"Zadatak minimizacija",
         napravi("min", {-4, -3}, {{2, 1}, {1,1}, {1, 0}}, {10, 8, 4})},

        {"Degeneracija",
         napravi("max", {1, 1}, {{1, 0}, {1, 1}}, {1, 1})},

        {"Neograniceno rjesenje",
         napravi("max", {1, 1}, {{-1, 1}}, {1})},

        {"Dvofazna metoda, minimizacija",
         napravi("min", {2, 3}, {{1, 1}, {1, 0}}, {4, 3}, {1, -1}), 1},

        {"Metoda velikog M, minimizacija",
         napravi("min", {40, 60, 25, 30}, {{1, 2, 1, 0}, {1, 1, 0, 1}}, {40, 30}, {1, 1}), 2},

        {"Pisanje duala, primjer sa vjezbi",
         napravi("min", {1, -2, 1, -1, 1},
                 {{1, -2, 1, 3, 2}, {2, 3, -2, -1, 1}, {1, 3, 0, 0, -4}},
                 {6, 4, 1}, {0, -1, 1}, {2, 4}), 3},

    };
}
