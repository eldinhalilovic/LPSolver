#ifndef PRIMJERI_H
#define PRIMJERI_H

#include <string>
#include <vector>
#include "lpmodel.h"

struct Primjer{
    std::string naziv; //ispisuje se u meniju
    LpModel model;
};

// Gotovi primjeri. Novi primjer se dodaje u primjeri.cpp i sam se pojavi u meniju.
std::vector<Primjer> gotoviPrimjeri();

#endif // PRIMJERI_H
