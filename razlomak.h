#ifndef RAZLOMAK_H
#define RAZLOMAK_H

#include <iostream>
#include <type_traits>

// Tacan razlomak. Uvijek je skracen, a nazivnik je uvijek pozitivan.
class Razlomak{

    long long br; //brojnik
    long long naz; //nazivnik

public:
    Razlomak(long long brojnik = 0, long long nazivnik = 1);

    // Zabranjeno pravljenje iz double/float, da se npr. 2.5 ne bi tiho pretvorilo u 2.
    // Decimalni broj napisati kao razlomak: Razlomak(5, 2)
    template<class T, class = typename std::enable_if<std::is_floating_point<T>::value>::type>
    Razlomak(T) = delete;

    long long brojnik() const { return br; }
    long long nazivnik() const { return naz; }

    Razlomak operator-() const;

    Razlomak& operator+=(const Razlomak&);
    Razlomak& operator-=(const Razlomak&);
    Razlomak& operator*=(const Razlomak&);
    Razlomak& operator/=(const Razlomak&);
};

Razlomak operator+(Razlomak, const Razlomak&);
Razlomak operator-(Razlomak, const Razlomak&);
Razlomak operator*(Razlomak, const Razlomak&);
Razlomak operator/(Razlomak, const Razlomak&);

bool operator==(const Razlomak&, const Razlomak&);
bool operator!=(const Razlomak&, const Razlomak&);
bool operator<(const Razlomak&, const Razlomak&);
bool operator>(const Razlomak&, const Razlomak&);
bool operator<=(const Razlomak&, const Razlomak&);
bool operator>=(const Razlomak&, const Razlomak&);

std::ostream& operator<<(std::ostream&, const Razlomak&); //ispisuje "5" ili "-1/3"
std::istream& operator>>(std::istream&, Razlomak&); //prihvata "5", "-7/3", "2.5" i "2,5"

#endif // RAZLOMAK_H
