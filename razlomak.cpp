#include "razlomak.h"
#include <climits>
#include <stdexcept>
#include <string>

// Najveci zajednicki djelilac (Euklidov algoritam)
static long long nzd(long long a, long long b){
    if(a < 0) a = -a;
    if(b < 0) b = -b;
    while(b != 0){
        long long ostatak = a % b;
        a = b;
        b = ostatak;
    }
    return a;
}

// Mnozenje i sabiranje koji bacaju gresku umjesto da tiho daju pogresan rezultat
static long long pomnozi(long long a, long long b){
    //LLONG_MIN se ne moze pretvoriti u pozitivan broj
    bool prevelik = a == LLONG_MIN || b == LLONG_MIN;
    if(!prevelik && b != 0) prevelik = (a < 0 ? -a : a) > LLONG_MAX / (b < 0 ? -b : b);
    if(prevelik) throw std::overflow_error("Brojevi su preveliki za racunanje s razlomcima!");
    return a * b;
}

static long long saberi(long long a, long long b){
    if(b > 0 ? a > LLONG_MAX - b : a < LLONG_MIN - b)
        throw std::overflow_error("Brojevi su preveliki za racunanje s razlomcima!");
    return a + b;
}

Razlomak::Razlomak(long long brojnik, long long nazivnik) : br(brojnik), naz(nazivnik){
    if(naz == 0) throw std::invalid_argument("Nazivnik ne moze biti nula!");
    if(br == LLONG_MIN || naz == LLONG_MIN)
        throw std::overflow_error("Brojevi su preveliki za racunanje s razlomcima!");

    if(naz < 0){
        br = -br;
        naz = -naz;
    }
    long long d = nzd(br, naz);
    br /= d;
    naz /= d;
}

Razlomak Razlomak::operator-() const{
    return Razlomak(-br, naz);
}

Razlomak& Razlomak::operator+=(const Razlomak& o){
    long long d = nzd(naz, o.naz); //manji medjurezultati
    long long brojnik = saberi(pomnozi(br, o.naz / d), pomnozi(o.br, naz / d));
    long long nazivnik = pomnozi(naz, o.naz / d);
    return *this = Razlomak(brojnik, nazivnik);
}

Razlomak& Razlomak::operator-=(const Razlomak& o){
    return *this += -o;
}

Razlomak& Razlomak::operator*=(const Razlomak& o){
    long long d1 = nzd(br, o.naz); //unakrsno skracivanje prije mnozenja
    long long d2 = nzd(o.br, naz);
    long long brojnik = pomnozi(br / d1, o.br / d2);
    long long nazivnik = pomnozi(naz / d2, o.naz / d1);
    return *this = Razlomak(brojnik, nazivnik);
}

Razlomak& Razlomak::operator/=(const Razlomak& o){
    if(o.br == 0) throw std::invalid_argument("Dijeljenje s nulom!");
    return *this *= Razlomak(o.naz, o.br);
}

Razlomak operator+(Razlomak a, const Razlomak& b){ return a += b; }
Razlomak operator-(Razlomak a, const Razlomak& b){ return a -= b; }
Razlomak operator*(Razlomak a, const Razlomak& b){ return a *= b; }
Razlomak operator/(Razlomak a, const Razlomak& b){ return a /= b; }

bool operator==(const Razlomak& a, const Razlomak& b){
    return a.brojnik() == b.brojnik() && a.nazivnik() == b.nazivnik();
}
bool operator!=(const Razlomak& a, const Razlomak& b){ return !(a == b); }
bool operator<(const Razlomak& a, const Razlomak& b){
    return pomnozi(a.brojnik(), b.nazivnik()) < pomnozi(b.brojnik(), a.nazivnik());
}
bool operator>(const Razlomak& a, const Razlomak& b){ return b < a; }
bool operator<=(const Razlomak& a, const Razlomak& b){ return !(b < a); }
bool operator>=(const Razlomak& a, const Razlomak& b){ return !(a < b); }

std::ostream& operator<<(std::ostream& out, const Razlomak& r){
    //prvo se sklopi cijeli tekst, da std::setw vazi za citav razlomak
    std::string s = std::to_string(r.brojnik());
    if(r.nazivnik() != 1) s += "/" + std::to_string(r.nazivnik());
    return out << s;
}

// Pretvara niz cifara u broj. Vraca false ako tekst nije niz cifara ili je predug.
static bool procitajCifre(const std::string& s, long long& broj){
    if(s.empty() || s.size() > 18) return false;
    broj = 0;
    for(char c : s){
        if(c < '0' || c > '9') return false;
        broj = broj * 10 + (c - '0');
    }
    return true;
}

std::istream& operator>>(std::istream& in, Razlomak& r){
    std::string s;
    if(!(in >> s)) return in;

    bool negativan = s[0] == '-';
    if(s[0] == '-' || s[0] == '+') s.erase(0, 1);

    long long brojnik = 0, nazivnik = 1;
    bool ispravno;
    std::size_t p = s.find_first_of("/.,");

    if(p == std::string::npos){
        ispravno = procitajCifre(s, brojnik);
    }
    else if(s[p] == '/'){
        ispravno = procitajCifre(s.substr(0, p), brojnik)
                && procitajCifre(s.substr(p + 1), nazivnik)
                && nazivnik != 0;
    }
    else{ //decimalni broj: 2.5 -> 25/10
        std::string decimale = s.substr(p + 1);
        ispravno = p > 0 && !decimale.empty()
                && procitajCifre(s.substr(0, p) + decimale, brojnik);
        if(ispravno)
            for(int i = 0, n = decimale.size(); i < n; i++) nazivnik *= 10;
    }

    if(!ispravno){
        in.setstate(std::ios::failbit);
        return in;
    }
    r = Razlomak(negativan ? -brojnik : brojnik, nazivnik);
    return in;
}
