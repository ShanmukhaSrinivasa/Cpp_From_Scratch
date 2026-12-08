# Day 9 — Answers & Revision Sheet (Scope & the Call Stack)

Every program, output and message here was compiled and run with
`g++ -std=c++20 -Wall -Wextra` on your MinGW g++ 16.1.

---

## 60-second summary

- **Scope** = **where** a name can be used: from its declaration to the closing `}` of its
  block. Inner blocks see outward; outer code can't see inward.
- Same name in different functions or blocks = **different variables**. An inner one
  **shadows** an outer one. `-Wshadow` warns about it (`-Wall` doesn't).
- **Lifetime** = **when** a variable exists. A local is created when its declaration runs and
  destroyed at its `}`. **Every call gets fresh locals.**
- A **global** lives for the whole program, and any function can change it. Avoid globals;
  pass values in and **return** them out.
- The **call stack** is a 2 MB region of memory. Each call pushes a **frame** (the return
  address, the saved `rbp`, and the locals). Returning pops it. **Last in, first out.**
- The stack **grows downwards**. A new call often **reuses** the exact memory of a call that
  has finished, which is where "garbage" comes from.
- **Recursion** = a function calling itself. It needs a **base case**, or about 43,000
  frames later the stack overflows (exit code `-1073741571`).
- `rsp` = the top of the stack; `rbp` = the bookmark at the base of the current frame.
  **Minus** offsets are locals, **plus** offsets are parameters.

---

## Model answers to the NOTES.md questions

**What is scope? Where does a local's scope start and end?**
Scope is the part of the code where a name can be used. A local variable's scope starts
at its **declaration** (not at the top of the block) and ends at the closing `}` of the block
it was declared in. Your answer was right. 👍

**Two functions both have `amount`. Same variable?**
No. Each is a separate local, in its own function's scope, and at run time each one lives in
its **own stack frame**. They only share a name.

**What is shadowing? Which flag warns?**
An inner variable with the same name **hides** an outer one inside the inner block. It's a
bug source because you think you're changing one variable while changing another (in Ex 2,
`loseLife` changed its own `lives`, not the global). **`-Wshadow`** warns; `-Wall` does not.

**Scope vs lifetime? Why does `countCalls()` print `calls = 1` three times?**
Scope is about **where** in the code a name is known; lifetime is about **when** the variable
exists in memory. `calls` is a local, so every call **creates a brand-new `calls`** in a new
frame, sets it to 0 and adds 1, and it's **destroyed** when the function returns. Nothing
"resets": the old variable is simply gone, and a new one is made each time.

**What is a global, and why avoid them?**
A variable declared outside every function. It exists for the whole program, and any
function below it can read or change it. When it holds a wrong value, the bug could be in
**any** function, so it's hard to track down. Locals and parameters keep each function's
inputs and outputs visible.

**What is the call stack? What is a stack frame, and what's inside?**
The call stack is a region of memory (2 MB here) that works like a **stack of plates**. When
a function is called, a new **frame** is pushed on top. When it returns, the frame is popped
off. A frame holds:
- the **return address** (where to continue in the caller),
- the caller's saved **`rbp`** (its bookmark),
- the function's **local variables themselves**, meaning their values, not their addresses,
- the space where its parameters were stored.

**Which way does the stack grow, and how did §5 prove it?**
**Downwards**, towards smaller addresses. In §5, each deeper call printed a smaller address:
`...fcfc` → `...fcbc` → `...fc7c`, each `0x40` = 64 bytes lower.

**Why did `readLeftover` print 42?**
`setSecret` and `readLeftover` were called **one after the other** from `main`, so each got
its frame **in the same place** on the stack. They didn't share a frame: `setSecret`'s frame
was popped first, and then `readLeftover`'s new frame was built **in the same memory**.
Popping doesn't erase anything, so the 42 was still there, and the uninitialized `leftover`
landed on exactly those bytes.

**Recursion, base case, no base case?**
Recursion is a function calling itself, and every call gets its own frame and its own copy of
the parameters. The **base case** is the condition where it stops calling itself. Without
one, the calls never stop, frames pile up until the 2 MB stack is full, and the program
crashes with a **stack overflow**.

**`rsp`, `rbp`, negative and positive offsets?**
`rsp` (stack pointer) always points at the **top** of the stack. `rbp` (base pointer) points at
the **base of the current function's frame**, not the bottom of the whole stack: it's that
function's bookmark. **Negative** offsets like `-4(%rbp)` are the function's **own locals**.
**Positive** offsets like `16(%rbp)` are above the bookmark, in the space the **caller**
reserved, where the parameters are stored. (`8(%rbp)` is the return address.)

---

## Ex 1 — Scope detective

| Line | Error? | Why |
|---|---|---|
| A `gold` | no | A global: usable everywhere below its declaration. |
| B `level` | no | Declared in `main`'s block, and line B is in that block. |
| C `price` | **error** | A local of `shop()`. It only exists inside `shop`. |
| D `reward` | **error** | Declared inside the `if`'s `{ }`. It's gone after that `}`. |
| E `day` | **error** | Declared in the `for (...)`. It belongs to the loop. |
| F `rent` | **error** | Declared inside the loop body. |

```
detective.cpp:31:31: error: 'price' was not declared in this scope
detective.cpp:32:32: error: 'reward' was not declared in this scope; did you mean 'rewind'?
detective.cpp:33:29: error: 'day' was not declared in this scope
detective.cpp:34:30: error: 'rent' was not declared in this scope
```
After deleting C–F:
```
Bought a sword. Gold: 30
Gold: 120
Level: 3
```
The `gold` steps are 50 − 20 (sword) = 30, + 100 (reward) = 130, − 5 − 5 (2 days of rent) = **120**.

**"Did you mean 'rewind'?"** g++ looks for a name it *does* know that's spelled similarly.
`rewind` is a function from C's file library, which `<iostream>` pulls in behind the
scenes. "reward" and "rewind" differ by only two letters, so it guesses. That's a reminder
that these suggestions are guesses about spelling, not about what you meant.

All six of your predictions were right.

---

## Ex 2 — Shadows

Original program output:
```
start: lives = 3
loseLife: lives = -1
after: lives = 3
main's own: lives = 10
inner block: lives = 20
end: lives = 10
```
- `loseLife` changed its **own** local `lives` (0 − 1 = −1), so the global stayed 3.
- From line 18 on, `main`'s `int lives = 10;` shadows the global. Inside the `{ }`, another
  `lives = 20` shadows `main`'s. After that block ends, `lives` means `main`'s again (10).

**Warnings:** with `-Wall -Wextra`, **zero**. With `-Wshadow`, **three warnings** (each with
a "note" line, which is probably why you counted 6):
```
shadows.cpp:7:9: warning: declaration of 'lives' shadows a global declaration [-Wshadow]
shadows.cpp:18:9: warning: declaration of 'lives' shadows a global declaration [-Wshadow]
shadows.cpp:21:13: warning: declaration of 'lives' shadows a previous local [-Wshadow]
```

**The one-line fix:** delete `int lives = 0;` in `loseLife`. Then `lives = lives - 1;` uses
the global, and the output becomes `loseLife: lives = 2` and **`after: lives = 2`**. That's
your fix, and it's correct. 👍

---

## Ex 3 — Fresh every call

**With a global:**
```cpp
#include <iostream>

int totalHits = 0;

void hit()
{
    int hitsThisCall = 0;
    hitsThisCall++;
    totalHits++;
    std::cout << "hitsThisCall = " << hitsThisCall << ", totalHits = " << totalHits << "\n";
}

int main()
{
    hit();
    hit();
    hit();
    return 0;
}
```
```
hitsThisCall = 1, totalHits = 1
hitsThisCall = 1, totalHits = 2
hitsThisCall = 1, totalHits = 3
```
`hitsThisCall` is a **local**, created fresh at 0 in each new frame, so it's always 1.
`totalHits` is a **global**: one variable that lives for the whole program, so it keeps
counting.

**Without a global** (pass the total in, return the new total):
```cpp
#include <iostream>

int hit(int totalHits)
{
    int hitsThisCall = 0;
    hitsThisCall++;
    totalHits++;                 // changes the COPY…
    std::cout << "hitsThisCall = " << hitsThisCall << ", totalHits = " << totalHits << "\n";
    return totalHits;            // …so hand the new value back
}

int main()
{
    int total = 0;               // the count lives in main
    total = hit(total);          // store the result (Day 8)
    total = hit(total);
    total = hit(total);
    return 0;
}
```
The output is exactly the same as above. This is the Day 8 pattern, `x = f(x);`: the value
goes in as a copy, and the updated value comes back out.

Your note's idea (return `hitsThisCall`) can't work, because `hitsThisCall` is 1 on every
call. It's the **total** that must travel in and out.

---

## Ex 4 — See the stack

Your real run:
```
main:   a lives at 0xadbb9ff86c
level2: b lives at 0xadbb9ff82c
level3: c lives at 0xadbb9ff7ec
level4: d lives at 0xadbb9ff7ac
level3: c lives at 0xadbb9ff82c      ← main called level3 directly
level4: d lives at 0xadbb9ff7ec      ← …and that level3 called level4
level4: d lives at 0xadbb9ff82c      ← main called level4 directly
```

**1. Between runs:** the addresses change (Windows randomizes where the stack starts, for
security), but the **distances never change**.

**2. The subtraction, step by step.** All the digits except the last three are the same, so
only compare those:
```
86c − 82c:   6c − 2c = 40 (hex)   →  4 × 16 = 64 bytes
82c − 7ec:   82c − 7ec = 40 (hex) →  64 bytes   (82c = 2092, 7ec = 2028, and 2092 − 2028 = 64)
7ec − 7ac:   ec − ac = 40 (hex)   →  64 bytes
```
Each frame is **64 bytes**, and each deeper call is **lower**. That's the stack growing
downwards.

**3. The direct calls reuse old spots.** When `main` calls `level3` directly, the new frame
sits right below `main`: exactly where **`level2`'s** frame was (`...82c`). Any function
called directly from `main` lands at `...82c`, including the direct `level4()`. And the
`level4` called by that second `level3` lands at `...7ec`, where the first `level3` used to
be.

**4. The stack at the first `level4`** (one box per frame, top of the page = highest
address):
```
 ┌──────────────────────────┐
 │ main     a = 1   ...86c  │
 ├──────────────────────────┤
 │ level2   b = 2   ...82c  │
 ├──────────────────────────┤
 │ level3   c = 3   ...7ec  │
 ├──────────────────────────┤
 │ level4   d = 4   ...7ac  │  ← top of the stack (running now)
 └──────────────────────────┘
   the stack grows DOWN ↓
```
Each frame appears **once**. Your drawing had `d` twice, but at any moment a function that's
running has exactly one frame.

---

## Ex 5 — Recursion

**1. Lines swapped** ("ends" printed before the recursive call, "starts" after it):
```
countdown(3) ends
countdown(2) ends
countdown(1) ends
countdown(0) ends
countdown(0) starts
countdown(1) starts
countdown(2) starts
countdown(3) starts
```
It's not just the text that swaps: the **order of the numbers** changes too. Everything
printed **before** the recursive call comes out going **down** (3, 2, 1, 0), as the frames are
pushed. Everything printed **after** it comes out going **up** (0, 1, 2, 3), as the frames
are popped, last in, first out.

**2. Recursive `sumTo`:**
```cpp
#include <iostream>

int sumTo(int n)
{
    if (n == 0)
    {
        return 0;                // base case
    }
    return n + sumTo(n - 1);
}

int main()
{
    std::cout << sumTo(4) << "\n";     // 10
    std::cout << sumTo(100) << "\n";   // 5050
    return 0;
}
```
Your `sumTo` (with `n <= 0`) is correct, and it's even a bit safer, because a negative `n`
also stops. But your `main` called `sumTo(4);` without printing or storing the result, so the
10 was thrown away (Day 8).

**3. The trace for `sumTo(3)`**, filled from the **bottom up**:

| Frame | n | Calls | Returns |
|---|---|---|---|
| sumTo(3) | 3 | sumTo(2) | 3 + 3 = **6** |
| sumTo(2) | 2 | sumTo(1) | 2 + 1 = **3** |
| sumTo(1) | 1 | sumTo(0) | 1 + 0 = **1** |
| sumTo(0) | 0 | nothing (base case) | **0** |

Each row can only finish when the row **below** it has returned its number. So you fill the
"Returns" column from the bottom: 0, then 1, then 3, then 6. Each frame adds its **own** `n`
to the number that comes back from below. (Your table wrote growing sums like "3 + 2 + 1",
going down from the top. The value really flows **up**.)

---

## Ex 6 — Break it on purpose

**1. Garbage:** `readLeftover` printed **42**, then **1234** after changing `setSecret`. It
always shows whatever `setSecret` left in that memory. With `int leftover = 0;`, it prints
**0**, and the warning `'leftover' is used uninitialized` disappears. (Small thing: your
`garbage.cpp` still has the comment `// NOT initialized` on the line that now **is**
initialized. Keep comments true.)

**2. No base case:**
```
nobase.cpp:2:6: warning: infinite recursion detected [-Winfinite-recursion]
```
It prints "starts" lines with `n` going negative, until the stack is full, and then it
crashes with exit code **`-1073741571`** (stack overflow). The last line printed on my run
was `countdown(-42990) starts`: from `n = 3` down to −42,990 is about **43,000 frames**,
which matches the 2 MB stack. You'll never see an "ends" line, because no call ever finishes.

**3. Too deep:** `countdown(100000)` (with the printing removed) **crashes**: exit code
`-1073741571`, and the `done` line after it never prints. It needs 100,001 frames, but only
about 43,000 fit. `countdown(10000)` needs 10,001 frames, which fit, so it finishes normally.

A precise wording point: **both** versions *compile* fine. The difference only shows at
**run time**: the compiler doesn't know how deep the recursion will go.

---

## Ex 7 (bonus, optional) — Spot the pattern

| Question | Answer |
|---|---|
| The line that stores `result` | `movl %eax, -4(%rbp)`: **minus**, below the bookmark, so it's `addOne`'s **own local**. That matches the rule. |
| The line that stores `x` | `movl %ecx, 16(%rbp)`: **plus**, above the bookmark, in the space `main` (the caller) reserved for the parameter. The argument arrived in `ecx`, and is stored there. |
| The bigger frame | `main`, with `subq $48`. `addOne` only needs `subq $16`. |
| After adding `doubled` | A new line, `movl %eax, -8(%rbp)`: `doubled` sits 4 bytes further down, at `-8`. The `subq $16` **doesn't change**, because 16 bytes already had room for both. |

---

## Key things to revise
1. Scope = **where**, lifetime = **when**. A local dies at its `}`.
2. A frame holds the **values** of the locals, plus the return address and the saved `rbp`.
3. `rbp` is the bookmark of the **current** frame: minus = locals, plus = parameters.
4. Hex subtraction: compare only the digits that differ. `0x40` = 64.
5. Recursion: the values flow **up** the stack as the frames return. Fill trace tables from
   the bottom.
6. A result that you don't store or print is thrown away (Ex 5's `sumTo(4);`, Day 8).
