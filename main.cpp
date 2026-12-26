
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include "lpmodel.h"
#include "dual.h"
#include "rjesavac.h"
#include "senzitivna.h"
#include "unos.h"
#include "primjeri.h"

// Rjesava problem, a zatim nudi promjene i intervale
static void uradiSenzitivnu(LpModel& lp){
    Rezultat rezultat = rijesi(lp);
    if(!rezultat.optimalno){
        std::cout << "\nProblem nema optimalno rjesenje, pa se senzitivna analiza ne radi.\n";
        return;
    }
    SenzitivnaAnaliza(lp, rezultat).pokreni();
}

// Sta se radi sa modelom: metoda iz rjesavac.h, pisanje duala ili senzitivna analiza
static void uradi(LpModel& lp, int metoda){
    if(metoda == DUAL) Dual(lp).ispisi();
    else if(metoda == SENZITIVNA) uradiSenzitivnu(lp);
    else rijesi(lp, metoda);
}

// Rucni unos, ponavlja se dok korisnik ne potvrdi da je model ispravan
static void rijesiRucniUnos(int metoda){
    bool zaDual = metoda == DUAL;
    if(zaDual) std::cout << "Napisi dual: upisite primalni problem.\n\n";
    if(metoda == SENZITIVNA) std::cout << "Senzitivna analiza: upisite polazni problem.\n\n";

    while(true){
        LpModel lp = rucniUnos(zaDual);
        std::cout << "\nUneseni model:\n";
        lp.ispisiModel();

        std::string odgovor = procitajRed("\nDa li je model ispravno unesen? (d/n): ");
        while(odgovor != "d" && odgovor != "D" && odgovor != "n" && odgovor != "N")
            odgovor = procitajRed("Unesite d ili n: ");

        if(odgovor == "d" || odgovor == "D"){
            uradi(lp, metoda);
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
            std::cout << "  3. Senzitivna analiza\n";
            for(int i = 0; i < brPrimjera; i++)
                std::cout << "  " << i + 4 << ". " << primjeri[i].naziv << "\n";
            std::cout << "  0. Izlaz\n";

            int izbor = procitajCijeli("Izbor: ", 0, brPrimjera + 3);
            if(izbor == 0) break;

            //greska u jednom zadatku ne gasi program, nego se vraca na meni
            try{
                std::cout << std::endl;
                if(izbor == 1) rijesiRucniUnos(PITAJ);
                else if(izbor == 2) rijesiRucniUnos(DUAL);
                else if(izbor == 3) rijesiRucniUnos(SENZITIVNA);
                else{
                    Primjer& primjer = primjeri[izbor - 4];
                    primjer.model.ispisiModel();
                    uradi(primjer.model, primjer.metoda);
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
