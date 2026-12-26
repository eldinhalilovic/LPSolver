#include <iostream>
#include "dual.h"

// Red ispisa: lijevo izraz, desno kratko objasnjenje u zagradi
struct Red{
    std::string izraz;
    std::string opis;
};

// Ispisuje redove tako da objasnjenja budu poravnata
static void ispisiRedove(const std::vector<Red>& redovi){
    std::size_t sirina = 0;
    for(const Red& red : redovi)
        if(red.izraz.size() > sirina) sirina = red.izraz.size();

    for(const Red& red : redovi)
        std::cout << red.izraz << std::string(sirina - red.izraz.size() + 4, ' ')
                  << "(" << red.opis << ")\n";
}

static std::string tekstRazlomka(const Razlomak& r){
    std::string tekst = std::to_string(r.brojnik());
    if(r.nazivnik() != 1) tekst += "/" + std::to_string(r.nazivnik());
    return tekst;
}

static std::string znak(int tip){
    if(tip == -1) return " <= ";
    if(tip == 0) return " = ";
    return " >= ";
}

Dual::Dual(LpModel& lp){
    lp.provjeriDimenzije();

    maks = lp.get_tipZx();
    c = lp.get_kZ();
    matrica = lp.get_kAij();
    b = lp.get_kB();
    tip = lp.get_tipOgr();

    int n = c.size();
    for(int j=0; j<n; j++)
        neogranicena.push_back(lp.jeNeogranicena(j));

    pripremiPrimal();
}

void Dual::pripremiPrimal(){
    int pogresan = maks ? 1 : -1; //max ne smije imati >=, a min <=
    int m = matrica.size();
    pomnozeno.assign(m, false);

    for(int i=0; i<m; i++){
        if(tip[i] != pogresan) continue;

        for(auto& element : matrica[i]) element = -element;
        b[i] = -b[i];
        tip[i] = -tip[i];
        pomnozeno[i] = true;
    }
}

void Dual::ispisiPripremu() const{
    std::string trazeni = maks ? "<=" : ">=";

    std::cout << "\nPriprema primala za dual (" << (maks ? "max" : "min")
              << ": sva ogranicenja moraju biti " << trazeni << " ili =):\n\n";
    std::cout << (maks ? "maxZ = " : "minZ = ") << tekstIzraza(c) << "\n";

    std::vector<Red> redovi;
    int m = matrica.size();
    for(int i=0; i<m; i++){
        std::string izraz = "  " + tekstIzraza(matrica[i]) + znak(tip[i]) + tekstRazlomka(b[i]);
        redovi.push_back({izraz, pomnozeno[i] ? "pomnozeno sa -1 da dobijemo " + trazeni : "ostaje isto"});
    }
    ispisiRedove(redovi);

    std::vector<int> nenegativne, slobodne;
    int n = c.size();
    for(int j=0; j<n; j++)
        (neogranicena[j] ? slobodne : nenegativne).push_back(j+1);

    if(!nenegativne.empty()) std::cout << tekstListe(nenegativne, "x") << " >= 0.\n";
    if(!slobodne.empty())
        std::cout << tekstListe(slobodne, "x")
                  << (slobodne.size() == 1 ? " neogranicena" : " neogranicene") << " po znaku.\n";
}

void Dual::ispisiDual() const{
    int m = matrica.size(); //broj varijabli duala
    int n = c.size(); //broj ogranicenja duala

    std::vector<std::string> y;
    for(int i=0; i<m; i++)
        y.push_back("y" + std::to_string(i+1));

    std::cout << "\nDual (D):\n\n";

    std::vector<Red> redovi;
    redovi.push_back({std::string(maks ? "minW = " : "maxW = ") + tekstIzraza(b, y),
                      "koeficijenti su desne strane iz (P)"});

    // j-to ogranicenje duala se dobije iz j-te kolone primala
    for(int j=0; j<n; j++){
        std::vector<Razlomak> kolona;
        for(int i=0; i<m; i++)
            kolona.push_back(matrica[i][j]);

        int tipDuala = neogranicena[j] ? 0 : (maks ? 1 : -1);
        std::string x = "x" + std::to_string(j+1);
        std::string opis = neogranicena[j]
            ? "jer je " + x + " neogranicena po znaku, ide ="
            : "jer je " + x + " >= 0, ide " + (maks ? ">=" : "<=");

        redovi.push_back({"  " + tekstIzraza(kolona, y) + znak(tipDuala) + tekstRazlomka(c[j]), opis});
    }

    // y uz nejednakost je >= 0, a uz jednacinu je neogranicen po znaku
    std::vector<int> nenegativne, slobodne;
    for(int i=0; i<m; i++)
        (tip[i] == 0 ? slobodne : nenegativne).push_back(i+1);

    if(!nenegativne.empty())
        redovi.push_back({tekstListe(nenegativne, "y") + " >= 0",
                          nenegativne.size() == 1 ? "jer mnozi nejednakost u (P)"
                                                  : "jer mnoze nejednakosti u (P)"});
    if(!slobodne.empty())
        redovi.push_back({tekstListe(slobodne, "y")
                          + (slobodne.size() == 1 ? " neogranicena" : " neogranicene") + " po znaku",
                          slobodne.size() == 1 ? "jer mnozi jednacinu u (P)" : "jer mnoze jednacine u (P)"});

    ispisiRedove(redovi);
}

void Dual::ispisi() const{
    ispisiPripremu();
    ispisiDual();
}
