# Day 8 — Exercises: Functions

Work inside `Day_008`, one folder per exercise (`Ex_1/`, `Ex_2/`…). **Type everything
yourself.**

Compile command:
```bash
g++ -std=c++20 -Wall -Wextra file.cpp -o file.exe
```
Every exercise must compile with **no warnings** (except Ex 4, where the warnings are the
point).

---

## Ex 1 — Your first functions (`void`)
Write these two functions, **above** `main`:
- `void printLine(int length)` prints `length` dashes (`-`), then a newline.
- `void printTitle(int level)` uses `printLine` to print a box like this:
  ```
  ------------
  LEVEL 3
  ------------
  ```
  The line is always 12 dashes long. (Yes: a function can call another function.)

In `main`, call `printTitle` for levels 1, 2 and 3, then `printLine(5)` and `printLine(0)`.
What does `printLine(0)` print? Is that what you'd expect?

## Ex 2 — Return values
Write these functions, and test each one from `main` by printing the results:

| Function | Returns | Tests → expected |
|---|---|---|
| `int square(int x)` | x times x | `square(7)` → 49, `square(-3)` → 9 |
| `int maxOf(int a, int b)` | the bigger one | `maxOf(3, 8)` → 8, `maxOf(8, 3)` → 8, `maxOf(5, 5)` → 5 |
| `int clamp(int value, int min, int max)` | value forced into min..max | `clamp(150, 0, 100)` → 100, `clamp(-20, 0, 100)` → 0, `clamp(42, 0, 100)` → 42 |

`clamp` is Unity's `Mathf.Clamp`. Write it **with early returns** (§5), and with no
`else`.

Then use `clamp` in a little health test: start with `int health = 80;` and apply
`+50` (a potion), then `-200` (a big hit), clamping to 0..100 each time. Print the health
after each step. Expected: `100`, then `0`.

## Ex 3 — Predict, then check
**Before running anything**, write your prediction for every line of output in NOTES.md.
Then type it, run it, and compare.

```cpp
#include <iostream>

int addTen(int x)
{
    x = x + 10;
    return x;
}

int triple(int x)
{
    std::cout << "[triple " << x << "] ";
    return x * 3;
}

void resetScore(int score)
{
    score = 0;
}

int main()
{
    int a = 5;
    addTen(a);
    std::cout << "A: " << a << "\n";

    a = addTen(a);
    std::cout << "B: " << a << "\n";

    int score = 99;
    resetScore(score);
    std::cout << "C: " << score << "\n";

    std::cout << "D: " << triple(addTen(1)) << "\n";

    int b = addTen(triple(2));
    std::cout << "E: " << b << "\n";
    return 0;
}
```
For each line you got wrong, explain why in NOTES. Also: the compiler gives **one warning**
for this program. Which line, and what is it trying to tell you?

## Ex 4 — Break it on purpose
Start from a working program with `int add(int a, int b)` and `void sayHello()`, and make
one mistake at a time. For each, write the **exact** error or warning in NOTES, then fix it.
1. Move `sayHello` **below** `main` (keep the call in `main`). Then fix it **without**
   moving it back: use a declaration.
2. Call `add(2)`, and then `add(2, 3, 4)`.
3. Write `int x = sayHello();`.
4. Write `sayHello;` (no parentheses). Does the program still compile? Does "Hello!" print?
5. Write `int sign(int x)` that returns `1` for positive and `-1` for negative, but **forget
   the case for 0**. Read the warning. Then print `sign(5)`, `sign(-5)` and `sign(0)`. What
   happens when you run it? (Write down the exit code. In PowerShell: `echo $LASTEXITCODE`.)

Which of these five are **errors** (no `.exe` is made) and which are only **warnings** (it
compiles anyway)? Which warning was the most dangerous?

## Ex 5 — `bool` functions
Write:
- `bool isEven(int n)`, in **one** line inside the body (hint: `%` from Day 4, and return
  the comparison directly).
- `bool isInRange(int value, int min, int max)`.
- `bool isPrime(int n)`: a prime is a number above 1 that can only be divided evenly by 1 and
  itself. Use a loop that tries every divisor from 2 upwards, and `return false` the moment
  one divides evenly. Numbers below 2 are not prime.

Then in `main`, use `isPrime` in a loop to print every prime from 1 to 50. Expected:
```
2 3 5 7 11 13 17 19 23 29 31 37 41 43 47
```
Bonus thought: if `n` isn't divisible by anything up to its square root, it's prime. Can you
make the loop stop earlier using `d * d <= n`? Why does that work?

## Ex 6 — The payoff: refactor your Day 7 game
Copy your finished `Day_007/Game/guess.cpp` to `Day_008/Ex_6/guess_functions.cpp`, then
split it into functions:

1. `int readNumber(int min, int max)`, from lesson §9. Use it for **both** the difficulty
   and the guess, so no `cin.clear()` / `cin.ignore()` is left in `main`.
2. `void printMenu()` prints the difficulty menu.
3. `int playRound(int secret, int maxNumber, int maxTries)` plays **one** game: the whole
   guess loop. It returns the number of guesses used if the player won, or **0** if they
   lost (the caller then prints the "out of tries" message, or let `playRound` do it: your
   choice, but write down why).

The random generator and the secret **stay in `main`** for now (passing a generator to a
function needs Day 17).

When you're done, `main` should be short enough to read in a few seconds. Run the Day 7
testing checklist again: everything must still work exactly as before. That's what
**refactoring** means: same behaviour, better structure.

## Ex 7 (bonus) — Look underneath
Compile the `add` program from lesson §7 to assembly:
```bash
g++ -std=c++20 -O0 -S add.cpp -o add.s
```
Open `add.s` and find:
1. the two lines in `main` that put the arguments into `ecx` and `edx`,
2. the `call`,
3. the line in `main` that picks up the result from `eax`,
4. the `ret` at the end of `add`.

Then change `add` to take **five** parameters (`a + b + c + d + e`), call it with
`1, 2, 3, 4, 5`, and compile to assembly again. Which registers do the first four arguments
use? Where does the **fifth** one go? (Look for the `5` in `main`.)

Finally, compile the five-parameter version normally, run it, and print the exit code:
`return result;` from `main` becomes the program's exit code (Day 1). What do you expect?

---

When you're done, fill in `NOTES.md` and tell me **"review Day 8"**.
