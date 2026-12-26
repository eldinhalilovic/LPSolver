#include <iostream>
#include <sstream>
#include <vector>
#include "unos.h"

std::string procitajRed(const std::string& poruka){
    std::cout << poruka;

    std::string red;
    if(!std::getline(std::cin, red)) throw KrajUnosa();

    std::size_t pocetak = red.find_first_not_of(" \t\r");
    if(pocetak == std::string::npos) return "";
    std::size_t kraj = red.find_last_not_of(" \t\r");
    return red.substr(pocetak, kraj - pocetak + 1);
}

int procitajCijeli(const std::string& poruka, int najmanji, int najveci){
    while(true){
        std::istringstream tok(procitajRed(poruka));
        int broj;
        std::string visak;
        if(tok >> broj && !(tok >> visak) && broj >= najmanji && broj <= najveci) return broj;

        std::cout << "Nepravilan unos. Unesite cijeli broj od " << najmanji << " do " << najveci << ".\n";
    }
}

Razlomak procitajRazlomak(const std::string& poruka){
    while(true){
        std::istringstream tok(procitajRed(poruka));
        Razlomak broj;
        std::string visak;
        if(tok >> broj && !(tok >> visak)) return broj;

        std::cout << "Nepravilan unos. Primjeri ispravnog unosa: 5, -7/3, 2.5\n";
    }
}

Razlomak procitajRazlomak(const std::string& ime, const Razlomak& stara){
    while(true){
        std::string red = procitajRed(ime + " [" + tekstRazlomka(stara) + "]: ");
        if(red.empty()) return stara;

        std::istringstream tok(red);
        Razlomak broj;
        std::string visak;
        if(tok >> broj && !(tok >> visak)) return broj;

        std::cout << "Nepravilan unos. Primjeri ispravnog unosa: 5, -7/3, 2.5\n";
    }
}

int procitajVrstu(){
    std::string vrsta = procitajRed("Vrsta ogranicenja (<=, =, >=): ");
    while(vrsta != "<=" && vrsta != "=" && vrsta != ">=")
        vrsta = procitajRed("Nepravilan unos. Pokusajte opet (<=, =, >=): ");

    if(vrsta == "<=") return -1;
    return vrsta == "=" ? 0 : 1;
}

// Cita redne brojeve neogranicenih varijabli, npr. "2 4" ili "2, 4". Prazan red znaci nijedna.
static std::vector<int> procitajNeogranicene(int brVarijabli){
    while(true){
        std::string red = procitajRed("\nKoje varijable su neogranicene po znaku? (npr. 2 4, Enter ako nijedna): ");
        for(char& znak : red)
            if(znak == ',') znak = ' ';

        std::istringstream tok(red);
        std::vector<int> brojevi;
        int broj;
        bool ispravno = true;
        while(tok >> broj){
            if(broj < 1 || broj > brVarijabli) ispravno = false;
            brojevi.push_back(broj);
        }

        if(ispravno && tok.eof()) return brojevi;
        std::cout << "Nepravilan unos. Unesite brojeve varijabli od 1 do " << brVarijabli << ".\n";
    }
}

LpModel rucniUnos(bool zaDual){
    const int najvise = 20; //da tablica ostane citljiva
    LpModel lp;

    int brVarijabli = procitajCijeli("Unesite broj varijabli: ", 1, najvise);
    int brOgranicenja = procitajCijeli("Unesite broj ogranicenja: ", 1, najvise);

    // Tip funkcije cilja
    std::string tip = procitajRed("Unesite vrstu problema (max/min): ");
    while(tip != "max" && tip != "min")
        tip = procitajRed("Nepravilan unos. Unesite max ili min: ");
    lp.seter_tipZx(tip);

    // Unos koeficijenata funkcije cilja
    std::vector<Razlomak> koefZ(brVarijabli);
    std::cout << "\nUnesite koeficijente funkcije cilja:\n";
    for(int i = 0; i < brVarijabli; i++)
        koefZ[i] = procitajRazlomak("Koeficijent uz x" + std::to_string(i + 1) + ": ");
    lp.seter_koefZx(koefZ);

    // Unos ogranicenja: koeficijenti, vrsta i slobodni clan
    std::vector<std::vector<Razlomak>> koefOgr(brOgranicenja, std::vector<Razlomak>(brVarijabli));
    std::vector<int> vrstaOgr;
    std::vector<Razlomak> koefB;

    for(int i = 0; i < brOgranicenja; i++){
        std::cout << "\nOgranicenje " << i + 1 << ":\n";
        for(int j = 0; j < brVarijabli; j++)
            koefOgr[i][j] = procitajRazlomak("Koeficijent uz x" + std::to_string(j + 1) + ": ");

        vrstaOgr.push_back(procitajVrstu());
        koefB.push_back(procitajRazlomak("Slobodni clan: "));
    }

    lp.seter_koefAij(koefOgr);
    lp.seter_tipOgr(vrstaOgr);
    lp.seter_koefB(koefB);
    if(zaDual) lp.seter_neogranicene(procitajNeogranicene(brVarijabli));
    return lp;
}
