#include <iostream>
#include <stdexcept>
#include "rjesavac.h"
#include "table.h"
#include "simplex.h"
#include "standardni_oblik.h"
#include "dvofazna.h"
#include "velikom.h"
#include "dualni.h"
#include "unos.h"

static Rezultat napraviRezultat(bool optimalno, const Tablica& tablica, const StandardniOblik& oblik,
                                const std::vector<int>& izvor, const std::vector<int>& znak){
    Rezultat r;
    r.optimalno = optimalno;
    r.dopunskeU = oblik.brOriginalnihZaU != -1;
    if(!optimalno) return r;

    int m = oblik.b.size();
    int brOstalih = oblik.matrica[0].size() - oblik.vjestacke.size(); //vjestacke su zadnje kolone
    int brDodanih = oblik.dopunske.size() + oblik.viskovne.size();

    for(int i = 0; i < m; i++){
        int dopunska = 0;
        for(int j = brOstalih - brDodanih; j < brOstalih; j++)
            if(oblik.matrica[i][j] != 0) dopunska = oblik.matrica[i][j] > 0 ? 1 : -1;
        r.redovi.push_back({izvor[i], znak[i], dopunska});
    }

    for(int i = 1; i <= tablica.brOgranicenja(); i++){
        int varijabla = tablica.baznaVarijabla(i);
        if(varijabla >= brOstalih){ //vjestacka (veliko M): trazi se red u kojem je dodana
            int red = 0;
            while(oblik.baza[red] != varijabla) red++;
            varijabla = brOstalih + red;
        }
        r.baza.push_back(varijabla);
    }
    return r;
}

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

static Rezultat rijesiObicnimSimplexom(SvedeniModel& sveden){
    if(sveden.promijenjen) ispisiSvodjenje(sveden);
    if(ciljOptimalan(sveden.model))
        std::cout << "\nFunkcija cilja je optimalna i svi bi >= 0, pa je pocetna tablica rjesenje.\n";

    StandardniOblik oblik = napraviStandardniOblik(sveden.model);
    oblik.ispisi(sveden.model, true);
    Tablica tablica(sveden.model.get_kZ(), oblik.matrica, oblik.b, oblik.baza, oblik.nazivi(true));
    bool optimalno = Simplex(tablica, sveden.model.get_tipZx()).rijesi();
    return napraviRezultat(optimalno, tablica, oblik, sveden.izvor, sveden.znak);
}

static Rezultat rijesiDualnimSimplexom(SvedeniModel& sveden){
    ispisiSvodjenje(sveden);

    StandardniOblik oblik = napraviDualniOblik(sveden.model);
    oblik.ispisi(sveden.model, true);
    Tablica tablica(sveden.model.get_kZ(), oblik.matrica, oblik.b, oblik.baza, oblik.nazivi(true));
    bool optimalno = DualniSimplex(tablica, sveden.model.get_tipZx()).rijesi();
    return napraviRezultat(optimalno, tablica, oblik, sveden.izvor, sveden.znak);
}

// Bira metodu prema redu Z i slobodnim clanovima kad su sva ogranicenja <=:
//  svi b >= 0                -> obicni simplex
//  red Z optimalan, neki b<0 -> dualni simplex (ili dvofazna / veliko M)
//  inace                     -> dvofazna ili veliko M
Rezultat rijesi(LpModel& lp, int zadanaMetoda){
    StandardniOblik oblik = napraviStandardniOblik(lp);
    SvedeniModel sveden = svediNaManjeJednako(lp);
    bool negativanB = imaNegativanB(sveden.model);

    if(!negativanB && zadanaMetoda == PITAJ){
        return rijesiObicnimSimplexom(sveden);
    }

    bool dualni = negativanB && ciljOptimalan(lp);
    if(dualni)
        std::cout << "\nFunkcija cilja je optimalna i barem jedno bi < 0 (kad se ogranicenja svedu na <=),\n"
                  << "pa se moze primijeniti dualni simplex.\n";

    int metoda = zadanaMetoda != PITAJ ? zadanaMetoda : izaberiMetodu(dualni);

    if(metoda == DUALNI_SIMPLEX){
        if(!dualni) throw std::invalid_argument("Zadatak ne ispunjava uslove za dualni simplex!");
        return rijesiDualnimSimplexom(sveden);
    }

    bool vjestackeY = metoda != VELIKO_M; //kod velikog M vjestacke se zovu x
    oblik.ispisi(lp, vjestackeY);
    Tablica tablica(lp.get_kZ(), oblik.matrica, oblik.b, oblik.baza, oblik.nazivi(vjestackeY));

    int brVjestackih = oblik.vjestacke.size();
    bool optimalno;
    if(metoda == DVOFAZNA)
        optimalno = DvofaznaMetoda(tablica, lp.get_kZ(), lp.get_tipZx(), brVjestackih).rijesi();
    else
        optimalno = VelikoM(tablica, lp.get_kZ(), lp.get_tipZx(), brVjestackih).rijesi();

    int m = oblik.b.size();
    std::vector<int> izvor(m), znak(m, 1);
    for(int i = 0; i < m; i++) izvor[i] = i;
    for(int i : oblik.pomnozeni) znak[i] = -1;
    return napraviRezultat(optimalno, tablica, oblik, izvor, znak);
}
