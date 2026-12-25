
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include "lpmodel.h"
#include "table.h"
#include "simplex.h"
#include "standardni_oblik.h"
#include "unos.h"
#include "primjeri.h"

static void rijesi(LpModel& lp){
    StandardniOblik oblik = napraviStandardniOblik(lp);
    oblik.ispisi(lp);
    Tablica tablica(lp.get_kZ(), oblik.matrica, oblik.b, oblik.baza);

    if(oblik.vjestacke.empty()){
        Simplex(tablica, lp.get_tipZx()).rijesi();
    }
    else{
        std::cout << "\nPocetna tablica:\n\n";
        tablica.ispisi();
        std::cout << "\nU bazi su vjestacke varijable, pa obicni simplex nije dovoljan.\n"
                  << "Dvofazna metoda i metoda velikog M jos nisu uradjene.\n";
    }
}

// Rucni unos, ponavlja se dok korisnik ne potvrdi da je model ispravan
static void rijesiRucniUnos(){
    while(true){
        LpModel lp = rucniUnos();
        std::cout << "\nUneseni model:\n";
        lp.ispisiModel();

        std::string odgovor = procitajRed("\nDa li je model ispravno unesen? (d/n): ");
        while(odgovor != "d" && odgovor != "D" && odgovor != "n" && odgovor != "N")
            odgovor = procitajRed("Unesite d ili n: ");

        if(odgovor == "d" || odgovor == "D"){
            rijesi(lp);
            return;
        }
        std::cout << "\nUnesite model ponovo.\n";
    }
}

int main()
{
    std::vector<Primjer> primjeri = gotoviPrimjeri();
    int brPrimjera = primjeri.size();

    try{
        while(true){
            std::cout << "\n========== LPSolver ==========\n";
            std::cout << "  1. Rucni unos\n";
            for(int i = 0; i < brPrimjera; i++)
                std::cout << "  " << i + 2 << ". " << primjeri[i].naziv << "\n";
            std::cout << "  0. Izlaz\n";

            int izbor = procitajCijeli("Izbor: ", 0, brPrimjera + 1);
            if(izbor == 0) break;

            //greska u jednom zadatku ne gasi program, nego se vraca na meni
            try{
                std::cout << std::endl;
                if(izbor == 1) rijesiRucniUnos();
                else{
                    LpModel& lp = primjeri[izbor - 2].model;
                    lp.ispisiModel();
                    rijesi(lp);
                }
            }
            catch(const std::exception& e){
                std::cout << "\nGreska: " << e.what() << std::endl;
            }
        }
    }
    catch(const KrajUnosa&){
        std::cout << std::endl;
    }

    return 0;
}
