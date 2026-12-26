
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include "lpmodel.h"
#include "table.h"
#include "simplex.h"
#include "standardni_oblik.h"
#include "dvofazna.h"
#include "velikom.h"
#include "dual.h"
#include "dualni.h"
#include "unos.h"
#include "primjeri.h"

//metode; DUAL nije nacin rjesavanja nego oznaka primjera za pisanje duala
enum Metoda{ PITAJ = 0, DVOFAZNA = 1, VELIKO_M = 2, DUAL = 3, DUALNI_SIMPLEX = 4 };

// Za modele sa vjestackim varijablama korisnik bira metodu
//dualni: da li se moze primijeniti i dualni simplex
static int izaberiMetodu(bool dualni){
    if(dualni){
        std::cout << "  1. Uradi dualnim simplexom\n"
                  << "  2. Uradi dvofaznom metodom\n"
                  << "  3. Uradi metodom velikog M\n";

        int izbor = procitajCijeli("Izbor: ", 1, 3);
        return izbor == 1 ? DUALNI_SIMPLEX : izbor == 2 ? DVOFAZNA : VELIKO_M;
    }

    std::cout << "\nOvaj zadatak ne moze se rijesiti obicnim simplexom jer ima vjestacke varijable.\n"
              << "Potrebna je dvofazna metoda ili metoda velikog M:\n"
              << "  1. Uradi dvofaznom metodom\n"
              << "  2. Uradi metodom velikog M\n";

    return procitajCijeli("Izbor: ", 1, 2);
}

static void rijesiObicnimSimplexom(SvedeniModel& sveden){
    if(sveden.promijenjen) ispisiSvodjenje(sveden);
    if(ciljOptimalan(sveden.model))
        std::cout << "\nFunkcija cilja je optimalna i svi bi >= 0, pa je pocetna tablica rjesenje.\n";

    StandardniOblik oblik = napraviStandardniOblik(sveden.model);
    oblik.ispisi(sveden.model, true);
    Tablica tablica(sveden.model.get_kZ(), oblik.matrica, oblik.b, oblik.baza, oblik.nazivi(true));
    Simplex(tablica, sveden.model.get_tipZx()).rijesi();
}

static void rijesiDualnimSimplexom(SvedeniModel& sveden){
    ispisiSvodjenje(sveden);

    StandardniOblik oblik = napraviDualniOblik(sveden.model);
    oblik.ispisi(sveden.model, true);
    Tablica tablica(sveden.model.get_kZ(), oblik.matrica, oblik.b, oblik.baza, oblik.nazivi(true));
    DualniSimplex(tablica, sveden.model.get_tipZx()).rijesi();
}

// Bira metodu prema redu Z i slobodnim clanovima kad su sva ogranicenja <=:
//  svi b >= 0                -> obicni simplex
//  red Z optimalan, neki b<0 -> dualni simplex (ili dvofazna / veliko M)
//  inace                     -> dvofazna ili veliko M
static void rijesi(LpModel& lp, int zadanaMetoda = PITAJ){
    StandardniOblik oblik = napraviStandardniOblik(lp);
    SvedeniModel sveden = svediNaManjeJednako(lp);
    bool negativanB = imaNegativanB(sveden.model);

    if(!negativanB && zadanaMetoda == PITAJ){
        rijesiObicnimSimplexom(sveden);
        return;
    }

    bool dualni = negativanB && ciljOptimalan(lp);
    if(dualni)
        std::cout << "\nFunkcija cilja je optimalna i barem jedno bi < 0 (kad se ogranicenja svedu na <=),\n"
                  << "pa se moze primijeniti dualni simplex.\n";

    int metoda = zadanaMetoda != PITAJ ? zadanaMetoda : izaberiMetodu(dualni);

    if(metoda == DUALNI_SIMPLEX){
        if(!dualni) throw std::invalid_argument("Zadatak ne ispunjava uslove za dualni simplex!");
        rijesiDualnimSimplexom(sveden);
        return;
    }

    bool vjestackeY = metoda != VELIKO_M; //kod velikog M vjestacke se zovu x
    oblik.ispisi(lp, vjestackeY);
    Tablica tablica(lp.get_kZ(), oblik.matrica, oblik.b, oblik.baza, oblik.nazivi(vjestackeY));

    int brVjestackih = oblik.vjestacke.size();
    if(metoda == DVOFAZNA)
        DvofaznaMetoda(tablica, lp.get_kZ(), lp.get_tipZx(), brVjestackih).rijesi();
    else
        VelikoM(tablica, lp.get_kZ(), lp.get_tipZx(), brVjestackih).rijesi();
}

// Rucni unos, ponavlja se dok korisnik ne potvrdi da je model ispravan
//zaDual: umjesto rjesavanja ispisuje se dual unesenog primala
static void rijesiRucniUnos(bool zaDual){
    if(zaDual) std::cout << "Napisi dual: upisite primalni problem.\n\n";

    while(true){
        LpModel lp = rucniUnos(zaDual);
        std::cout << "\nUneseni model:\n";
        lp.ispisiModel();

        std::string odgovor = procitajRed("\nDa li je model ispravno unesen? (d/n): ");
        while(odgovor != "d" && odgovor != "D" && odgovor != "n" && odgovor != "N")
            odgovor = procitajRed("Unesite d ili n: ");

        if(odgovor == "d" || odgovor == "D"){
            if(zaDual) Dual(lp).ispisi();
            else rijesi(lp);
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
            std::cout << "  2. Napisi dual\n";
            for(int i = 0; i < brPrimjera; i++)
                std::cout << "  " << i + 3 << ". " << primjeri[i].naziv << "\n";
            std::cout << "  0. Izlaz\n";

            int izbor = procitajCijeli("Izbor: ", 0, brPrimjera + 2);
            if(izbor == 0) break;

            //greska u jednom zadatku ne gasi program, nego se vraca na meni
            try{
                std::cout << std::endl;
                if(izbor <= 2) rijesiRucniUnos(izbor == 2);
                else{
                    Primjer& primjer = primjeri[izbor - 3];
                    primjer.model.ispisiModel();
                    if(primjer.metoda == DUAL) Dual(primjer.model).ispisi();
                    else rijesi(primjer.model, primjer.metoda);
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
