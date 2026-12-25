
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
#include "unos.h"
#include "primjeri.h"

// Za modele sa vjestackim varijablama korisnik bira metodu: 1 - dvofazna, 2 - veliko M
static int izaberiMetodu(){
    std::cout << "\nOvaj zadatak ne moze se rijesiti obicnim simplexom jer ima vjestacke varijable.\n"
              << "Potrebna je dvofazna metoda ili metoda velikog M:\n"
              << "  1. Uradi dvofaznom metodom\n"
              << "  2. Uradi metodom velikog M\n";

    return procitajCijeli("Izbor: ", 1, 2);
}

//metoda: 1 - dvofazna, 2 - veliko M, 0 - pita se korisnik
static void rijesi(LpModel& lp, int zadanaMetoda = 0){
    StandardniOblik oblik = napraviStandardniOblik(lp);

    //bez vjestackih varijabli pocetna baza je dopustiva i dovoljan je obicni simplex
    int metoda = 0;
    if(!oblik.vjestacke.empty())
        metoda = zadanaMetoda != 0 ? zadanaMetoda : izaberiMetodu();
    bool vjestackeY = metoda != 2; //kod velikog M vjestacke se zovu x

    oblik.ispisi(lp, vjestackeY);
    Tablica tablica(lp.get_kZ(), oblik.matrica, oblik.b, oblik.baza, oblik.nazivi(vjestackeY));

    int brVjestackih = oblik.vjestacke.size();
    if(metoda == 0)
        Simplex(tablica, lp.get_tipZx()).rijesi();
    else if(metoda == 1)
        DvofaznaMetoda(tablica, lp.get_kZ(), lp.get_tipZx(), brVjestackih).rijesi();
    else
        VelikoM(tablica, lp.get_kZ(), lp.get_tipZx(), brVjestackih).rijesi();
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
                    Primjer& primjer = primjeri[izbor - 2];
                    primjer.model.ispisiModel();
                    rijesi(primjer.model, primjer.metoda);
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
