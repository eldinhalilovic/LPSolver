#include <iostream>
#include <string>
#include <stdexcept>
#include "standardni_oblik.h"

StandardniOblik napraviStandardniOblik(LpModel& lp){
    lp.provjeriDimenzije();
    if(lp.imaNeogranicenih())
        throw std::invalid_argument("Rjesavanje sa varijablama neogranicenim po znaku nije podrzano!");

    StandardniOblik s;
    s.matrica = lp.get_kAij();
    s.b = lp.get_kB();
    std::vector<int> tip = lp.get_tipOgr();

    int m = s.matrica.size();
    int n = lp.get_kZ().size();

    // 1. korak: slobodni clanovi moraju biti >= 0
    for(int i=0; i<m; i++){
        if(s.b[i] >= 0) continue;

        for(auto& element : s.matrica[i]) element = -element;
        s.b[i] = -s.b[i];
        tip[i] = -tip[i]; //<= postaje >= i obrnuto, = ostaje
        s.pomnozeni.push_back(i);
    }

    // 2. korak: redni brojevi dodanih varijabli
    int sljedeca = n;
    std::vector<int> dodatna(m, -1), vjestacka(m, -1);

    for(int i=0; i<m; i++){
        if(tip[i] == -1) s.dopunske.push_back(dodatna[i] = sljedeca++);
        else if(tip[i] == 1) s.viskovne.push_back(dodatna[i] = sljedeca++);
    }
    for(int i=0; i<m; i++){
        if(tip[i] != -1) s.vjestacke.push_back(vjestacka[i] = sljedeca++);
    }

    // 3. korak: nove kolone i pocetna baza
    for(int i=0; i<m; i++){
        s.matrica[i].resize(sljedeca);
        if(dodatna[i] != -1) s.matrica[i][dodatna[i]] = (tip[i] == -1) ? 1 : -1;
        if(vjestacka[i] != -1) s.matrica[i][vjestacka[i]] = 1;

        s.baza.push_back(vjestacka[i] != -1 ? vjestacka[i] : dodatna[i]);
    }
    return s;
}

StandardniOblik napraviDualniOblik(LpModel& lp){
    lp.provjeriDimenzije();

    StandardniOblik s;
    s.matrica = lp.get_kAij();
    s.b = lp.get_kB();

    int m = s.matrica.size();
    int n = lp.get_kZ().size();
    s.brOriginalnihZaU = n;

    for(int i=0; i<m; i++){
        s.matrica[i].resize(n + m);
        s.matrica[i][n + i] = 1;
        s.dopunske.push_back(n + i);
        s.baza.push_back(n + i);
    }
    return s;
}

std::vector<std::string> StandardniOblik::nazivi(bool vjestackeY) const{
    int brKolona = matrica[0].size();
    int brX = brKolona - vjestacke.size(); //vjestacke su na kraju

    std::vector<std::string> imena;
    for(int j=0; j<brKolona; j++){
        if(brOriginalnihZaU != -1 && j >= brOriginalnihZaU)
            imena.push_back("u" + std::to_string(j-brOriginalnihZaU+1));
        else if(j < brX || !vjestackeY) imena.push_back("x" + std::to_string(j+1));
        else imena.push_back("y" + std::to_string(j-brX+1));
    }
    return imena;
}

// Ispisuje npr. "Dopunske varijable: x3, x4"
static void ispisiListu(const std::string& naslov, const std::vector<int>& indeksi,
                        const std::vector<std::string>& imena){
    if(indeksi.empty()) return;

    std::cout<<naslov;
    int n = indeksi.size();
    for(int i=0; i<n; i++)
        std::cout<<(i ? ", " : "")<<imena[indeksi[i]];
    std::cout<<std::endl;
}

void StandardniOblik::ispisi(LpModel& lp, bool vjestackeY) const{
    std::vector<std::string> imena = nazivi(vjestackeY);

    std::cout<<"\nStandardni oblik:\n\n";

    for(int i : pomnozeni)
        std::cout<<"Ogranicenje "<<i+1<<" je pomnozeno sa -1 jer je slobodni clan bio negativan.\n";

    std::cout<<(lp.get_tipZx() ? "maxZ = " : "minZ = ");
    ispisiIzraz(lp.get_kZ());
    std::cout<<std::endl;

    int m = matrica.size();
    for(int i=0; i<m; i++){
        std::cout<<"  ";
        ispisiIzraz(matrica[i], imena);
        std::cout<<" = "<<b[i]<<std::endl;
    }
    int brX = imena.size() - (vjestackeY ? vjestacke.size() : 0);
    if(brOriginalnihZaU != -1){
        brX = brOriginalnihZaU;
        std::cout<<"ui >= 0, i = 1, ..., "<<dopunske.size()<<".\n";
    }
    std::cout<<"xi >= 0, i = 1, ..., "<<brX<<".\n";
    if(vjestackeY && !vjestacke.empty()) std::cout<<"yi >= 0, i = 1, ..., "<<vjestacke.size()<<".\n";
    std::cout<<std::endl;

    ispisiListu("Dopunske varijable:  ", dopunske, imena);
    ispisiListu("Viskovne varijable:  ", viskovne, imena);
    ispisiListu("Vjestacke varijable: ", vjestacke, imena);
}
