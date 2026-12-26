#ifndef UNOS_H
#define UNOS_H

#include <string>
#include "lpmodel.h"

// Baca se kad vise nema ulaza (npr. Ctrl+Z), da program zavrsi umjesto da se vrti u krug
struct KrajUnosa{};

std::string procitajRed(const std::string& poruka); //jedan red, bez razmaka na pocetku i kraju
int procitajCijeli(const std::string& poruka, int najmanji, int najveci); //ponavlja dok unos nije ispravan
Razlomak procitajRazlomak(const std::string& poruka); //prihvata 5, -7/3, 2.5 i 2,5

//zaDual: dodatno pita koje su varijable neogranicene po znaku
LpModel rucniUnos(bool zaDual = false);

#endif // UNOS_H
