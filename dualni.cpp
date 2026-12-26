#include <iostream>
#include "dualni.h"
#include "simplex.h"

SvedeniModel svediNaManjeJednako(LpModel& lp){
    lp.provjeriDimenzije();

    std::vector<std::vector<Razlomak>> a = lp.get_kAij();
    std::vector<Razlomak> b = lp.get_kB();
    std::vector<int> tip = lp.get_tipOgr();

    SvedeniModel s;
    std::vector<std::vector<Razlomak>> noviA;
    std::vector<Razlomak> noviB;

    //dodaje red, po potrebi pomnozen sa -1
    auto dodaj = [&](int i, bool pomnozi, const std::string& opis){
        std::vector<Razlomak> red = a[i];
        if(pomnozi)
            for(auto& element : red) element = -element;
        noviA.push_back(red);
        noviB.push_back(pomnozi ? -b[i] : b[i]);
        s.opisi.push_back(opis);
        s.izvor.push_back(i);
        s.znak.push_back(pomnozi ? -1 : 1);
    };

    int m = a.size();
    for(int i=0; i<m; i++){
        if(tip[i] == -1) dodaj(i, false, "ostaje isto");
        else if(tip[i] == 1) dodaj(i, true, "pomnozeno sa -1");
        else{
            std::string jednacina = "iz jednacine " + std::to_string(i+1);
            dodaj(i, false, jednacina + ": <=");
            dodaj(i, true, jednacina + ": >= pomnozeno sa -1");
        }
        if(tip[i] != -1) s.promijenjen = true;
    }

    s.model.seter_tipZx(lp.get_tipZx() ? "max" : "min");
    s.model.seter_koefZx(lp.get_kZ());
    s.model.seter_koefAij(noviA);
    s.model.seter_koefB(noviB);
    s.model.seter_tipOgr(std::vector<int>(noviA.size(), -1));
    return s;
}

void ispisiSvodjenje(SvedeniModel& s){
    std::vector<std::vector<Razlomak>> a = s.model.get_kAij();
    std::vector<Razlomak> b = s.model.get_kB();

    std::cout<<"\nOgranicenja svedena na <=:\n\n";
    std::cout<<(s.model.get_tipZx() ? "maxZ = " : "minZ = ")<<tekstIzraza(s.model.get_kZ())<<"\n";

    std::vector<RedSaOpisom> redovi;
    int m = a.size();
    for(int i=0; i<m; i++)
        redovi.push_back({"  " + tekstIzraza(a[i]) + " <= " + tekstRazlomka(b[i]), s.opisi[i]});
    ispisiSaOpisima(redovi);
}

bool ciljOptimalan(LpModel& lp){
    for(const Razlomak& c : lp.get_kZ())
        if(lp.get_tipZx() ? c > 0 : c < 0) return false;
    return true;
}

bool imaNegativanB(LpModel& lp){
    for(const Razlomak& b : lp.get_kB())
        if(b < 0) return true;
    return false;
}

static Razlomak apsolutno(const Razlomak& r){
    return r < 0 ? -r : r;
}

//razlomak se u omjeru stavlja u zagrade, da se vidi sta je brojnik a sta nazivnik
static std::string uOmjeru(const Razlomak& r){
    return r.nazivnik() == 1 ? tekstRazlomka(r) : "(" + tekstRazlomka(r) + ")";
}

DualniSimplex::DualniSimplex(Tablica& t, bool maks) : tablica(t), maksimizacija(maks){}

int DualniSimplex::nadjiIzlazni() const{
    //najnegativniji b; kod jednakih se uzima prvi
    int red = -1;
    Razlomak najmanji = 0;
    for(int i=1; i<=tablica.brOgranicenja(); i++){
        if(tablica.b(i) < najmanji){
            najmanji = tablica.b(i);
            red = i;
        }
    }
    return red;
}

int DualniSimplex::nadjiUlaznu(int red) const{
    //samo negativni elementi reda; kod jednakih omjera uzima se prvi s lijeva
    int kolona = -1;
    Razlomak najmanji;
    for(int j=0; j<tablica.brKolona(); j++){
        if(tablica.element(red, j) >= 0) continue;

        Razlomak omjer = apsolutno(tablica.element(0, j) / tablica.element(red, j));
        if(kolona == -1 || omjer < najmanji){
            najmanji = omjer;
            kolona = j;
        }
    }
    return kolona;
}

// Ispisuje npr. "Omjer: min{|9/-4|, |1/-2|} = 1/2"
void DualniSimplex::ispisiOmjere(int red) const{
    int izabrana = nadjiUlaznu(red);
    Razlomak najmanji = apsolutno(tablica.element(0, izabrana) / tablica.element(red, izabrana));

    std::string omjeri, jednake;
    int broj = 0;
    for(int j=0; j<tablica.brKolona(); j++){
        if(tablica.element(red, j) >= 0) continue;

        if(!omjeri.empty()) omjeri += ", ";
        omjeri += "|" + uOmjeru(tablica.element(0, j)) + "/" + uOmjeru(tablica.element(red, j)) + "|";

        if(apsolutno(tablica.element(0, j) / tablica.element(red, j)) == najmanji){
            if(broj > 0) jednake += ", ";
            jednake += tablica.naziv(j);
            broj++;
        }
    }
    std::cout<<"Omjer: min{"<<omjeri<<"} = "<<najmanji<<"\n";
    if(broj > 1)
        std::cout<<"Jednak najmanji omjer u kolonama "<<jednake<<", uzima se prva.\n";
}

bool DualniSimplex::rijesi(const std::string& naslovPocetne){
    const int maxIteracija = 100; //zastita od kruzenja kod degeneracije

    for(int iteracija=0; iteracija<=maxIteracija; iteracija++){
        if(iteracija == 0) std::cout<<"\n"<<naslovPocetne<<"\n\n";
        else std::cout<<"\nTablica nakon "<<iteracija<<". iteracije:\n\n";

        int red = nadjiIzlazni();
        if(red == -1){
            tablica.ispisi();
            std::cout<<"\nSvi bi >= 0, rjesenje je optimalno.\n";
            Simplex(tablica, maksimizacija).ispisiRjesenje();
            return true;
        }

        std::string izlazna = tablica.naziv(tablica.baznaVarijabla(red));
        int kolona = nadjiUlaznu(red);
        tablica.ispisi(red, kolona); //bez ulazne kolone nema ni oznacenog pivota

        std::cout<<"\nIzlazi iz baze: "<<izlazna<<"  (najnegativniji b: "<<tablica.b(red)<<")\n";
        if(kolona == -1){
            std::cout<<"U redu "<<izlazna<<" nema negativnih elemenata, pa problem nema dopustivih rjesenja.\n";
            return false;
        }

        ispisiOmjere(red);
        std::cout<<"Ulazi u bazu:   "<<tablica.naziv(kolona)<<"\n";
        std::cout<<"Pivot element:  "<<tablica.element(red, kolona)
                 <<"  (red "<<izlazna<<", kolona "<<tablica.naziv(kolona)<<")\n";

        tablica.pivotiraj(red, kolona);
    }

    std::cout<<"\nPrekid nakon "<<maxIteracija<<" iteracija: simplex vjerovatno kruzi (degeneracija).\n";
    return false;
}
