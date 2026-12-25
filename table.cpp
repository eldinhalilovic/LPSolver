#include <iostream>
#include <algorithm>
#include <sstream>
#include <string>
#include "table.h"


Tablica::Tablica(const std::vector<Razlomak>& kZ,
                 const std::vector<std::vector<Razlomak>>& matrica,
                 const std::vector<Razlomak>& slobodni,
                 const std::vector<int>& pocetnaBaza) : baza(pocetnaBaza){
    int kolona = matrica[0].size();

    //red Z: nule za sve dodane varijable i b = 0
    std::vector<Razlomak> redZ = kZ;
    redZ.resize(kolona + 1);
    tablica.push_back(redZ);

    int m = matrica.size();
    for(int i=0; i<m; i++){
        std::vector<Razlomak> red = matrica[i];
        red.push_back(slobodni[i]);
        tablica.push_back(red);
    }
}

int Tablica::brKolona() const{ return tablica[0].size() - 1; }
int Tablica::brOgranicenja() const{ return tablica.size() - 1; }
const Razlomak& Tablica::element(int red, int kolona) const{ return tablica[red][kolona]; }
const Razlomak& Tablica::b(int red) const{ return tablica[red].back(); }
int Tablica::baznaVarijabla(int red) const{ return baza[red-1]; }
bool Tablica::uBazi(int kolona) const{ return std::find(baza.begin(), baza.end(), kolona) != baza.end(); }

void Tablica::pivotiraj(int red, int kolona){
    //pivot red se dijeli pivot elementom
    Razlomak pivot = tablica[red][kolona];
    for(auto& element : tablica[red]) element /= pivot;

    //u ostalim redovima (i redu Z) pivot kolona postaje nula
    for(int i=0; i<=brOgranicenja(); i++){
        if(i == red) continue;
        Razlomak faktor = tablica[i][kolona];
        for(int j=0; j<=brKolona(); j++) //ukljucujuci i b
            tablica[i][j] -= faktor * tablica[red][j];
    }

    baza[red-1] = kolona;
}


//Razlomak pretvara u tekst, da se moze izmjeriti sirina
static std::string uTekst(const Razlomak& r){
    std::ostringstream out;
    out<<r;
    return out.str();
}

//Tekst centriran u polje zadane sirine
static std::string centriraj(const std::string& s, std::size_t sirina){
    std::size_t lijevo = (sirina - s.size()) / 2;
    return std::string(lijevo, ' ') + s + std::string(sirina - s.size() - lijevo, ' ');
}

void Tablica::ispisi(int pivotRed, int pivotKolona) const {

    int br_kolona = brKolona(); //bez kolona Z i b

    //sirina kolone prema najduzem tekstu u tablici
    std::size_t sirina = uTekst(br_kolona).size() + 1; //npr. "x5"
    for(const auto& red : tablica)
        for(const auto& element : red)
            sirina = std::max(sirina, uTekst(element).size());
    sirina += 2; //razmak sa svake strane, ili zagrade oko pivota

    //lijevo od tablice stoji oznaka bazne varijable
    std::size_t sirinaBaze = uTekst(br_kolona).size() + 3;
    std::string praznaBaza(sirinaBaze, ' ');

    //vodoravna linija
    std::string linija = praznaBaza + std::string(sirina, '-') + "++";
    for(int j=0; j<br_kolona; j++){
        linija += std::string(sirina, '-');
        if(j != br_kolona-1) linija += "+";
    }
    linija += "++" + std::string(sirina, '-');

    //zaglavlje
    std::cout<<praznaBaza<<centriraj("Z", sirina)<<"||";
    for(int j=0; j<br_kolona; j++){
        std::cout<<centriraj("x" + uTekst(j+1), sirina);
        if(j != br_kolona-1) std::cout<<"|";
    }
    std::cout<<"||"<<centriraj("b", sirina)<<std::endl;
    std::cout<<linija<<std::endl;

    //redovi: prvo red Z, zatim ogranicenja
    for(int i = 0; i <= brOgranicenja(); i++) {

        std::string oznaka = praznaBaza;
        if(i > 0) oznaka = centriraj("x" + uTekst(baza[i-1] + 1), sirinaBaze);

        std::cout<<oznaka<<centriraj(i == 0 ? "-1" : "0", sirina)<<"||";
        for(int j=0; j<br_kolona; j++){
            std::string celija = uTekst(tablica[i][j]);
            if(i == pivotRed && j == pivotKolona) celija = "[" + celija + "]";
            std::cout<<centriraj(celija, sirina);
            if(j != br_kolona-1) std::cout<<"|";
        }
        std::cout<<"||"<<centriraj(uTekst(tablica[i].back()), sirina)<<std::endl;
        std::cout<<linija<<std::endl;
    }
}
