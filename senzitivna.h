#ifndef SENZITIVNA_H
#define SENZITIVNA_H

#include <string>
#include <vector>
#include "lpmodel.h"
#include "matrica.h"
#include "rjesavac.h"
#include "table.h"

// Senzitivna analiza rijesenog problema, u matricnom obliku:
//   x_B = B^-1*b >= 0                        uslov dopustivosti
//   C_N - C_B*B^-1*N <= 0 (max), >= 0 (min)  uslov optimalnosti
// Svaka promjena krece od polaznog problema i njegove optimalne baze.
class SenzitivnaAnaliza{

    // Sve sto se racuna za istu bazu, a zavisi od podataka modela
    struct Stanje{
        LpModel model;
        Matrica A; //standardni oblik bez vjestackih varijabli
        Vektor b, c; //c je za sve varijable, dopunske imaju 0
        Matrica B, Binv, N, BinvN;
        Vektor cB, cN, xB, uslov; //uslov = C_N - C_B*B^-1*N
        Razlomak Z;
        bool imaInverznu = false;
    };

    bool maks; //true - max, false - min
    int brX; //broj originalnih varijabli
    int brKolona; //originalne i dopunske, bez vjestackih
    int brOgranicenja; //u modelu; redova moze biti vise jer jednacina moze dati dva
    std::vector<RedOblika> redovi;
    std::vector<int> baza; //vjestacka iz reda i ima indeks brKolona + i
    std::vector<int> nebazne; //bez vjestackih
    std::vector<std::string> nazivi; //za sve kolone, i vjestacke
    bool dopunskeU;
    Stanje polazno;

    Stanje izracunaj(const LpModel&) const;
    void odrediNebazne();
    void pripremiOblik(Stanje&) const; //A, b i c iz modela
    Matrica izdvojiKolone(const Matrica&, const std::vector<int>& kolone) const;
    void dopuniBazu(const LpModel&); //vjestacke za zavisne redove koje je dvofazna uklonila
    void izbaciVjestacke(); //ostale u bazi sa vrijednoscu 0 (veliko M)

    bool jeVjestacka(int varijabla) const { return varijabla >= brKolona; }
    bool imaVjestackih() const;
    bool dopustivo(const Stanje&) const;
    bool optimalno(const Stanje&) const;
    std::vector<std::string> imena(const std::vector<int>& varijable) const;
    struct Redovi{
        Matrica a;
        Vektor b;
        std::vector<int> baza;
    };
    Redovi redoviTablice(const Stanje&) const; //B^-1*A i B^-1*b
    Tablica napraviTablicu(const Stanje&) const; //posljednja tablica za zadane podatke

    //koliko se bazna varijabla u redu mijenja kad se svaki originalni b poveca za 1
    Vektor uticajB(int red) const;
    //dozvoljene vrijednosti jedne promjene d
    struct Interval{
        bool imaDonju = false, imaGornju = false;
        Razlomak donja, gornja;
        void ogranici(const Razlomak& a, const Razlomak& k); //a*d >= k
        std::string tekst(const std::string& ime, const Razlomak& pomak = 0) const;
    };
    //promjena samo jednog b: granice u kojima baza ostaje dopustiva
    Interval intervalB(int ogranicenje, bool ispis) const;
    Vektor cijeneUSjeni() const; //po originalnim ogranicenjima

    void ispisiMatrice() const;
    void ispisiDopustivost(const Stanje&) const;
    void ispisiOptimalnost(const Stanje&) const;
    void nastavi(Stanje&) const; //bira kako se od posljednje tablice dolazi do novog rjesenja

    void promijeniCilj() const;
    void promijeniDesnuStranu() const;
    void promijeniOgranicenja() const;
    void dodajUslov() const;
    void intervaliCilja() const;
    void intervaliDesneStrane() const;
    void ispisiCijeneUSjeni() const;

public:
    SenzitivnaAnaliza(const LpModel&, const Rezultat&); //rezultat mora biti optimalan
    void pokreni(); //meni, do povratka u glavni meni
};

#endif // SENZITIVNA_H
