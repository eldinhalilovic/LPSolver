#include <iostream>
#include <algorithm>
#include "matrica.h"
#include "lpmodel.h"

Razlomak pomnozi(const Vektor& a, const Vektor& b){
    Razlomak zbir;
    int n = a.size();
    for(int i=0; i<n; i++) zbir += a[i] * b[i];
    return zbir;
}

Vektor pomnozi(const Matrica& a, const Vektor& x){
    Vektor rezultat;
    for(const Vektor& red : a) rezultat.push_back(pomnozi(red, x));
    return rezultat;
}

Vektor pomnozi(const Vektor& x, const Matrica& a){
    int kolona = a.empty() ? 0 : a[0].size();
    Vektor rezultat(kolona);
    int m = a.size();
    for(int i=0; i<m; i++)
        for(int j=0; j<kolona; j++) rezultat[j] += x[i] * a[i][j];
    return rezultat;
}

Matrica pomnozi(const Matrica& a, const Matrica& b){
    Matrica rezultat;
    for(const Vektor& red : a) rezultat.push_back(pomnozi(red, b));
    return rezultat;
}

bool inverzna(const Matrica& a, Matrica& rezultat){
    //Gauss-Jordan: iste transformacije nad matricom i nad jedinicnom matricom
    Matrica lijevo = a;
    int n = a.size();
    rezultat.assign(n, Vektor(n));
    for(int i=0; i<n; i++) rezultat[i][i] = 1;

    for(int k=0; k<n; k++){
        int red = k;
        while(red < n && lijevo[red][k] == 0) red++;
        if(red == n) return false;
        std::swap(lijevo[red], lijevo[k]);
        std::swap(rezultat[red], rezultat[k]);

        Razlomak pivot = lijevo[k][k];
        for(int j=0; j<n; j++){
            lijevo[k][j] /= pivot;
            rezultat[k][j] /= pivot;
        }
        for(int i=0; i<n; i++){
            Razlomak faktor = lijevo[i][k];
            if(i == k || faktor == 0) continue;
            for(int j=0; j<n; j++){
                lijevo[i][j] -= faktor * lijevo[k][j];
                rezultat[i][j] -= faktor * rezultat[k][j];
            }
        }
    }
    return true;
}

int rang(Matrica a){
    int m = a.size(), n = m > 0 ? a[0].size() : 0;
    int r = 0; //broj do sada nadjenih pivota
    for(int k=0; k<n && r<m; k++){
        int red = r;
        while(red < m && a[red][k] == 0) red++;
        if(red == m) continue;
        std::swap(a[red], a[r]);
        for(int i=r+1; i<m; i++){
            Razlomak faktor = a[i][k] / a[r][k];
            for(int j=k; j<n; j++) a[i][j] -= faktor * a[r][j];
        }
        r++;
    }
    return r;
}

std::string tekstVektora(const std::vector<std::string>& v){
    std::string tekst = "(";
    int n = v.size();
    for(int i=0; i<n; i++) tekst += (i ? ", " : "") + v[i];
    return tekst + ")";
}

std::string tekstVektora(const Vektor& v){
    std::vector<std::string> tekst;
    for(const Razlomak& r : v) tekst.push_back(tekstRazlomka(r));
    return tekstVektora(tekst);
}

//Dopunjava tekst razmacima s lijeve strane
static std::string desno(const std::string& s, std::size_t sirina){
    return std::string(sirina - s.size(), ' ') + s;
}

void ispisiMatricu(const std::string& ime, const Matrica& a,
                   const std::vector<std::string>& kolone, const std::vector<std::string>& redovi){
    std::cout<<"\n"<<ime<<" =\n";

    //svaka kolona je siroka koliko i njen najduzi tekst
    int m = a.size(), n = m > 0 ? a[0].size() : 0;
    std::vector<std::size_t> sirina(n, 0);
    std::size_t sirinaReda = 0;
    for(int j=0; j<n; j++){
        if(!kolone.empty()) sirina[j] = kolone[j].size();
        for(int i=0; i<m; i++) sirina[j] = std::max(sirina[j], tekstRazlomka(a[i][j]).size());
    }
    for(const std::string& r : redovi) sirinaReda = std::max(sirinaReda, r.size());

    if(!kolone.empty()){
        std::cout<<"  "<<std::string(sirinaReda, ' ')<<"   ";
        for(int j=0; j<n; j++) std::cout<<desno(kolone[j], sirina[j])<<"  ";
        std::cout<<"\n";
    }
    for(int i=0; i<m; i++){
        std::cout<<"  "<<desno(redovi.empty() ? "" : redovi[i], sirinaReda)<<" [ ";
        for(int j=0; j<n; j++) std::cout<<desno(tekstRazlomka(a[i][j]), sirina[j])<<"  ";
        std::cout<<"]\n";
    }
}
