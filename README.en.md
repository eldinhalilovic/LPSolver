# LPSolver

[Bosanski](README.md) | **English**

A C++ console program that solves linear programming problems **step by step, the way you would on paper**. After every iteration it prints the simplex tableau, the entering variable, the leaving variable and the pivot element.

It is meant for operations research students who want to check problems they solved by hand. That is why it uses exact fractions: the result is `7/3`, not `2.33333`.

> **Note:** the program's menus and messages are in Bosnian. The [glossary](#glossary) below translates the ones you will see most often.

## Features

| Feature | Description |
|---|---|
| Simplex method | for `max` and `min` problems |
| Two-phase method | when there are `>=` or `=` constraints |
| Big M method | an alternative for the same problems |
| Dual simplex method | when the Z row is optimal but some `b` is negative |
| Writing the dual | builds the dual from the primal, with short explanations (does not solve it) |
| Sensitivity analysis | changes to a solved problem, ranges and shadow prices |

The program works out which methods can be applied. If there is more than one, it asks which you want. It also tells you when a problem is unbounded, infeasible or degenerate, or has multiple optimal solutions.

## Getting started

All you need is a C++ compiler with C++14 support. There are no other dependencies.

First, get the project:

```
git clone https://github.com/eldinhalilovic/LPSolver.git
cd LPSolver
```

### Compiler from a terminal (VS Code or any IDE)

1. Check that you have `g++`:

   ```
   g++ --version
   ```

   If the command is not found, on Windows install MinGW-w64 (for example through [MSYS2](https://www.msys2.org/)) and add its `bin` folder to `PATH`.

2. In the project folder, compile all `.cpp` files together:

   ```
   g++ -std=c++14 *.cpp -o LPSolver.exe
   ```

   The name after `-o` is the name of the resulting program.

3. Run it:

   ```
   ./LPSolver.exe
   ```

In VS Code, open the project folder (**File > Open Folder**), then a terminal (**Terminal > New Terminal**), and type the same commands.

> **Note:** use `g++`, not `gcc`, because `gcc` does not link the C++ library. The **Run** button in VS Code usually compiles only the open file and fails with `undefined reference`, so use the command above instead.

### Code::Blocks

1. Open `LPSolver.cbp`.
2. Click **Build > Build and run** (F9).

### Visual Studio

1. Create a new C++ **Empty Project**.
2. Right-click the project, choose **Add > Existing Item**, and select all `.cpp` and `.h` files.
3. Run it with Ctrl+F5.

You can also skip the project and use the **Developer Command Prompt for VS**:

```
cl /EHsc *.cpp /Fe:LPSolver.exe
```

## Usage

The program starts with a menu:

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

- **1** (manual input), **2** (write the dual) and **3** (sensitivity analysis) ask you to enter your own problem.
- **4 and up** are built-in examples. They are the easiest place to start.
- **0** exits.

### Entering a problem

The program asks for the number of variables, the number of constraints (up to 20), `max` or `min` and the objective coefficients. Then, for each constraint, it asks for the coefficients, the sign (`<=`, `=`, `>=`) and the right-hand side.

- Numbers can be entered as `5`, `-7/3`, `2.5` or `2,5`.
- If a variable does not appear in a constraint, enter `0`.
- `xi >= 0` is assumed. Variables unrestricted in sign are supported only when writing the dual.

At the end the model is printed so you can check it. Answer `d` (yes) to continue or `n` (no) to enter it again.

### Example

Problem:

```
maxZ = 2x1 + 3x2
  - x1 + x2 <= 5
  x1 + 3x2 <= 35
  x1 <= 20
xi >= 0, i = 1, 2.
```

Initial tableau and first step:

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

After the remaining iterations:

```
Optimalno rjesenje:
  x1 = 20
  x2 = 5
  x3 = 20
  x4 = 0
  x5 = 0
  maxZ = 55
```

### Reading the tableau

- The pivot element is in square brackets, for example `[1]`.
- The basic variable is shown to the left of each row.
- The right-hand side of the Z row holds `-Z`, so the sign is flipped at the end.
- `x3`, `x4`, ... are slack and surplus variables. In the dual simplex method the slacks are named `u1`, `u2`, ...
- Artificial variables are `y1`, `y2`, ... in the two-phase method. In the Big M method they continue the `x` numbering.
- If a tableau is wider than the window, the remaining columns are printed below it. A wider window fits more columns.

### Sensitivity analysis

Once a problem is solved, you can see what happens when something changes:

| Choice | What it does |
|---|---|
| 1 | new objective function |
| 2 | new right-hand side |
| 3 | new coefficients in one or all constraints |
| 4 | new constraint |
| 5 | ranges for the objective coefficients |
| 6 | ranges for the right-hand side |
| 7 | shadow prices (dual variables) |
| 0 | back to the main menu |

Every change starts from the original problem. The program checks feasibility and optimality, then continues from the last tableau whenever it can.

## Glossary

| Program output | English |
|---|---|
| `Izbor` | choice |
| `Standardni oblik` | standard form |
| `Dopunske varijable` | slack variables |
| `Pocetna tablica` | initial tableau |
| `Tablica nakon 1. iteracije` | tableau after iteration 1 |
| `Ulazi u bazu` | entering variable |
| `Izlazi iz baze` | leaving variable |
| `najmanji kolicnik` | minimum ratio |
| `Optimalno rjesenje` | optimal solution |
| `Rjesenje je neograniceno` | the problem is unbounded |
| `nema dopustivih rjesenja` | no feasible solution |
| `Rjesenje je degenerisano` | the solution is degenerate |
| `Visestruko rjesenje` | multiple optimal solutions |
| `Uslov dopustivosti` | feasibility condition |
| `Uslov optimalnosti` | optimality condition |
| `Cijene u sjeni` | shadow prices |
| `Nepravilan unos` | invalid input |
| `Greska` | error |

## Code structure

File and class names are also in Bosnian.

| Files | Contents |
|---|---|
| `main.cpp` | main menu |
| `unos` | manual input and validation |
| `primjeri` | built-in examples |
| `lpmodel` | problem data and printing |
| `rjesavac` | choosing and running a method |
| `standardni_oblik` | adding slack, surplus and artificial variables |
| `table` | simplex tableau: data, pivoting and printing |
| `simplex`, `dvofazna`, `velikom`, `dualni` | simplex, two-phase, Big M and dual simplex methods |
| `dual` | writing the dual |
| `senzitivna` | sensitivity analysis |
| `matrica` | matrix multiplication, inverse and printing |
| `razlomak` | exact fraction arithmetic |

Every name except `main.cpp` has both a `.h` and a `.cpp` file.

Program flow: input or built-in example → `LpModel` → method choice → standard form → `Tablica` (tableau) → iterations → solution.

### Adding your own example

Add an entry to the list in `primjeri.cpp` and it will show up in the menu:

```cpp
{"My example, max",
 napravi("max", {2, 3}, {{-1, 1}, {1, 3}, {1, 0}}, {5, 35, 20})},
```

The arguments are the objective function, the constraint coefficients and the right-hand sides, in that order. By default every constraint is `<=`. Other types go at the end, for example `{1, 0, -1}` means `>=`, `=`, `<=`.

## Limitations

- Problems with variables unrestricted in sign are not solved. The program can only write their dual.
- When there are multiple optimal solutions, the program says so but prints only one.
- If the simplex method starts cycling on a degenerate problem, the program stops after 100 iterations.
- Very large numbers can overflow. In that case the program reports an error instead of giving a wrong result.

## License

This project is under the MIT License, see [LICENSE](LICENSE).
