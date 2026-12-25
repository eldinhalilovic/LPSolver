#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "simplex.h"

Simplex::Simplex(Tablica& t, bool maks) : tablica(t), maksimizacija(maks){}

int Simplex::nadjiUlaznu() const{
    //max: najveci pozitivan koeficijent u redu Z, min: najnegativniji
    //kod jednakih se uzima prvi
    int kolona = -1;
    Razlomak najbolji = 0;
    for(int j=0; j<tablica.brKolona(); j++){
        Razlomak c = tablica.element(0, j);
        if(maksimizacija ? c > najbolji : c < najbolji){
            najbolji = c;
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

void Simplex::ispisiRjesenje() const{
    std::vector<Razlomak> x(tablica.brKolona()); //nebazne varijable su nula
    for(int i=1; i<=tablica.brOgranicenja(); i++) x[tablica.baznaVarijabla(i)] = tablica.b(i);

    std::cout<<"\nOptimalno rjesenje:\n";
    for(int j=0; j<tablica.brKolona(); j++) std::cout<<"  x"<<j+1<<" = "<<x[j]<<std::endl;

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
            redovi += "x" + std::to_string(tablica.baznaVarijabla(i) + 1);
            broj++;
        }
    }

    if(broj > 1)
        std::cout<<"Degeneracija: jednak najmanji kolicnik u redovima "<<redovi<<", uzima se prvi.\n";
    if(najmanji == 0)
        std::cout<<"Degeneracija: najmanji kolicnik je 0, pa se Z u ovoj iteraciji ne mijenja.\n";
}

void Simplex::ispisiNapomene() const{
    //degenerisano rjesenje: neka bazna varijabla je jednaka nuli
    for(int i=1; i<=tablica.brOgranicenja(); i++){
        if(tablica.b(i) == 0)
            std::cout<<"\nRjesenje je degenerisano: bazna varijabla x"<<tablica.baznaVarijabla(i)+1<<" = 0.\n";
    }

    //visestruko rjesenje: nebazna varijabla ima 0 u redu Z
    for(int j=0; j<tablica.brKolona(); j++){
        if(tablica.uBazi(j) || tablica.element(0, j) != 0) continue;

        int red = nadjiIzlazni(j);
        std::cout<<"\nNebazna varijabla x"<<j+1<<" ima 0 u redu Z.\n";

        if(red == -1)
            std::cout<<"Visestruko rjesenje: x"<<j+1<<" se moze neograniceno povecavati, a Z ostaje isti.\n";
        else if(tablica.b(red) > 0)
            std::cout<<"Visestruko rjesenje: uvodjenjem x"<<j+1<<" u bazu (izlazi x"<<tablica.baznaVarijabla(red)+1
                     <<") dobija se drugo optimalno rjesenje s istim Z.\n";
        else
            std::cout<<"Moguce visestruko rjesenje: zbog degeneracije uvodjenje x"<<j+1
                     <<" u bazu ne mijenja vrijednosti varijabli.\n";
    }
}

void Simplex::rijesi(){
    for(int i=1; i<=tablica.brOgranicenja(); i++){
        if(tablica.b(i) < 0)
            throw std::invalid_argument("Obicni simplex zahtijeva da svi slobodni clanovi budu >= 0.");
    }

    const int maxIteracija = 100; //zastita od kruzenja kod degeneracije

    for(int iteracija=0; iteracija<=maxIteracija; iteracija++){
        if(iteracija == 0) std::cout<<"\nPocetna tablica:\n\n";
        else std::cout<<"\nTablica nakon "<<iteracija<<". iteracije:\n\n";

        int kolona = nadjiUlaznu();
        if(kolona == -1){
            tablica.ispisi();
            std::cout<<"\nU redu Z nema "<<(maksimizacija ? "pozitivnih" : "negativnih")
                     <<" koeficijenata, rjesenje je optimalno.\n";
            ispisiRjesenje();
            return;
        }

        int red = nadjiIzlazni(kolona);
        tablica.ispisi(red, kolona);

        std::cout<<"\nUlazi u bazu:   x"<<kolona+1<<"  ("
                 <<(maksimizacija ? "najveci pozitivan" : "najnegativniji")
                 <<" koeficijent u redu Z: "<<tablica.element(0, kolona)<<")\n";

        if(red == -1){
            std::cout<<"U koloni x"<<kolona+1<<" nema pozitivnih elemenata, "
                     <<"pa je rjesenje neograniceno.\n";
            return;
        }

        std::cout<<"Izlazi iz baze: x"<<tablica.baznaVarijabla(red)+1<<"  (najmanji kolicnik: "
                 <<tablica.b(red) / tablica.element(red, kolona)<<")\n";
        std::cout<<"Pivot element:  "<<tablica.element(red, kolona)
                 <<"  (red x"<<tablica.baznaVarijabla(red)+1<<", kolona x"<<kolona+1<<")\n";
        ispisiDegeneraciju(red, kolona);

        tablica.pivotiraj(red, kolona);
    }

    std::cout<<"\nPrekid nakon "<<maxIteracija<<" iteracija: simplex vjerovatno kruzi (degeneracija).\n";
}
