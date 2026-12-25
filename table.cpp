#include <iostream>
#include <algorithm>
#include <sstream>
#include <string>
#include "table.h"


Tablica::Tablica(const std::vector<Razlomak>& kZ,
                 const std::vector<std::vector<Razlomak>>& matrica,
                 const std::vector<Razlomak>& slobodni,
                 const std::vector<int>& pocetnaBaza,
                 const std::vector<std::string>& naziviKolona) : baza(pocetnaBaza), nazivi(naziviKolona){
    int kolona = matrica[0].size();
    for(int j=nazivi.size(); j<kolona; j++) nazivi.push_back("x" + std::to_string(j+1));

    //red Z: nule za sve dodane varijable i b = 0
    std::vector<Razlomak> redZ = kZ;
    redZ.resize(kolona + 1);
    tablica.push_back(redZ);
    redM.resize(kolona + 1);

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

const std::string& Tablica::naziv(int kolona) const{ return nazivi[kolona]; }
const std::string& Tablica::nazivCilja() const{ return cilj; }

const Razlomak& Tablica::elementM(int kolona) const{ return redM[kolona]; }

void Tablica::postaviCilj(const std::vector<Razlomak>& koef, const std::string& ime,
                          const std::vector<Razlomak>& koefM){
    int sirina = tablica[0].size(); //zajedno sa b
    tablica[0] = koef;
    tablica[0].resize(sirina);
    redM = koefM;
    redM.resize(sirina);
    cilj = ime;
}

void Tablica::ocistiCilj(){
    for(int i=1; i<=brOgranicenja(); i++){
        Razlomak faktor = tablica[0][baza[i-1]];
        Razlomak faktorM = redM[baza[i-1]];
        for(int j=0; j<=brKolona(); j++){ //ukljucujuci i b
            tablica[0][j] -= faktor * tablica[i][j];
            redM[j] -= faktorM * tablica[i][j];
        }
    }
}

void Tablica::ukloniKolonu(int kolona){
    for(auto& red : tablica) red.erase(red.begin() + kolona);
    redM.erase(redM.begin() + kolona);
    nazivi.erase(nazivi.begin() + kolona);
    for(int& varijabla : baza)
        if(varijabla > kolona) varijabla--; //kolone desno su se pomjerile
}

void Tablica::ukloniRed(int red){
    tablica.erase(tablica.begin() + red);
    baza.erase(baza.begin() + red - 1);
}

void Tablica::pivotiraj(int red, int kolona){
    //pivot red se dijeli pivot elementom
    Razlomak pivot = tablica[red][kolona];
    for(auto& element : tablica[red]) element /= pivot;

    //u ostalim redovima (i redu Z) pivot kolona postaje nula
    Razlomak faktorM = redM[kolona];
    for(int j=0; j<=brKolona(); j++) redM[j] -= faktorM * tablica[red][j];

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

//Clan uz M: "M", "-2M", "M/2", "-3M/2"
static std::string clanM(const Razlomak& k){
    std::string tekst;
    if(k.brojnik() == -1) tekst = "-";
    else if(k.brojnik() != 1) tekst = std::to_string(k.brojnik());
    tekst += "M";
    if(k.nazivnik() != 1) tekst += "/" + std::to_string(k.nazivnik());
    return tekst;
}

//Izraz c + m*M: prvo pozitivan clan, a kada su istog predznaka prvo clan uz M
static std::string uTekstSaM(const Razlomak& c, const Razlomak& m){
    if(m == 0) return uTekst(c);
    if(c == 0) return clanM(m);

    if(m < 0 && c > 0) return uTekst(c) + clanM(m); //npr. 40-2M
    return clanM(m) + (c > 0 ? "+" : "") + uTekst(c); //npr. M-15, -10M-1200
}

std::string Tablica::tekstCilja(int kolona) const{
    return uTekstSaM(tablica[0][kolona], redM[kolona]);
}

//Tekst centriran u polje zadane sirine
static std::string centriraj(const std::string& s, std::size_t sirina){
    std::size_t lijevo = (sirina - s.size()) / 2;
    return std::string(lijevo, ' ') + s + std::string(sirina - s.size() - lijevo, ' ');
}

void Tablica::ispisi(int pivotRed, int pivotKolona) const {

    int br_kolona = brKolona(); //bez kolona Z i b

    //sirina kolone prema najduzem tekstu u tablici
    std::size_t sirina = cilj.size();
    std::size_t sirinaNaziva = 0;
    for(const auto& ime : nazivi) sirinaNaziva = std::max(sirinaNaziva, ime.size());
    sirina = std::max(sirina, sirinaNaziva);
    for(const auto& red : tablica)
        for(const auto& element : red)
            sirina = std::max(sirina, uTekst(element).size());
    for(int j=0; j<=br_kolona; j++) //red cilja moze biti duzi zbog M
        sirina = std::max(sirina, tekstCilja(j).size());
    sirina += 2; //razmak sa svake strane, ili zagrade oko pivota

    //lijevo od tablice stoji oznaka bazne varijable
    std::size_t sirinaBaze = sirinaNaziva + 2;
    std::string praznaBaza(sirinaBaze, ' ');

    //vodoravna linija
    std::string linija = praznaBaza + std::string(sirina, '-') + "++";
    for(int j=0; j<br_kolona; j++){
        linija += std::string(sirina, '-');
        if(j != br_kolona-1) linija += "+";
    }
    linija += "++" + std::string(sirina, '-');

    //zaglavlje
    std::cout<<praznaBaza<<centriraj(cilj, sirina)<<"||";
    for(int j=0; j<br_kolona; j++){
        std::cout<<centriraj(nazivi[j], sirina);
        if(j != br_kolona-1) std::cout<<"|";
    }
    std::cout<<"||"<<centriraj("b", sirina)<<std::endl;
    std::cout<<linija<<std::endl;

    //redovi: prvo red Z, zatim ogranicenja
    for(int i = 0; i <= brOgranicenja(); i++) {

        std::string oznaka = praznaBaza;
        if(i > 0) oznaka = centriraj(nazivi[baza[i-1]], sirinaBaze);

        std::cout<<oznaka<<centriraj(i == 0 ? "-1" : "0", sirina)<<"||";
        for(int j=0; j<br_kolona; j++){
            std::string celija = i == 0 ? tekstCilja(j) : uTekst(tablica[i][j]);
            if(i == pivotRed && j == pivotKolona) celija = "[" + celija + "]";
            std::cout<<centriraj(celija, sirina);
            if(j != br_kolona-1) std::cout<<"|";
        }
        std::string desno = i == 0 ? tekstCilja(br_kolona) : uTekst(tablica[i].back());
        std::cout<<"||"<<centriraj(desno, sirina)<<std::endl;
        std::cout<<linija<<std::endl;
    }
}
