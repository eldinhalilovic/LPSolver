#include <iostream>
#include <string>
#include "standardni_oblik.h"

StandardniOblik napraviStandardniOblik(LpModel& lp){
    lp.provjeriDimenzije();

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

// Ispisuje npr. "Dopunske varijable: x3, x4"
static void ispisiListu(const std::string& naslov, const std::vector<int>& indeksi){
    if(indeksi.empty()) return;

    std::cout<<naslov;
    int n = indeksi.size();
    for(int i=0; i<n; i++)
        std::cout<<(i ? ", " : "")<<"x"<<indeksi[i]+1;
    std::cout<<std::endl;
}

void StandardniOblik::ispisi(LpModel& lp) const{
    std::cout<<"\nStandardni oblik:\n\n";

    for(int i : pomnozeni)
        std::cout<<"Ogranicenje "<<i+1<<" je pomnozeno sa -1 jer je slobodni clan bio negativan.\n";

    std::cout<<(lp.get_tipZx() ? "maxZ = " : "minZ = ");
    ispisiIzraz(lp.get_kZ());
    std::cout<<std::endl;

    int m = matrica.size();
    for(int i=0; i<m; i++){
        std::cout<<"  ";
        ispisiIzraz(matrica[i]);
        std::cout<<" = "<<b[i]<<std::endl;
    }
    std::cout<<"xi >= 0, i = 1, ..., "<<matrica[0].size()<<".\n\n";

    ispisiListu("Dopunske varijable:  ", dopunske);
    ispisiListu("Viskovne varijable:  ", viskovne);
    ispisiListu("Vjestacke varijable: ", vjestacke);
}
