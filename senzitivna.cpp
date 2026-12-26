#include <iostream>
#include <stdexcept>
#include "senzitivna.h"
#include "simplex.h"
#include "dualni.h"
#include "unos.h"

// ---------- Pomocne funkcije za ispis ----------

//Linearni izraz a + k*d, npr. "2 + d2" ili "-6/5 - d2"
static std::string tekstLinearnog(const Razlomak& a, const Razlomak& k, const std::string& ime){
    if(k == 0) return tekstRazlomka(a);
    if(a == 0) return tekstIzraza({k}, {ime});
    return tekstRazlomka(a) + (k < 0 ? " - " : " + ") + tekstIzraza({k < 0 ? -k : k}, {ime});
}

//Imena promjena: d1, d2, ...
static std::vector<std::string> imenaPromjena(int n){
    std::vector<std::string> imena;
    for(int i=0; i<n; i++) imena.push_back("d" + std::to_string(i+1));
    return imena;
}

// ---------- Interval ----------

void SenzitivnaAnaliza::Interval::ogranici(const Razlomak& a, const Razlomak& k){
    if(a == 0) return;
    Razlomak granica = k / a;
    if(a > 0){
        if(!imaDonju || granica > donja) donja = granica;
        imaDonju = true;
    }
    else{ //dijeljenje negativnim brojem okrece znak
        if(!imaGornju || granica < gornja) gornja = granica;
        imaGornju = true;
    }
}

std::string SenzitivnaAnaliza::Interval::tekst(const std::string& ime, const Razlomak& pomak) const{
    if(imaDonju && imaGornju && donja == gornja) return ime + " = " + tekstRazlomka(donja + pomak);
    if(imaDonju && imaGornju)
        return tekstRazlomka(donja + pomak) + " <= " + ime + " <= " + tekstRazlomka(gornja + pomak);
    if(imaDonju) return ime + " >= " + tekstRazlomka(donja + pomak);
    if(imaGornju) return ime + " <= " + tekstRazlomka(gornja + pomak);
    return ime + " moze biti bilo koji broj";
}

// ---------- Priprema ----------

SenzitivnaAnaliza::SenzitivnaAnaliza(const LpModel& lp, const Rezultat& rezultat)
    : maks(lp.get_tipZx()), redovi(rezultat.redovi), baza(rezultat.baza), dopunskeU(rezultat.dopunskeU){

    LpModel model = lp;
    brX = model.get_kZ().size();
    brOgranicenja = model.get_kB().size();

    brKolona = brX;
    for(const RedOblika& red : redovi)
        if(red.dopunska != 0) brKolona++;

    for(int j=0; j<brKolona; j++)
        nazivi.push_back(dopunskeU && j >= brX ? "u" + std::to_string(j-brX+1) : "x" + std::to_string(j+1));
    int m = redovi.size();
    for(int i=0; i<m; i++) nazivi.push_back("y" + std::to_string(i+1));

    dopuniBazu(lp);
    odrediNebazne();
    polazno = izracunaj(lp);
    izbaciVjestacke();
}

void SenzitivnaAnaliza::pripremiOblik(Stanje& s) const{
    Matrica a = s.model.get_kAij();
    Vektor b = s.model.get_kB();
    s.c = s.model.get_kZ();
    s.c.resize(brKolona);

    //redovi se pripremaju isto kao pri rjesavanju polaznog problema
    int m = redovi.size();
    int dopunska = brX;
    for(int i=0; i<m; i++){
        Vektor red = a[redovi[i].ogranicenje];
        for(Razlomak& r : red) r *= redovi[i].znak;
        red.resize(brKolona);
        if(redovi[i].dopunska != 0) red[dopunska++] = redovi[i].dopunska;
        s.A.push_back(red);
        s.b.push_back(b[redovi[i].ogranicenje] * Razlomak(redovi[i].znak));
    }
}

Matrica SenzitivnaAnaliza::izdvojiKolone(const Matrica& a, const std::vector<int>& kolone) const{
    int m = a.size();
    Matrica rezultat(m);
    for(int i=0; i<m; i++)
        for(int j : kolone)
            rezultat[i].push_back(jeVjestacka(j) ? Razlomak(j - brKolona == i ? 1 : 0) : a[i][j]);
    return rezultat;
}

SenzitivnaAnaliza::Stanje SenzitivnaAnaliza::izracunaj(const LpModel& lp) const{
    Stanje s;
    s.model = lp;
    pripremiOblik(s);

    s.B = izdvojiKolone(s.A, baza);
    s.N = izdvojiKolone(s.A, nebazne);
    for(int j : baza) s.cB.push_back(jeVjestacka(j) ? Razlomak(0) : s.c[j]);
    for(int j : nebazne) s.cN.push_back(s.c[j]);

    s.imaInverznu = inverzna(s.B, s.Binv);
    if(!s.imaInverznu) return s;

    s.BinvN = pomnozi(s.Binv, s.N);
    s.xB = pomnozi(s.Binv, s.b);
    s.Z = pomnozi(s.cB, s.xB);
    s.uslov = pomnozi(s.cB, s.BinvN);
    int n = nebazne.size();
    for(int j=0; j<n; j++) s.uslov[j] = s.cN[j] - s.uslov[j];
    return s;
}

void SenzitivnaAnaliza::odrediNebazne(){
    nebazne.clear();
    for(int j=0; j<brKolona; j++){
        bool uBazi = false;
        for(int bazna : baza) uBazi = uBazi || bazna == j;
        if(!uBazi) nebazne.push_back(j);
    }
}

void SenzitivnaAnaliza::dopuniBazu(const LpModel& lp){
    int m = redovi.size();
    Stanje s;
    s.model = lp;
    pripremiOblik(s);

    //vjestacka se zadrzava samo ako su kolone baze i dalje nezavisne
    for(int i=0; i<m; i++){
        int velicina = baza.size();
        if(velicina == m) return;
        baza.push_back(brKolona + i);
        if(rang(izdvojiKolone(s.A, baza)) != velicina + 1) baza.pop_back();
    }
}

void SenzitivnaAnaliza::izbaciVjestacke(){
    int m = redovi.size(), n = nebazne.size();
    for(int red=0; red<m; red++){
        if(!jeVjestacka(baza[red])) continue;

        //Koeficijenti uz M u redu Z, jer vjestacke u funkciji cilja imaju -M (max) ili +M (min).
        Vektor uslovM(n);
        for(int i=0; i<m; i++){
            if(!jeVjestacka(baza[i])) continue;
            for(int j=0; j<n; j++) uslovM[j] += maks ? polazno.BinvN[i][j] : -polazno.BinvN[i][j];
        }

        //najmanji omjer medju elementima istog znaka cuva optimalnost, a x_B se ne mijenja jer je b = 0
        //prvo se poredi dio uz M, pa onda ostatak
        int izabrana = -1;
        for(int znak : {1, -1}){
            Razlomak najmanji, najmanjiM;
            for(int j=0; j<n; j++){
                Razlomak element = polazno.BinvN[red][j] * Razlomak(znak);
                if(element <= 0) continue;
                if(maks) element = -element; //kod max su elementi reda Z negativni, a omjer mora biti pozitivan
                Razlomak omjer = polazno.uslov[j] / element, omjerM = uslovM[j] / element;
                if(izabrana == -1 || omjerM < najmanjiM || (omjerM == najmanjiM && omjer < najmanji)){
                    najmanji = omjer;
                    najmanjiM = omjerM;
                    izabrana = j;
                }
            }
            if(izabrana != -1) break;
        }
        if(izabrana == -1) continue; //red ima samo nule: zavisna jednacina

        std::cout<<"\nU bazi je ostala vjestacka varijabla sa vrijednoscu 0, zamjenjuje je "
                 <<nazivi[nebazne[izabrana]]<<" (rjesenje ostaje isto).\n";
        baza[red] = nebazne[izabrana];
        odrediNebazne();
        n = nebazne.size();
        polazno = izracunaj(polazno.model);
    }
}

bool SenzitivnaAnaliza::imaVjestackih() const{
    for(int j : baza)
        if(jeVjestacka(j)) return true;
    return false;
}

bool SenzitivnaAnaliza::dopustivo(const Stanje& s) const{
    int m = baza.size();
    for(int i=0; i<m; i++)
        if(s.xB[i] < 0 || (jeVjestacka(baza[i]) && s.xB[i] != 0)) return false;
    return true;
}

bool SenzitivnaAnaliza::optimalno(const Stanje& s) const{
    for(const Razlomak& r : s.uslov)
        if(maks ? r > 0 : r < 0) return false;
    return true;
}

std::vector<std::string> SenzitivnaAnaliza::imena(const std::vector<int>& varijable) const{
    std::vector<std::string> rezultat;
    for(int j : varijable) rezultat.push_back(nazivi[j]);
    return rezultat;
}

SenzitivnaAnaliza::Redovi SenzitivnaAnaliza::redoviTablice(const Stanje& s) const{
    Redovi r;
    Matrica a = pomnozi(s.Binv, s.A);
    int m = baza.size();
    for(int i=0; i<m; i++){
        if(jeVjestacka(baza[i])) continue; //zavisna jednacina, nema je ni u posljednjoj tablici
        r.a.push_back(a[i]);
        r.b.push_back(s.xB[i]);
        r.baza.push_back(baza[i]);
    }
    if(r.a.empty()) throw std::invalid_argument("Posljednja tablica nema nijedan red ogranicenja.");
    return r;
}

Tablica SenzitivnaAnaliza::napraviTablicu(const Stanje& s) const{
    Redovi r = redoviTablice(s);
    Tablica t(s.c, r.a, r.b, r.baza, std::vector<std::string>(nazivi.begin(), nazivi.begin() + brKolona));
    t.ocistiCilj();
    return t;
}

// ---------- Uslovi i nastavak rjesavanja ----------

void SenzitivnaAnaliza::ispisiMatrice() const{
    std::cout<<"\nBaza i matrice (redoslijed kao u posljednjoj tablici):\n\n"
             <<"x_B = "<<tekstVektora(imena(baza))<<" = "<<tekstVektora(polazno.xB)<<"\n"
             <<"x_N = "<<tekstVektora(imena(nebazne))<<"\n"
             <<"C_B = "<<tekstVektora(polazno.cB)<<"\n"
             <<"C_N = "<<tekstVektora(polazno.cN)<<"\n"
             <<"Z   = C_B*B^-1*b = "<<polazno.Z<<"\n";

    ispisiMatricu("B", polazno.B, imena(baza));
    ispisiMatricu("N", polazno.N, imena(nebazne));
    ispisiMatricu("B^-1", polazno.Binv, {}, imena(baza));

    //kad svaki red ima dodanu dopunsku, B^-1 se vidi u posljednjoj tablici
    bool uTablici = true;
    for(const RedOblika& red : redovi) uTablici = uTablici && red.dopunska == 1;
    if(uTablici){
        std::cout<<"To su kolone dopunskih varijabli u posljednjoj tablici: ";
        for(int j=brX; j<brKolona; j++) std::cout<<(j > brX ? ", " : "")<<nazivi[j];
        std::cout<<".\n";
    }

    int m = redovi.size();
    for(int i=0; i<m; i++)
        if(redovi[i].znak == -1)
            std::cout<<"Red "<<i+1<<" matrica B i N je ogranicenje "<<redovi[i].ogranicenje+1<<" pomnozeno sa -1.\n";
    if(imaVjestackih())
        std::cout<<"Neke jednacine su zavisne, pa bazu dopunjava vjestacka varijabla y koja mora ostati 0.\n";
}

void SenzitivnaAnaliza::ispisiDopustivost(const Stanje& s) const{
    std::cout<<"\nUslov dopustivosti (x_B >= 0):\n"
             <<"  x_B = B^-1*b = "<<tekstVektora(imena(baza))<<" = "<<tekstVektora(s.xB)<<"\n";
    if(dopustivo(s)){
        std::cout<<"  Uslov vazi.\n";
        return;
    }
    int m = baza.size();
    for(int i=0; i<m; i++){
        if(jeVjestacka(baza[i]) ? s.xB[i] != 0 : s.xB[i] < 0)
            std::cout<<"  "<<nazivi[baza[i]]<<" = "<<s.xB[i]<<(jeVjestacka(baza[i]) ? ", a mora biti 0" : " < 0")<<"\n";
    }
    std::cout<<"  Uslov ne vazi.\n";
}

void SenzitivnaAnaliza::ispisiOptimalnost(const Stanje& s) const{
    std::string znak = maks ? " <= 0" : " >= 0";
    std::cout<<"\nUslov optimalnosti ("<<(maks ? "max" : "min")<<": C_N - C_B*B^-1*N"<<znak<<"):\n";
    if(nebazne.empty()){
        std::cout<<"  Nema nebaznih varijabli, pa uslov vazi.\n";
        return;
    }
    std::cout<<"  C_N - C_B*B^-1*N = "<<tekstVektora(s.cN)<<" - "<<tekstVektora(s.cB)<<"*B^-1*N = "
             <<tekstVektora(s.uslov)<<"\n";
    int n = nebazne.size();
    for(int j=0; j<n; j++)
        if(maks ? s.uslov[j] > 0 : s.uslov[j] < 0)
            std::cout<<"  uz "<<nazivi[nebazne[j]]<<" stoji "<<s.uslov[j]<<(maks ? " > 0" : " < 0")<<"\n";
    std::cout<<(optimalno(s) ? "  Uslov vazi.\n" : "  Uslov ne vazi.\n");
}

void SenzitivnaAnaliza::nastavi(Stanje& s) const{
    int m = baza.size();
    for(int i=0; i<m; i++){
        if(jeVjestacka(baza[i]) && s.xB[i] != 0){
            std::cout<<"\nZavisne jednacine su sada protivrjecne, pa novi problem nema dopustivih rjesenja.\n";
            return;
        }
    }

    bool d = dopustivo(s), o = optimalno(s);
    if(!d && !o){
        std::cout<<"\nNe vazi nijedan uslov, pa se novi problem rjesava ispocetka:\n\n";
        s.model.ispisiModel();
        rijesi(s.model);
        return;
    }

    Tablica t = napraviTablicu(s);
    if(d && o){
        std::cout<<"\nOba uslova vaze, baza ostaje optimalna.\n"
                 <<"Z = C_B*B^-1*b = "<<tekstVektora(s.cB)<<"*"<<tekstVektora(s.xB)<<" = "<<s.Z<<"\n";
        Simplex(t, maks).ispisiRjesenje();
    }
    else if(d){
        std::cout<<"\nBaza je dopustiva, ali nije optimalna: nastavljamo simplex metodom.\n"
                 <<"Desno u redu Z je -C_B*B^-1*b = "<<-s.Z<<".\n";
        Simplex(t, maks).rijesi("Posljednja tablica sa novim vrijednostima:");
    }
    else{
        std::cout<<"\nBaza je optimalna, ali nije dopustiva: nastavljamo dualnim simplexom.\n"
                 <<"Desno u redu Z je -C_B*B^-1*b = "<<-s.Z<<".\n";
        DualniSimplex(t, maks).rijesi("Posljednja tablica sa novim vrijednostima:");
    }
}

// ---------- Promjene ----------

void SenzitivnaAnaliza::promijeniCilj() const{
    LpModel novi = polazno.model;
    Vektor z = novi.get_kZ();
    std::cout<<"\nNova funkcija cilja (Enter zadrzava staru vrijednost):\n";
    for(int j=0; j<brX; j++) z[j] = procitajRazlomak("Koeficijent uz x" + std::to_string(j+1), z[j]);
    novi.seter_koefZx(z);

    Stanje s = izracunaj(novi);
    std::cout<<"\n"<<(maks ? "maxZ = " : "minZ = ")<<tekstIzraza(z)<<"\n\n"
             <<"C_B = "<<tekstVektora(s.cB)<<"   za "<<tekstVektora(imena(baza))<<"\n"
             <<"C_N = "<<tekstVektora(s.cN)<<"   za "<<tekstVektora(imena(nebazne))<<"\n";
    if(!nebazne.empty()) ispisiMatricu("B^-1*N", s.BinvN, imena(nebazne), imena(baza));

    std::cout<<"\nx_B = B^-1*b ne zavisi od funkcije cilja, pa dopustivost ostaje.\n";
    ispisiOptimalnost(s);
    nastavi(s);
}

void SenzitivnaAnaliza::promijeniDesnuStranu() const{
    LpModel novi = polazno.model;
    Vektor b = novi.get_kB();
    std::cout<<"\nNove desne strane (Enter zadrzava staru vrijednost):\n";
    for(int i=0; i<brOgranicenja; i++) b[i] = procitajRazlomak("b" + std::to_string(i+1), b[i]);
    novi.seter_koefB(b);

    Stanje s = izracunaj(novi);
    std::cout<<"\nNovo b = "<<tekstVektora(s.b)<<"\n";
    ispisiMatricu("B^-1", s.Binv, {}, imena(baza));

    std::cout<<"\nC_N - C_B*B^-1*N ne zavisi od b, pa optimalnost ostaje.\n";
    ispisiDopustivost(s);
    nastavi(s);
}

void SenzitivnaAnaliza::promijeniOgranicenja() const{
    LpModel novi = polazno.model;
    Matrica a = novi.get_kAij();

    std::cout<<"\nKoje ogranicenje se mijenja?\n";
    std::vector<int> tip = novi.get_tipOgr();
    Vektor b = novi.get_kB();
    for(int i=0; i<brOgranicenja; i++)
        std::cout<<"  "<<i+1<<". "<<tekstIzraza(a[i])<<(tip[i] == -1 ? " <= " : tip[i] == 0 ? " = " : " >= ")<<b[i]<<"\n";
    std::cout<<"  "<<brOgranicenja+1<<". Sva ogranicenja\n";
    int izbor = procitajCijeli("Izbor: ", 1, brOgranicenja + 1);

    for(int i=0; i<brOgranicenja; i++){
        if(izbor != i+1 && izbor != brOgranicenja+1) continue;
        std::cout<<"\nOgranicenje "<<i+1<<" (Enter zadrzava staru vrijednost):\n";
        for(int j=0; j<brX; j++) a[i][j] = procitajRazlomak("Koeficijent uz x" + std::to_string(j+1), a[i][j]);
    }
    novi.seter_koefAij(a);

    std::cout<<"\nNovi problem:\n";
    novi.ispisiModel();

    std::string razlog;
    if(imaVjestackih()) razlog = "Polazni problem ima zavisne jednacine";
    Stanje s;
    if(razlog.empty()){
        s = izracunaj(novi);
        std::cout<<"\nZadrzavamo bazu x_B = "<<tekstVektora(imena(baza))<<".\n";
        if(s.B == polazno.B)
            std::cout<<"Promijenjene su samo kolone nebaznih varijabli, pa B i B^-1 ostaju isti.\n";
        else ispisiMatricu("Nova matrica B", s.B, imena(baza));
        if(!s.imaInverznu) razlog = "Nova matrica B nema inverznu matricu";
    }
    if(!razlog.empty()){
        std::cout<<"\n"<<razlog<<", pa se novi problem rjesava ispocetka:\n\n";
        novi.ispisiModel();
        rijesi(novi);
        return;
    }

    if(s.B != polazno.B) ispisiMatricu("Nova matrica B^-1", s.Binv, {}, imena(baza));
    if(!nebazne.empty()){
        ispisiMatricu("Nova matrica N", s.N, imena(nebazne));
        ispisiMatricu("B^-1*N", s.BinvN, imena(nebazne), imena(baza));
    }
    ispisiDopustivost(s);
    ispisiOptimalnost(s);
    nastavi(s);
}

void SenzitivnaAnaliza::dodajUslov() const{
    std::cout<<"\nNovi uslov:\n";
    Vektor a(brX);
    for(int j=0; j<brX; j++) a[j] = procitajRazlomak("Koeficijent uz x" + std::to_string(j+1) + ": ");
    int tip = procitajVrstu();
    Razlomak desno = procitajRazlomak("Slobodni clan: ");

    //kao kod dualnog simplexa: >= se mnozi sa -1, a = daje dva reda
    std::vector<int> znakovi;
    if(tip != 1) znakovi.push_back(1);
    if(tip != -1) znakovi.push_back(-1);

    Redovi r = redoviTablice(polazno);
    int stariRedovi = r.a.size();
    int novihRedova = znakovi.size();
    std::vector<std::string> ime(nazivi.begin(), nazivi.begin() + brKolona);

    std::cout<<"\nUslov "<<tekstIzraza(a)<<(tip == -1 ? " <= " : tip == 0 ? " = " : " >= ")<<desno
             <<" dodajemo u posljednju tablicu kao:\n";
    for(Vektor& red : r.a) red.resize(brKolona + novihRedova);
    for(int k=0; k<novihRedova; k++){
        Vektor red = a;
        for(Razlomak& x : red) x *= znakovi[k];
        ime.push_back(dopunskeU ? "u" + std::to_string(brKolona - brX + k + 1) : "x" + std::to_string(brKolona + k + 1));
        red.resize(brKolona + novihRedova);
        red[brKolona + k] = 1;
        r.a.push_back(red);
        r.b.push_back(desno * Razlomak(znakovi[k]));
        r.baza.push_back(brKolona + k);
        std::cout<<"  "<<tekstIzraza(red, ime)<<" = "<<r.b.back()<<(znakovi[k] == -1 ? "    (pomnozeno sa -1)" : "")<<"\n";
    }

    //bazne varijable u novim redovima moraju imati 0
    Redovi ocisceni = r;
    std::vector<int> ciscene;
    for(int i=0; i<stariRedovi; i++){
        if(r.a[stariRedovi][r.baza[i]] != 0) ciscene.push_back(r.baza[i]);
        for(int k=stariRedovi; k<stariRedovi+novihRedova; k++){
            Razlomak faktor = ocisceni.a[k][r.baza[i]];
            for(int j=0; j<brKolona+novihRedova; j++) ocisceni.a[k][j] -= faktor * r.a[i][j];
            ocisceni.b[k] -= faktor * r.b[i];
        }
    }

    std::string naslov = "Posljednja tablica sa novim uslovom:";
    if(!ciscene.empty()){
        Tablica prije(polazno.c, r.a, r.b, r.baza, ime);
        prije.ocistiCilj();
        std::cout<<"\n"<<naslov<<"\n\n";
        prije.ispisi();
        std::cout<<"\nKolone baznih varijabli koje nisu jedinicni vektori: ";
        int n = ciscene.size();
        for(int i=0; i<n; i++) std::cout<<(i ? ", " : "")<<nazivi[ciscene[i]];
        std::cout<<". Ponistavamo ih u novom redu.\n";
        naslov = "Tablica nakon ciscenja novog reda:";
    }

    bool zadovoljen = true;
    for(int k=stariRedovi; k<stariRedovi+novihRedova; k++) zadovoljen = zadovoljen && ocisceni.b[k] >= 0;
    if(zadovoljen) std::cout<<"\nPolazno rjesenje zadovoljava novi uslov, pa ostaje optimalno.\n";
    else std::cout<<"\nPolazno rjesenje ne zadovoljava novi uslov (b < 0 u novom redu).\n"
                  <<"Red Z je optimalan, pa nastavljamo dualnim simplexom.\n";

    Tablica t(polazno.c, ocisceni.a, ocisceni.b, ocisceni.baza, ime);
    t.ocistiCilj();
    DualniSimplex(t, maks).rijesi(naslov);
}

// ---------- Intervali ----------

void SenzitivnaAnaliza::intervaliCilja() const{
    const std::string znak = maks ? " <= " : " >= ";
    int m = baza.size(), n = nebazne.size();

    std::cout<<"\nBaza ostaje optimalna dok vazi C_N - C_B*B^-1*N"<<znak<<"0.\n\n"
             <<"C_B = "<<tekstVektora(polazno.cB)<<"   za "<<tekstVektora(imena(baza))<<"\n"
             <<"C_N = "<<tekstVektora(polazno.cN)<<"   za "<<tekstVektora(imena(nebazne))<<"\n";
    if(n > 0) ispisiMatricu("B^-1*N", polazno.BinvN, imena(nebazne), imena(baza));

    Vektor cBN = pomnozi(polazno.cB, polazno.BinvN);
    std::cout<<"\nC_B*B^-1*N = "<<tekstVektora(cBN)<<"\n"
             <<"\nMijenja se po jedan koeficijent, za d. Dopunske varijable nisu dio funkcije cilja.\n";

    for(int j=0; j<brX; j++){
        std::string broj = std::to_string(j+1), d = "d" + broj;
        std::cout<<"\nKoeficijent uz x"<<broj<<": c"<<broj<<" = "<<tekstLinearnog(polazno.c[j], 1, d)<<"\n";

        Interval interval;
        int red = 0;
        while(red < m && baza[red] != j) red++;

        if(red < m){ //bazna: mijenja se C_B, pa i svi elementi uslova
            std::vector<std::string> cB, uslov, uslovi;
            for(int i=0; i<m; i++) cB.push_back(tekstLinearnog(polazno.cB[i], i == red ? 1 : 0, d));
            for(int k=0; k<n; k++){
                Razlomak nagib = -polazno.BinvN[red][k];
                uslov.push_back(tekstLinearnog(polazno.uslov[k], nagib, d));
                if(nagib == 0) continue;
                //max: uslov + nagib*d <= 0, tj. -nagib*d >= uslov; min: nagib*d >= -uslov
                Interval jedan;
                jedan.ogranici(maks ? -nagib : nagib, maks ? polazno.uslov[k] : -polazno.uslov[k]);
                interval.ogranici(maks ? -nagib : nagib, maks ? polazno.uslov[k] : -polazno.uslov[k]);
                uslovi.push_back(jedan.tekst(d));
            }
            std::cout<<"  C_B = "<<tekstVektora(cB)<<"\n"
                     <<"  C_N - C_B*B^-1*N = "<<tekstVektora(uslov)<<znak<<"0\n";
            int broj = uslovi.size();
            for(int i=0; i<broj; i++) std::cout<<(i ? ", " : "  => ")<<uslovi[i];
            if(broj > 0) std::cout<<"\n";
        }
        else{ //nebazna: mijenja se samo njen element
            int k = 0;
            while(nebazne[k] != j) k++;
            interval.ogranici(maks ? -1 : 1, maks ? polazno.uslov[k] : -polazno.uslov[k]);
            std::cout<<"  C_N se mijenja samo uz x"<<broj<<": "<<tekstLinearnog(polazno.c[j], 1, d)
                     <<(cBN[k] < 0 ? " + " : " - ")<<(cBN[k] < 0 ? -cBN[k] : cBN[k])<<znak<<"0\n";
        }
        std::cout<<"  Interval: "<<interval.tekst(d);
        if(interval.imaDonju || interval.imaGornju)
            std::cout<<", tj. "<<interval.tekst("c" + broj, polazno.c[j]);
        std::cout<<"\n";
    }
}

Vektor SenzitivnaAnaliza::uticajB(int red) const{
    Vektor uticaj(brOgranicenja);
    int m = redovi.size();
    for(int k=0; k<m; k++)
        uticaj[redovi[k].ogranicenje] += polazno.Binv[red][k] * Razlomak(redovi[k].znak);
    return uticaj;
}

SenzitivnaAnaliza::Interval SenzitivnaAnaliza::intervalB(int ogranicenje, bool ispis) const{
    Interval interval;
    std::string d = "d" + std::to_string(ogranicenje+1);
    int m = baza.size();
    for(int i=0; i<m; i++){
        Razlomak k = uticajB(i)[ogranicenje];
        if(k == 0) continue;
        Interval jedan;
        jedan.ogranici(k, -polazno.xB[i]);
        interval.ogranici(k, -polazno.xB[i]);
        if(jeVjestacka(baza[i])){ //mora ostati tacno 0
            jedan.ogranici(-k, 0);
            interval.ogranici(-k, 0);
        }
        if(ispis) std::cout<<"  iz reda "<<nazivi[baza[i]]<<": "<<jedan.tekst(d)<<"\n";
    }
    return interval;
}

void SenzitivnaAnaliza::intervaliDesneStrane() const{
    std::vector<std::string> d = imenaPromjena(brOgranicenja);
    int m = baza.size();

    std::cout<<"\nNeka se bi promijeni za di. Baza ostaje optimalna dok vazi\n"
             <<"B^-1*(b + d) >= 0, tj. B^-1*d >= -x_B.\n";
    ispisiMatricu("B^-1", polazno.Binv, {}, imena(baza));

    bool pomnozenih = false;
    for(const RedOblika& red : redovi) pomnozenih = pomnozenih || red.znak == -1;
    if(pomnozenih)
        std::cout<<"\nZa ogranicenja pomnozena sa -1 mijenja se i predznak promjene, pa se svi di\n"
                 <<"odnose na slobodne clanove iz unesenog problema.\n";

    std::cout<<"\nSve promjene zajedno:\n";
    for(int i=0; i<m; i++){
        Vektor uticaj = uticajB(i);
        bool sveNule = true;
        for(const Razlomak& r : uticaj) sveNule = sveNule && r == 0;
        if(sveNule) continue;
        std::cout<<"  "<<tekstIzraza(uticaj, d)<<(jeVjestacka(baza[i]) ? " = " : " >= ")<<-polazno.xB[i]
                 <<"    (red "<<nazivi[baza[i]]<<")\n";
    }

    std::cout<<"\nMijenja se samo jedan slobodni clan (ostali di = 0):\n";
    Vektor b = polazno.model.get_kB();
    for(int i=0; i<brOgranicenja; i++){
        std::string ime = "b" + std::to_string(i+1);
        std::cout<<"\nSlobodni clan "<<ime<<" = "<<b[i]<<" (ogranicenje "<<i+1<<"):\n";
        Interval interval = intervalB(i, true);
        std::cout<<"  Interval: "<<interval.tekst(d[i]);
        if(interval.imaDonju || interval.imaGornju) std::cout<<", tj. "<<interval.tekst(ime, b[i]);
        std::cout<<"\n";
    }
    std::cout<<"\nUnutar intervala baza ostaje ista, ali se vrijednosti baznih varijabli mijenjaju.\n";
}

// ---------- Cijene u sjeni ----------

Vektor SenzitivnaAnaliza::cijeneUSjeni() const{
    Vektor poRedovima = pomnozi(polazno.cB, polazno.Binv);
    Vektor y(brOgranicenja);
    int m = redovi.size();
    for(int i=0; i<m; i++) y[redovi[i].ogranicenje] += poRedovima[i] * Razlomak(redovi[i].znak);
    return y;
}

void SenzitivnaAnaliza::ispisiCijeneUSjeni() const{
    LpModel model = polazno.model;
    Matrica a = model.get_kAij();
    Vektor b = model.get_kB(), y = cijeneUSjeni();
    std::vector<int> tip = model.get_tipOgr();

    Vektor x(brX);
    int m = baza.size();
    for(int i=0; i<m; i++)
        if(baza[i] < brX) x[baza[i]] = polazno.xB[i];

    std::cout<<"\nCijena u sjeni (dualna varijabla) yi pokazuje koliko se promijeni Z kad se bi poveca za 1.\n";
    ispisiMatricu("B^-1", polazno.Binv, {}, imena(baza));
    std::cout<<"\nC_B*B^-1 = "<<tekstVektora(polazno.cB)<<"*B^-1 = "<<tekstVektora(pomnozi(polazno.cB, polazno.Binv))<<"\n"
             <<"y = "<<tekstVektora(y)<<"\n";
    for(const RedOblika& red : redovi)
        if(red.znak == -1)
            std::cout<<"Ogranicenje "<<red.ogranicenje+1<<" je bilo pomnozeno sa -1, pa se i njegovom elementu mijenja predznak.\n";

    for(int i=0; i<brOgranicenja; i++){
        std::string broj = std::to_string(i+1);
        Interval interval = intervalB(i, false);
        std::cout<<"\ny"<<broj<<" = "<<y[i]<<"\n";

        Razlomak iskoristeno = pomnozi(a[i], x);
        if(iskoristeno != b[i])
            std::cout<<"  Ogranicenje "<<broj<<" nije na granici: lijeva strana je "<<iskoristeno
                     <<", a b"<<broj<<" = "<<b[i]<<".\n";
        if(interval.imaDonju && interval.imaGornju && interval.donja == interval.gornja){
            std::cout<<"  Pri svakoj promjeni b"<<broj<<" mijenja se i baza, pa se cijena ne moze koristiti.\n";
            continue;
        }
        if(y[i] == 0) std::cout<<"  Promjena b"<<broj<<" ne mijenja Z";
        else std::cout<<"  Kad se b"<<broj<<" poveca za 1, Z se "<<(y[i] > 0 ? "poveca" : "smanji")<<" za "
                      <<(y[i] > 0 ? y[i] : -y[i]);
        if(interval.imaDonju || interval.imaGornju)
            std::cout<<". Vazi za "<<interval.tekst("b" + broj, b[i]);
        std::cout<<".\n";
        if(y[i] != 0 && tip[i] == (maks ? 1 : -1))
            std::cout<<"  U dualu je ovo ogranicenje pomnozeno sa -1, pa je tamo y"<<broj<<" = "<<-y[i]<<".\n";
    }
    std::cout<<"\nProvjera: y*b = "<<tekstVektora(y)<<"*"<<tekstVektora(b)<<" = "<<pomnozi(y, b)
             <<", a Z = "<<polazno.Z<<".\n";
}

// ---------- Meni ----------

void SenzitivnaAnaliza::pokreni(){
    std::cout<<"\n========== Senzitivna analiza ==========\n";
    ispisiMatrice();

    while(true){
        std::cout<<"\n---------- Senzitivna analiza ----------\n"
                 <<"Svaka promjena krece od polaznog problema.\n"
                 <<"  1. Promijeni funkciju cilja\n"
                 <<"  2. Promijeni desnu stranu\n"
                 <<"  3. Promijeni koeficijente ogranicenja\n"
                 <<"  4. Dodaj novi uslov\n"
                 <<"  5. Intervali za funkciju cilja\n"
                 <<"  6. Intervali za desnu stranu\n"
                 <<"  7. Cijene u sjeni (dualne varijable)\n"
                 <<"  0. Povratak u glavni meni\n";
        int izbor = procitajCijeli("Izbor: ", 0, 7);

        //greska u jednoj promjeni ne prekida analizu
        try{
            if(izbor == 0) return;
            else if(izbor == 1) promijeniCilj();
            else if(izbor == 2) promijeniDesnuStranu();
            else if(izbor == 3) promijeniOgranicenja();
            else if(izbor == 4) dodajUslov();
            else if(izbor == 5) intervaliCilja();
            else if(izbor == 6) intervaliDesneStrane();
            else ispisiCijeneUSjeni();
        }
        catch(const std::exception& e){
            std::cout<<"\nGreska: "<<e.what()<<std::endl;
        }
    }
}
