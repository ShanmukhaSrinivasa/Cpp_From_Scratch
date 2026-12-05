# Day 9 — Exercises: Scope & the Call Stack

Work inside `Day_009`, one folder per exercise (`Ex_1/`, `Ex_2/`…). **Type everything
yourself.**

Compile command:
```bash
g++ -std=c++20 -Wall -Wextra file.cpp -o file.exe
```

Every exercise below only needs what's in today's lesson. Each one names the section that
explains it. If you're stuck, re-read that section first. If it still doesn't make sense,
write "? I don't get: …" in NOTES and move on. That's useful information for the review,
not a failure.

---

## Ex 1 — Scope detective (§2, §4)
**Predict first:** which of the lines A–F will cause a compile **error**? Write your
predictions in NOTES, with a reason for each. Then type it and compile.

```cpp
#include <iostream>

int gold = 50;

void shop()
{
    int price = 20;
    gold = gold - price;
    std::cout << "Bought a sword. Gold: " << gold << "\n";
}

int main()
{
    int level = 3;
    shop();

    if (level > 2)
    {
        int reward = 100;
        gold = gold + reward;
    }

    for (int day = 1; day <= 2; day++)
    {
        int rent = 5;
        gold = gold - rent;
    }

    std::cout << "Gold: " << gold << "\n";    // line A
    std::cout << "Level: " << level << "\n";  // line B
    std::cout << "Price: " << price << "\n";  // line C
    std::cout << "Reward: " << reward << "\n";// line D
    std::cout << "Day: " << day << "\n";      // line E
    std::cout << "Rent: " << rent << "\n";    // line F
    return 0;
}
```
Then delete the lines that don't compile, and **predict the two numbers** it prints before
running it. (Follow `gold` step by step: 50, then the sword, then the reward, then 2 days of
rent.)

Fun detail: for one of the errors, g++ asks "did you mean…?" and suggests a strange name.
Which one, and why do you think it suggests that?

## Ex 2 — Shadows (§2, §4)
**Predict every line of output first**, then run it:
```cpp
#include <iostream>

int lives = 3;

void loseLife()
{
    int lives = 0;
    lives = lives - 1;
    std::cout << "loseLife: lives = " << lives << "\n";
}

int main()
{
    std::cout << "start: lives = " << lives << "\n";
    loseLife();
    std::cout << "after: lives = " << lives << "\n";

    int lives = 10;
    std::cout << "main's own: lives = " << lives << "\n";
    {
        int lives = 20;
        std::cout << "inner block: lives = " << lives << "\n";
    }
    std::cout << "end: lives = " << lives << "\n";
    return 0;
}
```
1. Compile with the usual flags. How many warnings? (Surprised?)
2. Compile again, adding `-Wshadow` to the command. Now how many warnings, and on which
   lines? Copy one into NOTES.
3. The programmer *meant* `loseLife` to take one life from the global. Fix it by changing
   **one line**. What will "after:" print now?

## Ex 3 — Fresh every call (§3, §4)
Write a function `void hit()` with:
- a **local** `int hitsThisCall = 0;` and
- a **global** `int totalHits = 0;` (declared above the function),

that adds 1 to **both** and prints both. Call `hit()` three times from `main`.
**Predict the three lines first.** Then answer in NOTES: why do the two counters behave
differently?

Then the real question: how would you count the hits **without** a global? Change `hit` so it
takes the current total as a parameter and **returns** the new total (Day 8). `main` keeps the
total in its own local variable. Make it print the same as before.

## Ex 4 — See the stack (§1b, §5)
Type the `level2`/`level3` program from §5, but with **four** levels: `main` → `b` → `c` → `d`,
each with its own `int x` printing its address. At the end, `main` also calls `d()` directly.
Run it twice.
1. Do the addresses change between runs? Does the **distance** between them change?
2. Using the last two or three hex digits, work out how many bytes apart each frame is.
   (Show your subtraction in NOTES.)
3. Where does the extra `d()` called directly from `main` put its `x`? Whose old spot is it
   reusing?
4. Draw the stack (a box per frame, with addresses) at the moment the **first** `d` runs.

## Ex 5 — Recursion, traced by hand (§7)
1. Type `countdown` from §7, but swap the order: put the "ends" line **before** the
   recursive call, and the "starts" line after it. **Predict the output first**, then run.
2. Write `int sumTo(int n)` **recursively** (no loop): the sum of 0 to `n` is `n` plus the
   sum of 0 to `n - 1`, and the sum of 0 to 0 is `0` (that's your base case). Expected:
   `sumTo(4)` → `10`, `sumTo(100)` → `5050`.
3. Fill in this table in NOTES for `sumTo(3)`: each row is one frame. Fill in the "returns"
   column from the bottom up.

| Frame | n | Calls | Returns |
|---|---|---|---|
| sumTo(3) | 3 | sumTo(2) | 3 + ? = |
| sumTo(2) | 2 | sumTo(1) | |
| sumTo(1) | 1 | sumTo(0) | |
| sumTo(0) | 0 | nothing (base case) | 0 |

## Ex 6 — Break it on purpose (§6, §7)
1. **Garbage from the past:** type the `setSecret`/`readLeftover` program from §6. Run it.
   Then change `42` to `1234` and run again. What does `readLeftover` print each time? Now
   add `int leftover = 0;` (initialized): what changes, and what happens to the warning?
2. **No base case:** remove the `if (n > 0)` from `countdown`, so it always calls itself.
   Read the warning. Run it. How does it end? Write down the exit code (PowerShell:
   `echo $LASTEXITCODE`). Which message did the program print last before it died?
3. **Too deep?** Put the `if` back. Call `countdown(100000)`, but first delete the two
   `std::cout` lines (printing 200,000 lines is slow). Does it crash? Why? (Hint: §7 says how
   many frames fit.) Then try `countdown(10000)`.

## Ex 7 (bonus) — Read a real frame (§8)
Compile the `addOne` program from §8 to assembly:
```bash
g++ -std=c++20 -O0 -S frame.cpp -o frame.s
```
In `frame.s`, find and label in NOTES:
1. `addOne`'s **prologue** (3 lines) and **epilogue** (3 lines).
2. The line that stores `main`'s `a`, and the line that stores `b`. Are they positive or
   negative offsets from `%rbp`? Why?
3. The line in `addOne` that stores the parameter `x`. Positive or negative?
4. How many bytes does `main` reserve for its frame (`subq $?, %rsp`), and how many does
   `addOne` reserve?

Then add a second local to `addOne` (`int doubled = result * 2;` and return that instead).
Does `addOne`'s `subq` change? Where does `doubled` go?

---

When you're done, fill in `NOTES.md` and tell me **"review Day 9"**.
