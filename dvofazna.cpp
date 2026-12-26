#include <iostream>
#include <string>
#include "dvofazna.h"
#include "simplex.h"

DvofaznaMetoda::DvofaznaMetoda(Tablica& t, const std::vector<Razlomak>& z, bool maks, int brVjestackih)
    : tablica(t), kZ(z), maksimizacija(maks), brX(t.brKolona() - brVjestackih){}

bool DvofaznaMetoda::rijesi(){
    if(!prvaFaza()) return false;
    izbaciVjestacke();
    return drugaFaza();
}

bool DvofaznaMetoda::prvaFaza(){
    //funkcija cilja W je zbir vjestackih varijabli i uvijek se minimizira
    std::vector<Razlomak> kW(tablica.brKolona());
    for(int j=brX; j<tablica.brKolona(); j++) kW[j] = 1;
    tablica.postaviCilj(kW, "W");

    std::cout<<"\n========== Prva faza ==========\n\nminW = ";
    for(int j=brX; j<tablica.brKolona(); j++) std::cout<<(j > brX ? " + " : "")<<tablica.naziv(j);
    std::cout<<"\n\nTablica prije ciscenja funkcije cilja:\n\n";
    tablica.ispisi();

    tablica.ocistiCilj();

    //prva faza je uvijek min
    if(!Simplex(tablica, false).iteriraj("Tablica nakon ciscenja funkcije cilja:")) return false;

    Razlomak W = -tablica.b(0); //desno u redu W stoji -W
    std::cout<<"\nKraj prve faze: W = "<<W<<".\n";
    if(W != 0){
        std::cout<<"W nije 0, pa polazni problem nema dopustivih rjesenja.\n";
        return false;
    }
    std::cout<<"W = 0, pa idemo na drugu fazu.\n";
    return true;
}

void DvofaznaMetoda::izbaciVjestacke(){
    std::cout<<"\n========== Druga faza ==========\n\n";

    //1. kolone nebaznih vjestackih varijabli se uklanjaju (zdesna, da se indeksi ne pomjere)
    std::string uklonjene;
    for(int j=tablica.brKolona()-1; j>=brX; j--){
        if(tablica.uBazi(j)) continue;
        uklonjene = tablica.naziv(j) + (uklonjene.empty() ? "" : ", ") + uklonjene;
        tablica.ukloniKolonu(j);
    }
    if(!uklonjene.empty())
        std::cout<<"Uklanjamo kolone nebaznih vjestackih varijabli: "<<uklonjene<<".\n";

    //2. vjestacke koje su ostale u bazi (njihova vrijednost je 0, jer je W = 0)
    int red = 1;
    while(red <= tablica.brOgranicenja()){
        int vjestacka = tablica.baznaVarijabla(red);
        if(vjestacka < brX){ red++; continue; }

        std::string ime = tablica.naziv(vjestacka);

        //prvi slijeva element razlicit od nule, moze biti i negativan
        int kolona = 0;
        while(kolona < brX && tablica.element(red, kolona) == 0) kolona++;

        if(kolona == brX){
            std::cout<<"\nBazna vjestacka varijabla "<<ime<<" u svom redu ima samo nule, "
                     <<"pa uklanjamo taj red i kolonu "<<ime<<".\n";
            tablica.ukloniRed(red);
        }
        else{
            std::cout<<"\nVjestacka varijabla "<<ime<<" je ostala u bazi, izbacujemo je:\n\n";
            tablica.ispisi(red, kolona);
            std::cout<<"\nUlazi u bazu:   "<<tablica.naziv(kolona)<<"\n"
                     <<"Izlazi iz baze: "<<ime<<"\n"
                     <<"Pivot element:  "<<tablica.element(red, kolona)
                     <<"  (red "<<ime<<", kolona "<<tablica.naziv(kolona)<<")\n"
                     <<"Nakon pivotiranja uklanjamo kolonu "<<ime<<".\n";
            tablica.pivotiraj(red, kolona);
            red++;
        }
        tablica.ukloniKolonu(vjestacka);
    }

    std::cout<<"\nTablica bez vjestackih varijabli:\n\n";
    tablica.ispisi();
}

bool DvofaznaMetoda::drugaFaza(){
    tablica.postaviCilj(kZ, "Z");
    std::cout<<"\nUmjesto W vracamo originalnu funkciju cilja:\n\n";
    tablica.ispisi();

    tablica.ocistiCilj();

    Simplex simplex(tablica, maksimizacija);
    return simplex.rijesi("Tablica nakon ciscenja funkcije cilja:");
}
