#include <iostream>
#include "velikom.h"
#include "simplex.h"
#include "lpmodel.h"

VelikoM::VelikoM(Tablica& t, const std::vector<Razlomak>& z, bool maks, int brVj)
    : tablica(t), kZ(z), maksimizacija(maks), brVjestackih(brVj){}

bool VelikoM::rijesi(){
    std::vector<Razlomak> kM(tablica.brKolona());
    int prva = tablica.brKolona() - brVjestackih; //prva vjestacka kolona
    for(int j=prva; j<tablica.brKolona(); j++) kM[j] = maksimizacija ? -1 : 1;
    tablica.postaviCilj(kZ, "Z", kM);

    std::cout<<"\n========== Metoda velikog M ==========\n\n"
             <<(maksimizacija ? "maxZ = " : "minZ = ");
    ispisiIzraz(kZ);
    for(int j=prva; j<tablica.brKolona(); j++)
        std::cout<<(maksimizacija ? " - M" : " + M")<<tablica.naziv(j);
    std::cout<<"\n\nTablica prije ciscenja funkcije cilja:\n\n";
    tablica.ispisi();

    tablica.ocistiCilj();

    return Simplex(tablica, maksimizacija, brVjestackih).rijesi("Tablica nakon ciscenja funkcije cilja:");
}
