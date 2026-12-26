#include<iostream>
#include "lpmodel.h"
#include <stdexcept>
#include <sstream>
#include <algorithm>
void LpModel::seter_tipZx(const std::string& tip){
    if(tip == "max"){
        tipZx = true;
    }
    else if(tip == "min"){
        tipZx = false;
    }
    else throw std::invalid_argument("\nNepravilan unos. Unesite max za maksimizaciju, min za minimizaciju!\n");
}



void LpModel::seter_koefZx(const std::vector<Razlomak>& koef){
    koefZx = koef;
}
void LpModel::seter_koefAij(const std::vector<std::vector<Razlomak>>& koef){
    koefAij = koef;
}
void LpModel::seter_koefB(const std::vector<Razlomak>& koef){
    koefB = koef;
}

void LpModel::seter_tipOgr(const std::vector<int>& ogr){
    tipOgr = ogr;
}

// Pravi npr. "5x1 - 2x3". Nule se preskacu, a prvi clan nema "+".
std::string tekstIzraza(const std::vector<Razlomak>& koef, const std::vector<std::string>& nazivi){
    std::ostringstream tekst;
    bool prvi = true;
    int n = koef.size();
    for(int i=0; i<n; i++){
        if(koef[i] == 0) continue;

        if(koef[i] < 0) tekst<<(prvi ? "- " : " - ");
        else tekst<<(prvi ? "" : " + ");

        Razlomak iznos = koef[i] < 0 ? -koef[i] : koef[i];
        if(iznos != 1) tekst<<iznos; //umjesto 1x3 ispisuje se samo x3

        if(nazivi.empty()) tekst<<"x"<<i+1;
        else tekst<<nazivi[i];
        prvi = false;
    }
    if(prvi) tekst<<"0";
    return tekst.str();
}

void ispisiIzraz(const std::vector<Razlomak>& koef, const std::vector<std::string>& nazivi){
    std::cout<<tekstIzraza(koef, nazivi);
}

std::string tekstListe(const std::vector<int>& brojevi, const std::string& slovo){
    std::string tekst;
    for(int broj : brojevi){
        if(!tekst.empty()) tekst += ", ";
        tekst += slovo + std::to_string(broj);
    }
    return tekst;
}

std::string tekstRazlomka(const Razlomak& r){
    std::ostringstream tekst;
    tekst<<r;
    return tekst.str();
}

void ispisiSaOpisima(const std::vector<RedSaOpisom>& redovi){
    std::size_t sirina = 0;
    for(const RedSaOpisom& red : redovi)
        if(red.izraz.size() > sirina) sirina = red.izraz.size();

    for(const RedSaOpisom& red : redovi)
        std::cout<<red.izraz<<std::string(sirina - red.izraz.size() + 4, ' ')
                 <<"("<<red.opis<<")\n";
}

void LpModel::seter_neogranicene(const std::vector<int>& brojevi){
    neogranicene = brojevi;
}

bool LpModel::jeNeogranicena(int j) const{
    return std::find(neogranicene.begin(), neogranicene.end(), j+1) != neogranicene.end();
}

bool LpModel::imaNeogranicenih() const{
    return !neogranicene.empty();
}

void LpModel::ispisiZ(){
    if(tipZx) std::cout<<"maxZ = ";
    else std::cout<<"minZ = ";
    ispisiIzraz(koefZx);
    std::cout<<std::endl;

}

void LpModel::ispisiOgranicenja(){
    int m = koefAij.size(); //broj ogranicenja
    for(int i=0; i<m; i++){
        std::cout<<"  ";
        ispisiIzraz(koefAij[i]);

        if(tipOgr[i] == -1) std::cout<<" <= ";
        else if(tipOgr[i] == 0) std::cout<<" = ";
        else std::cout<<" >= ";

        std::cout<<koefB[i]<<std::endl;
    }
    int n = koefZx.size(); //broj varijabli
    if(!imaNeogranicenih()){
        std::cout<<"xi >= 0, i = ";
        for(int i=0; i<n; i++){
            if(i != n-1) std::cout<<i+1<<", ";
            else std::cout<<i+1<<"."<<std::endl;
        }
        return;
    }

    std::vector<int> nenegativne, slobodne;
    for(int i=0; i<n; i++)
        (jeNeogranicena(i) ? slobodne : nenegativne).push_back(i+1);

    if(!nenegativne.empty()) std::cout<<tekstListe(nenegativne, "x")<<" >= 0."<<std::endl;
    std::cout<<tekstListe(slobodne, "x")
             <<(slobodne.size() == 1 ? " neogranicena" : " neogranicene")<<" po znaku."<<std::endl;
}

void LpModel::provjeriDimenzije() const{
    if(koefZx.empty() || koefAij.empty())
        throw std::invalid_argument("Model mora imati barem jednu varijablu i jedno ogranicenje!");

    if(koefB.size() != koefAij.size() || tipOgr.size() != koefAij.size())
        throw std::invalid_argument("Broj slobodnih clanova i tipova ogranicenja mora biti jednak broju ogranicenja!");

    int m = koefAij.size();
    for(int i=0; i<m; i++){
        if(koefAij[i].size() != koefZx.size())
            throw std::invalid_argument("Svako ogranicenje mora imati onoliko koeficijenata koliko ima varijabli!");
    }
}
bool LpModel::get_tipZx() const{
    return tipZx;
}
std::vector<Razlomak> LpModel::get_kZ() const{
    return koefZx;

}
std::vector<std::vector<Razlomak>> LpModel::get_kAij() const{
    return koefAij;
}
std::vector<Razlomak> LpModel::get_kB() const{
    return koefB;
}
std::vector<int> LpModel::get_tipOgr() const{
    return tipOgr;
}





void LpModel::ispisiModel(){
    provjeriDimenzije();
    ispisiZ();
    ispisiOgranicenja();
}
