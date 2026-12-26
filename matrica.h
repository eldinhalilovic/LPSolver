#ifndef MATRICA_H
#define MATRICA_H

#include <string>
#include <vector>
#include "razlomak.h"

using Vektor = std::vector<Razlomak>;
using Matrica = std::vector<Vektor>; //po redovima

Matrica pomnozi(const Matrica&, const Matrica&);
Vektor pomnozi(const Matrica&, const Vektor&); //matrica * kolona
Vektor pomnozi(const Vektor&, const Matrica&); //red * matrica
Razlomak pomnozi(const Vektor&, const Vektor&);

//false ako matrica nema inverznu
bool inverzna(const Matrica&, Matrica& rezultat);

int rang(Matrica);

std::string tekstVektora(const Vektor&); //npr. "(3, 2, 0)"
std::string tekstVektora(const std::vector<std::string>&);

//ispisuje "ime =" i matricu ispod; imena kolona i redova nisu obavezna
void ispisiMatricu(const std::string& ime, const Matrica&,
                   const std::vector<std::string>& kolone = {},
                   const std::vector<std::string>& redovi = {});

#endif // MATRICA_H
