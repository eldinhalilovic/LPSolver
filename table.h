#ifndef TABLE_H
#define TABLE_H

#include <string>
#include <vector>
#include "razlomak.h"

// Simplex tablica: podaci, pivotiranje i ispis. Rjesavanje je u klasi Simplex.
// Red 0 je red funkcije cilja (Z ili W), redovi 1..m su ogranicenja. Kolone (od 0) su varijable.
class Tablica{
    std::vector<std::vector<Razlomak>> tablica; //zadnja kolona je b
    //koeficijenti uz M u redu cilja (metoda velikog M); element reda 0 je tablica[0][j] + redM[j]*M
    std::vector<Razlomak> redM;
    std::vector<int> baza; //indeks bazne varijable za svako ogranicenje (0 je x1)
    std::vector<std::string> nazivi; //imena varijabli po kolonama: x1, x2, ..., y1, ...
    std::string cilj = "Z"; //ime funkcije cilja

public:
    //kZ su koeficijenti funkcije cilja, matrica i b ogranicenja (vec u obliku jednacina)
    //ako imena varijabli nisu zadana, kolone se zovu x1, x2, ...
    Tablica(const std::vector<Razlomak>& kZ,
            const std::vector<std::vector<Razlomak>>& matrica,
            const std::vector<Razlomak>& b,
            const std::vector<int>& pocetnaBaza,
            const std::vector<std::string>& naziviKolona = {});

    int brKolona() const; //broj varijabli, bez kolona Z i b
    int brOgranicenja() const;
    const Razlomak& element(int red, int kolona) const;
    const Razlomak& b(int red) const; //u redu 0 stoji -Z
    int baznaVarijabla(int red) const; //red od 1 do m
    bool uBazi(int kolona) const;
    const Razlomak& elementM(int kolona) const; //koeficijent uz M u redu cilja
    std::string tekstCilja(int kolona) const; //element reda cilja, npr. "40-2M"
    const std::string& naziv(int kolona) const;
    const std::string& nazivCilja() const;

    void pivotiraj(int red, int kolona);
    //nova funkcija cilja u redu 0 (koeficijenti za prve kolone, ostale su nula)
    //koefM su koeficijenti uz M, ako ih ima
    void postaviCilj(const std::vector<Razlomak>& koef, const std::string& ime,
                     const std::vector<Razlomak>& koefM = {});
    void ocistiCilj(); //bazne varijable u redu cilja dobijaju 0
    void ukloniKolonu(int kolona); //kolona ne smije biti u bazi
    void ukloniRed(int red); //red od 1 do m, zajedno sa njegovom baznom varijablom
    //ako su zadani pivot red i kolona, pivot element je u zagradama
    void ispisi(int pivotRed = -1, int pivotKolona = -1) const;
};

#endif // TABLE_H
