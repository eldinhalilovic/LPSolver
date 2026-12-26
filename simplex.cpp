#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "simplex.h"

Simplex::Simplex(Tablica& t, bool maks, int brVj) : tablica(t), maksimizacija(maks), brVjestackih(brVj){}

int Simplex::nadjiUlaznu() const{
    //max: najveci pozitivan koeficijent u redu Z, min: najnegativniji
    //M je vrlo velik broj, pa prvo odlucuje koeficijent uz M, a tek onda broj bez M
    //kod jednakih se uzima prvi
    int kolona = -1;
    Razlomak najbolji = 0, najboljiM = 0;
    for(int j=0; j<tablica.brKolona(); j++){
        Razlomak c = tablica.element(0, j);
        Razlomak m = tablica.elementM(j);
        bool bolji = maksimizacija ? (m > najboljiM || (m == najboljiM && c > najbolji))
                                   : (m < najboljiM || (m == najboljiM && c < najbolji));
        if(bolji){
            najbolji = c;
            najboljiM = m;
            kolona = j;
        }
    }
    return kolona;
}

int Simplex::nadjiIzlazni(int kolona) const{
    //najmanji kolicnik b/a, samo za a > 0; kod jednakih se uzima prvi
    int red = -1;
    Razlomak najmanji;
    for(int i=1; i<=tablica.brOgranicenja(); i++){
        if(tablica.element(i, kolona) <= 0) continue;

        Razlomak kolicnik = tablica.b(i) / tablica.element(i, kolona);
        if(red == -1 || kolicnik < najmanji){
            najmanji = kolicnik;
            red = i;
        }
    }
    return red;
}

int Simplex::vjestackaUBazi() const{
    int brOstalih = tablica.brKolona() - brVjestackih;
    for(int i=1; i<=tablica.brOgranicenja(); i++){
        if(tablica.baznaVarijabla(i) >= brOstalih && tablica.b(i) > 0) return i;
    }
    return -1;
}

void Simplex::ispisiNemaRjesenja(int red) const{
    std::cout<<"Vjestacka varijabla "<<tablica.naziv(tablica.baznaVarijabla(red))<<" je u bazi sa vrijednoscu "
             <<tablica.b(red)<<" > 0, pa polazni problem nema dopustivih rjesenja.\n";
}

void Simplex::ispisiRjesenje() const{
    std::vector<Razlomak> x(tablica.brKolona()); //nebazne varijable su nula
    for(int i=1; i<=tablica.brOgranicenja(); i++) x[tablica.baznaVarijabla(i)] = tablica.b(i);

    std::cout<<"\nOptimalno rjesenje:\n";
    int brOstalih = tablica.brKolona() - brVjestackih; //vjestacke se ne ispisuju
    for(int j=0; j<brOstalih; j++) std::cout<<"  "<<tablica.naziv(j)<<" = "<<x[j]<<std::endl;

    //desno u redu Z stoji -Z
    std::cout<<(maksimizacija ? "  maxZ = " : "  minZ = ")<<-tablica.b(0)<<std::endl;

    ispisiNapomene();
}

void Simplex::ispisiDegeneraciju(int red, int kolona) const{
    Razlomak najmanji = tablica.b(red) / tablica.element(red, kolona);

    //svi redovi koji imaju isti najmanji kolicnik
    std::string redovi;
    int broj = 0;
    for(int i=1; i<=tablica.brOgranicenja(); i++){
        if(tablica.element(i, kolona) > 0 && tablica.b(i) / tablica.element(i, kolona) == najmanji){
            if(broj > 0) redovi += ", ";
            redovi += tablica.naziv(tablica.baznaVarijabla(i));
            broj++;
        }
    }

    if(broj > 1)
        std::cout<<"Degeneracija: jednak najmanji kolicnik u redovima "<<redovi<<", uzima se prvi.\n";
    if(najmanji == 0)
        std::cout<<"Degeneracija: najmanji kolicnik je 0, pa se "<<tablica.nazivCilja()<<" u ovoj iteraciji ne mijenja.\n";
}

void Simplex::ispisiNapomene() const{
    //degenerisano rjesenje: neka bazna varijabla je jednaka nuli
    for(int i=1; i<=tablica.brOgranicenja(); i++){
        if(tablica.b(i) == 0)
            std::cout<<"\nRjesenje je degenerisano: bazna varijabla "<<tablica.naziv(tablica.baznaVarijabla(i))<<" = 0.\n";
    }

    //visestruko rjesenje: nebazna varijabla ima 0 u redu Z
    for(int j=0; j<tablica.brKolona() - brVjestackih; j++){
        if(tablica.uBazi(j) || tablica.element(0, j) != 0 || tablica.elementM(j) != 0) continue;

        int red = nadjiIzlazni(j);
        std::cout<<"\nNebazna varijabla "<<tablica.naziv(j)<<" ima 0 u redu Z.\n";

        if(red == -1)
            std::cout<<"Visestruko rjesenje: "<<tablica.naziv(j)<<" se moze neograniceno povecavati, a Z ostaje isti.\n";
        else if(tablica.b(red) > 0)
            std::cout<<"Visestruko rjesenje: uvodjenjem "<<tablica.naziv(j)<<" u bazu (izlazi "<<tablica.naziv(tablica.baznaVarijabla(red))
                     <<") dobija se drugo optimalno rjesenje s istim Z.\n";
        else
            std::cout<<"Moguce visestruko rjesenje: zbog degeneracije uvodjenje "<<tablica.naziv(j)
                     <<" u bazu ne mijenja vrijednosti varijabli.\n";
    }
}

bool Simplex::rijesi(const std::string& naslovPocetne){
    if(!iteriraj(naslovPocetne)) return false;

    int red = vjestackaUBazi(); //moguce samo kod metode velikog M
    if(red != -1){
        std::cout<<"\n";
        ispisiNemaRjesenja(red);
        return false;
    }
    ispisiRjesenje();
    return true;
}

bool Simplex::iteriraj(const std::string& naslovPocetne){
    for(int i=1; i<=tablica.brOgranicenja(); i++){
        if(tablica.b(i) < 0)
            throw std::invalid_argument("Obicni simplex zahtijeva da svi slobodni clanovi budu >= 0.");
    }

    const int maxIteracija = 100; //zastita od kruzenja kod degeneracije

    for(int iteracija=0; iteracija<=maxIteracija; iteracija++){
        if(iteracija == 0) std::cout<<"\n"<<naslovPocetne<<"\n\n";
        else std::cout<<"\nTablica nakon "<<iteracija<<". iteracije:\n\n";

        int kolona = nadjiUlaznu();
        if(kolona == -1){
            tablica.ispisi();
            std::cout<<"\nU redu "<<tablica.nazivCilja()<<" nema "<<(maksimizacija ? "pozitivnih" : "negativnih")
                     <<" koeficijenata, rjesenje je optimalno.\n";
            return true;
        }

        int red = nadjiIzlazni(kolona);
        tablica.ispisi(red, kolona);

        std::cout<<"\nUlazi u bazu:   "<<tablica.naziv(kolona)<<"  ("
                 <<(maksimizacija ? "najveci pozitivan" : "najnegativniji")
                 <<" koeficijent u redu "<<tablica.nazivCilja()<<": "<<tablica.tekstCilja(kolona)<<")\n";

        if(red == -1){
            std::cout<<"U koloni "<<tablica.naziv(kolona)<<" nema pozitivnih elemenata.\n";
            int redVjestacke = vjestackaUBazi();
            if(redVjestacke == -1) std::cout<<"Rjesenje je neograniceno.\n";
            else ispisiNemaRjesenja(redVjestacke);
            return false;
        }

        std::cout<<"Izlazi iz baze: "<<tablica.naziv(tablica.baznaVarijabla(red))<<"  (najmanji kolicnik: "
                 <<tablica.b(red) / tablica.element(red, kolona)<<")\n";
        std::cout<<"Pivot element:  "<<tablica.element(red, kolona)
                 <<"  (red "<<tablica.naziv(tablica.baznaVarijabla(red))<<", kolona "<<tablica.naziv(kolona)<<")\n";
        ispisiDegeneraciju(red, kolona);

        tablica.pivotiraj(red, kolona);
    }

    std::cout<<"\nPrekid nakon "<<maxIteracija<<" iteracija: simplex vjerovatno kruzi (degeneracija).\n";
    return false;
}
