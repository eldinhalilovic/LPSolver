#ifndef LPMODEL_H
#define LPMODEL_H

#include<vector>
#include<string>
#include "razlomak.h"

// Ispisuje izraz poput "2x1 - x3". Ako imena varijabli nisu zadana, to su x1, x2, ...
void ispisiIzraz(const std::vector<Razlomak>&, const std::vector<std::string>& nazivi = {});

class LpModel{

    bool tipZx = false; //tip funkcije cilja, max ili min. true - max, false - min
    std::vector<Razlomak> koefZx; //koef. funkcije cilja
    std::vector<Razlomak> koefB; // slobodni clanovi
    std::vector<std::vector<Razlomak>> koefAij; //matrica ogranicenja
    std::vector<int> tipOgr; //cuva konvertovane tipove ogranicenja: <= je -1, = je 0, >= je 1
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

    bool get_tipZx() const; //true - max, false - min
    std::vector<Razlomak> get_kZ();
    std::vector<std::vector<Razlomak>> get_kAij();
    std::vector<Razlomak> get_kB();
    std::vector<int> get_tipOgr();

    void provjeriDimenzije() const; //baca std::invalid_argument ako se dimenzije ne slazu
    void ispisiModel(); //ispisuje LP model

};
#endif
