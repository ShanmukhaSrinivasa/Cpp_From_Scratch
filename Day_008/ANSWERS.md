# Day 8 — Answers & Revision Sheet (Functions)

Every program, output and message on this page was compiled and run with
`g++ -std=c++20 -Wall -Wextra` on your MinGW g++ 16.1.

---

## 60-second summary

- A **function** is a named block of code. **Defining** it runs nothing. **Calling** it
  (`name(...)`) jumps in, runs the body, and comes back to the line after the call.
- **Return type** = what comes back (`int`, `bool`…), or `void` for nothing.
- **Parameters** are the variables in the definition; **arguments** are the values in the
  call, matched **by position**.
- **Pass by value:** a parameter is a **copy**. Changing it never changes the caller's
  variable. To get a result out: `health = heal(health, 50);`.
- **A return value you don't store is thrown away.** `clamp(health, 0, 100);` on its own
  line does nothing (that was your Ex 2 bug).
- `return` ends the function **immediately**, even from inside a loop. A non-`void`
  function must return on **every** path, or it's undefined behaviour (a crash with your
  g++).
- The **compiler** reads the file top to bottom, so a function must be defined or
  **declared** (`int square(int x);`) above its first call.
- **Underneath:** the arguments go in `ecx`, `edx`, `r8d`, `r9d` (Windows), with the 5th onwards in
  memory. The function copies them into its own memory. `call` saves the return address and
  jumps. The result comes back in **`eax`**, and `ret` jumps back.

---

## Model answers to the NOTES.md questions

**Defining vs calling?**
Defining writes down *what* the function does and runs nothing. Calling (`printBanner();`)
actually runs it: the program jumps into the body, runs it, then comes back to the line after
the call. You define once, and call as many times as you like.

**Parameter vs argument? How are they matched?**
A parameter is a variable in the function's definition (`int health`). An argument is the
**value** you pass in the call (`35`, `bossHealth`, `x + 1`). It doesn't have to be a
variable: `printHealthBar(35, 100)` passes plain numbers. They're matched **by position**:
the first argument goes into the first parameter. The names don't matter.

**Why doesn't `heal(health);` change `main`'s `health`?**
Because the function's `health` is a **different box** in memory. At the call, the value 30
is **copied** into the function's own parameter box. The function changes its copy, and the
copy disappears when the function returns. `main`'s box is never touched. In the assembly,
you can see this copy: `movl %ecx, 16(%rbp)`.

**What does `return` do?**
It ends the function **immediately** and hands a value back to the caller. The code after
it, in that function, is skipped. That's true even inside a loop: `return` leaves the loop
*and* the function. In a `void` function, a plain `return;` just leaves early.

**Why "'sayHello' was not declared in this scope"? Two fixes?**
⚠️ Careful: it's not the *program* that runs top to bottom (a program always starts at
`main`), it's the **compiler** that *reads* the file top to bottom, once. When it reaches
the call, it hasn't seen `sayHello` yet, so it can't check the call. The fixes:
1. move the function's definition **above** `main`, or
2. put a **declaration** (prototype) above `main`, `void sayHello();`, and keep the
   definition anywhere below.

**What do `call` and `ret` do? Which register holds the return value?**
`call` **saves the return address** (where to come back to) and jumps to the function. `ret`
jumps back to that saved address. The return value travels back in **`eax`**.

---

## Ex 1 — `printLine` and `printTitle`

```cpp
#include <iostream>

void printLine(int length)
{
    for (int i = 0; i < length; i++)
    {
        std::cout << "-";
    }
    std::cout << "\n";
}

void printTitle(int level)
{
    printLine(12);
    std::cout << "LEVEL " << level << "\n";
    printLine(12);
}

int main()
{
    printTitle(1);
    printTitle(2);
    printTitle(3);
    printLine(5);
    printLine(0);
    std::cout << "(end)\n";
    return 0;
}
```
Output (the end):
```
------------
LEVEL 3
------------
-----

(end)
```
**What does `printLine(0)` print?** Just a newline, so you get an **empty line**. The loop
runs 0 times (`0 < 0` is false right away), and then the `"\n"` still prints. No guard is
needed. Your version added `if (length <= 0) return;`, which makes `printLine(0)` print
**nothing at all**, not even the newline. Both are fine; just know they behave
differently.

---

## Ex 2 — Return values and `clamp`

```cpp
#include <iostream>

int square(int x)
{
    return x * x;
}

int maxOf(int a, int b)
{
    if (a > b)
    {
        return a;
    }
    return b;
}

int clamp(int value, int min, int max)
{
    if (value < min)
    {
        return min;       // early return: too small
    }
    if (value > max)
    {
        return max;       // early return: too big
    }
    return value;         // the normal case, at the bottom
}

int main()
{
    std::cout << square(7) << " " << square(-3) << "\n";
    std::cout << maxOf(3, 8) << " " << maxOf(8, 3) << " " << maxOf(5, 5) << "\n";
    std::cout << clamp(150, 0, 100) << " " << clamp(-20, 0, 100) << " " << clamp(42, 0, 100) << "\n";

    int health = 80;
    health = clamp(health + 50, 0, 100);
    std::cout << "After potion: " << health << "\n";
    health = clamp(health - 200, 0, 100);
    std::cout << "After big hit: " << health << "\n";
    return 0;
}
```
Output:
```
49 9
8 8 5
100 0 42
After potion: 100
After big hit: 0
```

**How early returns help:** each `if` handles one bad case and leaves. There's no `else`,
no extra variable, and the normal case is the last line.

### ⚠️ The bug in your version: ignoring the return value
You wrote `clamp(health, 0, 100);` on its own line. That computes the answer and **throws it
away**, so `health` was never clamped. Your output even shows it:
`Enemy attacked you for -200 Damage130` (130 is above the max of 100!). The final numbers
looked right only by luck, because you clamped again inside the `cout`. With a smaller hit,
the bug shows. I ran this:
```cpp
health = 80;  health += 50;  clamp(health, 0, 100);  health -= 40;  clamp(health, 0, 100);
// ignored result: 90   ← wrong (130 - 40)
health = 80;  health = clamp(health + 50, 0, 100);  health = clamp(health - 40, 0, 100);
// stored result:  60   ← right (100 - 40)
```
The rule: a function's result only matters if you **store** it or **use** it.

---

## Ex 3 — Predict, then check

```
A: 5
B: 15
C: 99
D: [triple 11] 33
[triple 2] E: 16
```
- **A: 5.** `addTen(a)` changes only its copy, and the result is thrown away.
- **B: 15.** This time the result is **stored** back into `a`.
- **C: 99.** `resetScore` zeroes its **copy**.
- **D.** Inside out: `addTen(1)` gives 11, then `triple(11)` prints `[triple 11] ` and gives
  33. `D: ` is printed first, because `<<` goes left to right.
- **E: the trap.** `[triple 2]` is printed **before** `E:`, because `triple` ran on the line
  *above* (`int b = addTen(triple(2));`), before the `cout` for `E` started. `b` = 6 + 10 = 16.

You predicted all five numbers right. 👍

**The warning:**
```
predict.cpp:15:21: warning: parameter 'score' set but not used [-Wunused-but-set-parameter=]
```
The compiler noticed that `resetScore` stores 0 into `score` and then never reads it again.
So the line `score = 0;` is pointless, because it only changes a copy that's about to
disappear. The compiler is pointing straight at the pass-by-value bug.

---

## Ex 4 — Break it on purpose (all real g++ messages)

| # | Mistake | Error or warning | Message |
|---|---|---|---|
| 1 | `sayHello` below `main` | **error** | `'sayHello' was not declared in this scope` |
| 2 | `add(2)` / `add(2, 3, 4)` | **error** | `too few arguments to function 'int add(int, int)'` / `too many arguments to function 'int add(int, int)'` |
| 3 | `int x = sayHello();` | **error** | `void value not ignored as it ought to be` |
| 4 | `sayHello;` | warning | `statement is a reference, not call, to function 'sayHello' [-Waddress]`. It compiles, but "Hello!" does **not** print. |
| 5 | missing `return` for 0 | warning | `control reaches end of non-void function [-Wreturn-type]` |

**Fix for 1, with a declaration:**
```cpp
#include <iostream>

void sayHello();                 // the promise

int add(int a, int b)
{
    return a + b;
}

int main()
{
    sayHello();
    std::cout << add(2, 3) << "\n";   // 5
    return 0;
}

void sayHello()                  // the real thing, below main
{
    std::cout << "Hello!\n";
}
```

**About #3 in your notes:** the message you wrote,
`a value of type "void" cannot be used to initialize an entity of type "int"`, comes from
**VS Code's IntelliSense** (the red squiggle), not from g++. The real g++ message is
`void value not ignored as it ought to be`. Always copy messages from the **terminal** after
running `g++`, because the editor's checker words things differently.

**#5, the crash you didn't see:**
```cpp
int sign(int x)
{
    if (x > 0)
    {
        return 1;
    }
    else if (x < 0)
    {
        return -1;
    }
}   // warning: control reaches end of non-void function
```
`sign(0)` reaches the closing `}` with no `return`. g++ places a trap instruction (`ud2`)
there, so the program **crashes**: "Illegal instruction", exit code **`-1073741795`**. The
output from before the crash may also be lost (it's still in the buffer), unless you used
`std::endl`.

Your Ex 4 code didn't show this, for two reasons:
- Your `sign` has an `else { return -1; }`, so every path returns. That's why you got `-1`
  for `sign(0)` and no warning. To see the bug, the last branch must be `else if (x < 0)`.
- It uses `x > 1` instead of `x > 0`, so **`sign(1)` returns `-1`**. I checked:
  `sign(1)=-1`. 1 is positive!

**Errors vs warnings:** 1, 2 and 3 are errors (no `.exe`). 4 and 5 are only warnings. **The
most dangerous is #5:** the program compiles and runs fine until the day someone passes 0,
and then it crashes. #4 is a silent "nothing happened" bug. Both are why you always compile
with `-Wall` and treat every warning as a bug.

---

## Ex 5 — `bool` functions

```cpp
#include <iostream>

bool isEven(int n)
{
    return n % 2 == 0;
}

bool isInRange(int value, int min, int max)
{
    return value >= min && value <= max;
}

bool isPrime(int n)
{
    if (n < 2)
    {
        return false;              // 0, 1 and negatives are not prime
    }
    for (int d = 2; d * d <= n; d++)
    {
        if (n % d == 0)
        {
            return false;          // found a divisor: stop immediately
        }
    }
    return true;                   // no divisor found
}

int main()
{
    std::cout << std::boolalpha;
    std::cout << isEven(4) << " " << isEven(7) << " " << isEven(-2) << "\n";
    std::cout << isInRange(50, 1, 100) << " " << isInRange(500, 1, 100) << " "
              << isInRange(-7, 1, 100) << " " << isInRange(1, 1, 100) << "\n";

    for (int i = 1; i <= 50; i++)
    {
        if (isPrime(i))
        {
            std::cout << i << " ";
        }
    }
    std::cout << "\n";
    return 0;
}
```
Output:
```
true false true
true false false true
2 3 5 7 11 13 17 19 23 29 31 37 41 43 47
```

### ⚠️ Two bugs in your version
1. **`isInRange` always returns `true`.** Your condition is `value < min && value > max`. A
   number **can't** be below 1 *and* above 100 at the same time, so that `if` is never true.
   I checked: `isInRange(500, 1, 100)` and `isInRange(-7, 1, 100)` both gave `1`. It's the
   Day 7 "always true" trap, the other way round. "Out of range" means too small **or** too
   big: `value < min || value > max`. Or return the "in range" test directly, as above.
2. **`isPrime(1)` returns `true`**, so your output starts with `1 2 3 5…`. 1 is not a prime
   (a prime needs **exactly two** different divisors, and 1 has only one). Your `count == 2`
   idea is actually a correct definition. Only the special case at the top (`n == 1 || n == 0
   → true`) is wrong. It should return `false`, or you could delete it, because the counting
   handles 0 and 1… check why!

Your counting approach works, but it always tries **every** number up to `n`. The version
above stops at the **first** divisor (`return false`), and only tries divisors up to √n.

### Why does `d * d <= n` work?
Divisors come in **pairs** that multiply to `n`. For 36:
```
1 × 36
2 × 18
3 × 12
4 × 9
6 × 6     ← the middle: 6 × 6 = 36
9 × 4     ← the same pairs again, flipped
```
In every pair, one number is **≤ 6** (√36) and the other is **≥ 6**. So if `n` has *any*
divisor, it must have one **at or below √n**. If you've checked every `d` with `d * d <= n`
and found nothing, there's nothing bigger to find either. We write `d * d <= n` instead of
`d <= sqrt(n)` to stay in whole numbers (no floats, Day 3).

How much faster? For `n = 1,000,003`, counting tries a million divisors, and the √n version
tries about **1,000**. That's the same "do less work" thinking as binary search on Day 7.

---

## Ex 6 — Refactoring the game

Your final version works and passed every checklist test. Here's a polished version with
the same structure:

```cpp
#include <iostream>
#include <limits>
#include <random>

int readNumber(int min, int max)
{
    while (true)
    {
        int value = 0;
        std::cin >> value;

        if (std::cin.fail())
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Numbers only, please: ";
            continue;
        }
        if (value < min || value > max)
        {
            std::cout << "Between " << min << " and " << max << ", please: ";
            continue;
        }
        return value;
    }
}

void printMenu()
{
    std::cout << "\n=== GUESS THE NUMBER ===\n";
    std::cout << "1. Easy   (1-50,  10 tries)\n";
    std::cout << "2. Normal (1-100,  7 tries)\n";
    std::cout << "3. Hard   (1-500,  9 tries)\n";
    std::cout << "Choose: ";
}

// Plays one game. Returns the number of guesses used if the player won, or 0 if they lost.
int playRound(int secret, int maxNumber, int maxTries)
{
    for (int tries = 1; tries <= maxTries; tries++)
    {
        std::cout << "Guess " << tries << "/" << maxTries << ": ";
        int guess = readNumber(1, maxNumber);

        if (guess == secret)
        {
            return tries;                  // won: leave the loop AND the function
        }

        int distance = guess - secret;
        if (distance < 0)
        {
            distance = -distance;
        }

        if (guess < secret)
        {
            std::cout << "Too low!";
        }
        else
        {
            std::cout << "Too high!";
        }
        if (distance <= 5)
        {
            std::cout << " (very close!)";
        }
        std::cout << "\n";
    }
    return 0;                              // only reached when out of tries
}

int main()
{
    std::random_device seed;
    std::mt19937 generator(seed());

    int gamesPlayed = 0;
    int wins = 0;
    int bestGuesses = 0;
    char playAgain = 'n';

    do
    {
        printMenu();
        int difficulty = readNumber(1, 3);

        int maxNumber = 0;
        int maxTries = 0;
        switch (difficulty)
        {
            case 1: maxNumber = 50;  maxTries = 10; break;
            case 2: maxNumber = 100; maxTries = 7;  break;
            case 3: maxNumber = 500; maxTries = 9;  break;
        }

        std::uniform_int_distribution<int> range(1, maxNumber);
        int secret = range(generator);
        std::cout << "I'm thinking of a number from 1 to " << maxNumber
                  << ". You have " << maxTries << " tries.\n";

        int result = playRound(secret, maxNumber, maxTries);
        gamesPlayed++;

        if (result > 0)
        {
            wins++;
            std::cout << "You got it in " << result << " guesses!\n";
            if (wins == 1 || result < bestGuesses)
            {
                bestGuesses = result;
                std::cout << "New best!\n";
            }
        }
        else
        {
            std::cout << "Out of tries! The number was " << secret << ".\n";
        }

        std::cout << "Play again? (y/n): ";
        std::cin >> playAgain;
    } while (playAgain == 'y' || playAgain == 'Y');

    std::cout << "\nGames: " << gamesPlayed << ", wins: " << wins;
    if (wins > 0)
    {
        std::cout << ", best: " << bestGuesses << " guesses";
    }
    std::cout << "\nThanks for playing!\n";
    return 0;
}
```
Test run (secret fixed at 42): `x`, `5` rejected → `2` → `abc`, `0` rejected → `50` too high
→ `42` "You got it in 2 guesses! New best!" → a win on the 7th try (no new best) → a loss on
Easy → `Games: 3, wins: 2, best: 2 guesses`.

### The key ideas from this refactor
- **Why `playRound` can't update `wins`:** if it had a parameter `int wins` and did
  `wins++`, it would only change a **copy** (pass by value, §4). So it **returns one number**
  (guesses used, or 0) and `main` updates the stats. A function's return value is its way of
  "reporting back".
- **The stats live in `main`, the game details in `playRound`.** Ask "how long must this
  live?" `wins` must survive many games; `tries` and `guess` only one.
- **`return tries;` inside the loop** means the code after the loop runs only on a loss, so
  no `if (tries > maxTries)` check is needed there.
- **Who prints "Out of tries!"?** Both choices work. Here `main` prints it, so `playRound`
  only *plays* and `main` *reports* (all the win and lose messages are in one place). Your
  version prints it inside `playRound`, which keeps the message next to the loop that caused
  it. Either is fine, as long as you can say why.

Your version is correct. The only leftovers are that `if (tries > maxTries)` is always true
at that point, and that `secret`, `maxNumber`, `maxTries` and `difficulty` could be declared
inside the loop where they're made (Day 9, scope).

---

## Ex 7 (bonus) — Registers

`g++ -std=c++20 -O0 -S add.cpp -o add.s`, ignoring the lines that start with `.`:

**Two parameters, `add(2, 3)`:**
```asm
main:
    ...
    call  __main            ; MinGW's own start-up code: not yours, ignore it
    movl  $3, %edx          ; 2nd argument → edx
    movl  $2, %ecx          ; 1st argument → ecx
    call  _Z3addii          ; save the return address, jump to add
    movl  %eax, -4(%rbp)    ; result = eax (the return value)

_Z3addii:
    ...
    movl  %ecx, 16(%rbp)    ; copy argument 1 into parameter a
    movl  %edx, 24(%rbp)    ; copy argument 2 into parameter b
    ...
    ret                     ; jump back to just after the call
```

**Five parameters, `add(1, 2, 3, 4, 5)`:**
```asm
    movl  $5, 32(%rsp)      ; 5th argument → MEMORY (the stack)
    movl  $4, %r9d          ; 4th → r9d
    movl  $3, %r8d          ; 3rd → r8d
    movl  $2, %edx          ; 2nd → edx
    movl  $1, %ecx          ; 1st → ecx
    call  _Z4add5iiiii
```
- **The first four** go in `ecx`, `edx`, `r8d`, `r9d`. That's the Windows x64 rule (Linux
  and Mac use different registers, but the idea is the same).
- **The fifth** goes into **memory**, at `32(%rsp)`. The CPU has only a few registers, so
  Windows gives just four of them to arguments, and everything after that goes into memory
  (the **stack**, tomorrow's topic). Memory is slower than registers. That's one reason
  functions with many parameters are often grouped into a `struct` instead (Day 22).
- **The exit code is `15`**, because `1 + 2 + 3 + 4 + 5 = 15`, and `return result;` from `main`
  becomes the program's exit code. You got this one right.

(The mangled name also changed: `_Z4add5iiiii`, with five `i`s for five `int` parameters.)

---

## Key things to revise
1. Parameters are **copies**. Store the result: `x = f(x);`, not `f(x);`.
2. `&&` = both must be true; `||` = at least one. "Out of range" is `< min || > max`.
3. 1 is not prime. Check special cases (0, 1, negative numbers) at the top of a function
   with an early `return`.
4. Every path of a non-`void` function must `return`. The `-Wreturn-type` warning means a
   real crash.
5. Copy error messages from the **terminal**, not from VS Code's red squiggles.
