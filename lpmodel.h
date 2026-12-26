#ifndef LPMODEL_H
#define LPMODEL_H

#include<vector>
#include<string>
#include "razlomak.h"

// Vraca izraz poput "2x1 - x3". Ako imena varijabli nisu zadana, to su x1, x2, ...
std::string tekstIzraza(const std::vector<Razlomak>&, const std::vector<std::string>& nazivi = {});
//Isto to, ali ispisuje izraz
void ispisiIzraz(const std::vector<Razlomak>&, const std::vector<std::string>& nazivi = {});

class LpModel{

    bool tipZx = false; //tip funkcije cilja, max ili min. true - max, false - min
    std::vector<Razlomak> koefZx; //koef. funkcije cilja
    std::vector<Razlomak> koefB; // slobodni clanovi
    std::vector<std::vector<Razlomak>> koefAij; //matrica ogranicenja
    std::vector<int> tipOgr; //cuva konvertovane tipove ogranicenja: <= je -1, = je 0, >= je 1
    std::vector<int> neogranicene; //redni brojevi (od 1) varijabli neogranicenih po znaku
    void ispisiZ();
    void ispisiOgranicenja();
public:
    LpModel(){

    }
    void seter_tipZx(const std::string&);
    void seter_koefZx(const std::vector<Razlomak>&);
    void seter_koefB(const std::vector<Razlomak>&);
    void seter_koefAij(const std::vector<std::vector<Razlomak>>&);
    void seter_tipOgr(const std::vector<int>&);
    void seter_neogranicene(const std::vector<int>&); //redni brojevi od 1, ostale varijable su >= 0

    bool get_tipZx() const; //true - max, false - min
    std::vector<Razlomak> get_kZ() const;
    std::vector<std::vector<Razlomak>> get_kAij() const;
    std::vector<Razlomak> get_kB() const;
    std::vector<int> get_tipOgr() const;
    bool jeNeogranicena(int) const; //indeks varijable od 0
    bool imaNeogranicenih() const;

    void provjeriDimenzije() const; //baca std::invalid_argument ako se dimenzije ne slazu
    void ispisiModel(); //ispisuje LP model

};

// Spaja slovo i redne brojeve, npr. "x2, x4"
std::string tekstListe(const std::vector<int>&, const std::string& slovo);

std::string tekstRazlomka(const Razlomak&); //npr. "5" ili "-1/3"

// Red ispisa: lijevo izraz, desno kratko objasnjenje u zagradi
struct RedSaOpisom{
    std::string izraz;
    std::string opis;
};

// Ispisuje redove tako da objasnjenja budu poravnata
void ispisiSaOpisima(const std::vector<RedSaOpisom>&);

#endif
