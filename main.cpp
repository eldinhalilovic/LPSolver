
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include "lpmodel.h"
#include "table.h"
#include "simplex.h"
#include "standardni_oblik.h"
#include "dvofazna.h"
#include "unos.h"
#include "primjeri.h"

// Za modele sa vjestackim varijablama korisnik bira metodu.
// Veliko M jos nije uradjeno, pa se nakon tog izbora pita ponovo.
static void izaberiMetodu(){
    std::cout << "\nOvaj zadatak ne moze se rijesiti obicnim simplexom jer ima vjestacke varijable.\n"
              << "Potrebna je dvofazna metoda ili metoda velikog M:\n"
              << "  1. Uradi dvofaznom metodom\n"
              << "  2. Uradi metodom velikog M\n";

    while(procitajCijeli("Izbor: ", 1, 2) == 2)
        std::cout << "Metoda velikog M jos nije uradjena. Za sada izaberite 1.\n";
}

static void rijesi(LpModel& lp){
    StandardniOblik oblik = napraviStandardniOblik(lp);
    oblik.ispisi(lp);
    Tablica tablica(lp.get_kZ(), oblik.matrica, oblik.b, oblik.baza, oblik.nazivi());

    //bez vjestackih varijabli pocetna baza je dopustiva i dovoljan je obicni simplex
    if(oblik.vjestacke.empty())
        Simplex(tablica, lp.get_tipZx()).rijesi();
    else{
        izaberiMetodu(); //za sada se vraca samo kada je izabrana dvofazna
        DvofaznaMetoda(tablica, lp.get_kZ(), lp.get_tipZx(), oblik.vjestacke.size()).rijesi();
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
