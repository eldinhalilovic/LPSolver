#include<iostream>
#include "lpmodel.h"
#include <stdexcept>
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

// Ispisuje npr. "5x1 - 2x3". Nule se preskacu, a prvi ispisani clan nema "+".
void ispisiIzraz(const std::vector<Razlomak>& koef, const std::vector<std::string>& nazivi){
    bool prvi = true;
    int n = koef.size();
    for(int i=0; i<n; i++){
        if(koef[i] == 0) continue;

        if(koef[i] < 0) std::cout<<(prvi ? "- " : " - ");
        else std::cout<<(prvi ? "" : " + ");

        Razlomak iznos = koef[i] < 0 ? -koef[i] : koef[i];
        if(iznos != 1) std::cout<<iznos; //umjesto 1x3 ispisuje se samo x3

        if(nazivi.empty()) std::cout<<"x"<<i+1;
        else std::cout<<nazivi[i];
        prvi = false;
    }
    if(prvi) std::cout<<"0";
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
    std::cout<<"xi >= 0, i = ";
    for(int i=0; i<n; i++){
        if(i != n-1) std::cout<<i+1<<", ";
        else std::cout<<i+1<<"."<<std::endl;
    }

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
std::vector<Razlomak> LpModel::get_kZ(){
    return koefZx;

}
std::vector<std::vector<Razlomak>> LpModel::get_kAij(){
    return koefAij;
}
std::vector<Razlomak> LpModel::get_kB(){
    return koefB;
}
std::vector<int> LpModel::get_tipOgr(){
    return tipOgr;
}





void LpModel::ispisiModel(){
    provjeriDimenzije();
    ispisiZ();
    ispisiOgranicenja();
}
