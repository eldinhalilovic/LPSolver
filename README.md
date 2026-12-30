# LPSolver

**Bosanski** | [English](README.en.md)

Konzolni program u C++-u koji rješava probleme linearnog programiranja **korak po korak, kao na papiru**. Poslije svake iteracije ispiše simplex tablicu, varijablu koja ulazi u bazu, varijablu koja izlazi i pivot element.

Namijenjen je studentima operacionih istraživanja za provjeru ručno urađenih zadataka. Zato računa s tačnim razlomcima: rezultat je `7/3`, a ne `2.33333`.

## Šta program može

| Mogućnost | Opis |
|---|---|
| Simplex metoda | za `max` i `min` probleme |
| Dvofazna metoda | kad postoje ograničenja `>=` ili `=` |
| Metoda velikog M | druga mogućnost za iste probleme |
| Dualni simplex | kad je red Z optimalan, a neki `b` negativan |
| Pisanje duala | od primala napiše dual, uz kratka objašnjenja (ne rješava ga) |
| Senzitivna analiza | promjene problema poslije rješavanja, intervali i cijene u sjeni |

Program sam prepozna koje se metode mogu primijeniti. Ako ih ima više, pita koju želiš. Javlja i kad je rješenje neograničeno, degenerisano ili višestruko i kad dopustivih rješenja nema.

## Pokretanje

Potreban je samo C++ kompajler sa podrškom za C++14. Dodatnih biblioteka nema.

Prvo preuzmi projekat:

```
git clone https://github.com/eldinhalilovic/LPSolver.git
cd LPSolver
```

### Kompajler iz terminala (VS Code ili bilo koji IDE)

1. Provjeri da li imaš `g++`:

   ```
   g++ --version
   ```

   Ako komanda nije pronađena, na Windowsu instaliraj MinGW-w64 (npr. preko [MSYS2](https://www.msys2.org/)) i dodaj njegov `bin` folder u `PATH`.

2. U folderu projekta kompajliraj sve `.cpp` fajlove zajedno:

   ```
   g++ -std=c++14 *.cpp -o LPSolver.exe
   ```

   Iza `-o` stoji ime programa koji nastaje.

3. Pokreni ga:

   ```
   ./LPSolver.exe
   ```

U VS Codeu otvori folder projekta (**File > Open Folder**), zatim terminal (**Terminal > New Terminal**) i ukucaj iste komande.

> **Napomena:** koristi `g++`, ne `gcc`, jer `gcc` ne povezuje C++ biblioteku. Dugme **Run** u VS Codeu obično kompajlira samo otvoreni fajl, pa javlja `undefined reference`. Zato koristi komandu iznad.

### Code::Blocks

1. Otvori `LPSolver.cbp`.
2. Klikni **Build > Build and run** (F9).

### Visual Studio

1. Napravi novi projekat tipa **Empty Project** (C++).
2. Desni klik na projekat, **Add > Existing Item**, pa izaberi sve `.cpp` i `.h` fajlove.
3. Pokreni sa Ctrl+F5.

Može i bez projekta, iz **Developer Command Prompt for VS**:

```
cl /EHsc *.cpp /Fe:LPSolver.exe
```

## Korištenje

Po pokretanju se otvara meni:

```
========== LPSolver ==========
  1. Rucni unos
  2. Napisi dual
  3. Senzitivna analiza
  4. Simplex metod, max
  ...
  0. Izlaz
Izbor:
```

- **1, 2 i 3** traže da uneseš svoj problem.
- **Od 4 nadalje** su gotovi primjeri. Najlakše je početi od njih.

### Unos problema

Program redom pita za broj varijabli, broj ograničenja (do 20), `max` ili `min`, koeficijente funkcije cilja, pa za svako ograničenje koeficijente, znak (`<=`, `=`, `>=`) i slobodni član.

- Brojevi se unose kao `5`, `-7/3`, `2.5` ili `2,5`.
- Ako varijable nema u ograničenju, unesi `0`.
- Uslovi `xi >= 0` se podrazumijevaju. Neograničene varijable podržane su samo kod pisanja duala.

Na kraju se model ispiše da ga provjeriš. Ako nije dobar, odgovori sa `n` i unesi ga ponovo.

### Primjer

Problem:

```
maxZ = 2x1 + 3x2
  - x1 + x2 <= 5
  x1 + 3x2 <= 35
  x1 <= 20
xi >= 0, i = 1, 2.
```

Početna tablica i prvi korak:

```
Pocetna tablica:

     Z  || x1 | x2  | x3 | x4 | x5 || b
    ----++----+-----+----+----+----++----
     -1 || 2  |  3  | 0  | 0  | 0  || 0
    ----++----+-----+----+----+----++----
 x3  0  || -1 | [1] | 1  | 0  | 0  || 5
    ----++----+-----+----+----+----++----
 x4  0  || 1  |  3  | 0  | 1  | 0  || 35
    ----++----+-----+----+----+----++----
 x5  0  || 1  |  0  | 0  | 0  | 1  || 20
    ----++----+-----+----+----+----++----

Ulazi u bazu:   x2  (najveci pozitivan koeficijent u redu Z: 3)
Izlazi iz baze: x3  (najmanji kolicnik: 5)
Pivot element:  1  (red x3, kolona x2)
```

Poslije preostalih iteracija:

```
Optimalno rjesenje:
  x1 = 20
  x2 = 5
  x3 = 20
  x4 = 0
  x5 = 0
  maxZ = 55
```

### Kako čitati tablicu

- Pivot element je u uglastim zagradama, npr. `[1]`.
- Lijevo od svakog reda je bazna varijabla.
- U redu Z desno stoji `-Z`, pa se na kraju znak mijenja.
- `x3`, `x4`, ... su dopunske i viškovne varijable, a u dualnom simplexu se dopunske zovu `u1`, `u2`, ...
- Vještačke varijable su `y1`, `y2`, ... u dvofaznoj metodi, a kod velikog M nastavljaju niz `x`.
- Ako je tablica šira od prozora, ostatak kolona ispisuje se ispod nje. U širem prozoru stane više kolona.

### Senzitivna analiza

Kad se problem riješi, može se ispitati šta se dešava ako se nešto promijeni:

| Izbor | Šta radi |
|---|---|
| 1 | nova funkcija cilja |
| 2 | nova desna strana |
| 3 | novi koeficijenti jednog ili svih ograničenja |
| 4 | novi uslov |
| 5 | intervali za koeficijente funkcije cilja |
| 6 | intervali za desnu stranu |
| 7 | cijene u sjeni (dualne varijable) |

Svaka promjena kreće od polaznog problema. Program provjeri dopustivost i optimalnost, pa nastavi od posljednje tablice kad god je to moguće.

## Struktura koda

| Fajlovi | Sadržaj |
|---|---|
| `main.cpp` | glavni meni |
| `unos` | ručni unos i provjera unosa |
| `primjeri` | gotovi primjeri |
| `lpmodel` | podaci o problemu i njihov ispis |
| `rjesavac` | izbor metode i pokretanje rješavanja |
| `standardni_oblik` | dodavanje dopunskih, viškovnih i vještačkih varijabli |
| `table` | simplex tablica: podaci, pivotiranje i ispis |
| `simplex`, `dvofazna`, `velikom`, `dualni` | metode rješavanja |
| `dual` | pisanje duala |
| `senzitivna` | senzitivna analiza |
| `matrica` | množenje, inverzna matrica i ispis matrica |
| `razlomak` | tačno računanje s razlomcima |

Svaki naziv osim `main.cpp` ima `.h` i `.cpp` fajl.

Tok programa: unos ili gotov primjer → `LpModel` → izbor metode → standardni oblik → `Tablica` → iteracije → rješenje.

### Dodavanje svog primjera

U `primjeri.cpp` dodaj novi unos u listu i primjer će se sam pojaviti u meniju:

```cpp
{"Moj primjer, max",
 napravi("max", {2, 3}, {{-1, 1}, {1, 3}, {1, 0}}, {5, 35, 20})},
```

Redom se navode funkcija cilja, koeficijenti ograničenja i slobodni članovi. Bez dodatnog argumenta sva ograničenja su `<=`. Ostale vrste zadaju se na kraju, npr. `{1, 0, -1}` znači `>=`, `=`, `<=`.

## Ograničenja

- Problemi s neograničenim varijablama se ne rješavaju, za njih se samo piše dual.
- Kod višestrukog rješenja program to javi, ali ispiše samo jedno.
- Ako simplex kod degeneracije počne kružiti, program se zaustavi poslije 100 iteracija.
- Vrlo veliki brojevi mogu prekoračiti opseg. Program tada javi grešku umjesto da da pogrešan rezultat.

## Licenca

Projekat je pod MIT licencom, pogledaj [LICENSE](LICENSE).
