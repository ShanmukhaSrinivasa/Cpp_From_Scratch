# Day 9 — Scope & the Call Stack

**Goal for today:**
1. **Scope:** where in your code a variable's name can be used.
2. **Lifetime:** when a variable is born and when it disappears.
3. **The call stack:** where function variables actually live in memory, and why every call
   gets fresh ones.
4. Explain three mysteries from earlier days: why uninitialized variables hold "garbage"
   (Day 2), what `16(%rbp)` meant (Days 6 and 8), and why a function that calls itself forever
   crashes.

> **New today: "Check yourself" boxes.** After each section there are one or two quick
> questions. Try to answer them **in your head first**, then click "Answer" to check. If you
> get one wrong, re-read that section before moving on. Your NOTES questions also say which
> section has the answer now. If something still isn't explained well enough, write
> **"? I don't get: …"** in NOTES, and I'll explain it in the review. Not knowing is
> normal: it's the course's job to give you the information, not yours to guess it.

---

## 0. Quick fixes from Day 8

You fixed `isInRange` (`||` instead of `&&`). 👍 Four small things:

**a) It's the *compiler* that reads top to bottom, not the program.** When the program
*runs*, it always starts at `main`, wherever `main` is in the file. But when the compiler
*translates* the file, it reads it once, top to bottom. So it must have seen a function (or
its declaration) before the line that calls it.

**b) Copy error messages from the terminal, not from VS Code.** The red squiggle in VS Code
comes from a different checker, called IntelliSense, and it words things differently. The
real g++ message for `int x = sayHello();` is `void value not ignored as it ought to be`.

**c) The return value comes back in `eax`.** Your `call`/`ret` note was right, and that's
the missing half. You'll see it again today.

**d) A return value you don't store is thrown away.** In Ex 2, `clamp(health, 0, 100);` on
its own line changed nothing: write `health = clamp(health, 0, 100);`. And in Ex 4,
`sign(1)` returned `-1`, because your code checked `x > 1` instead of `x > 0`.

---

## 1. Warm-up: what you need for today

Today is about **memory**, so here are the four facts it builds on. You've seen them all
before; this is a quick refresh.

### a) Memory is a long row of numbered bytes (Day 2, Day 3)
Imagine one very long street of tiny houses, each holding **1 byte**. Each house has a
number: its **address**. An `int` is 4 bytes, so it takes up **4 houses in a row**. When we
say "a variable lives at address X", we mean "its bytes start at house number X".

### b) Hexadecimal, in two minutes
Addresses are huge numbers, so they're printed in **hexadecimal** (base 16), marked with
`0x`. Decimal has 10 digits (0–9). Hex has 16: `0 1 2 3 4 5 6 7 8 9 a b c d e f`, where
`a` = 10 … `f` = 15. Each place is worth 16 times the one to its right:

| Hex | Means | Decimal |
|---|---|---|
| `0x10` | 1 × 16 | 16 |
| `0x20` | 2 × 16 | 32 |
| `0x40` | 4 × 16 | 64 |
| `0x3c` | 3 × 16 + 12 | 60 |

You'll only need to **subtract two addresses** today, and only the last two digits will
differ. For example, `0x...fc` − `0x...bc`: `fc` − `bc` = `40` in hex = **64 bytes**.

### c) Registers vs memory (Day 8)
A **register** is one of a few tiny storage slots *inside* the CPU (`eax`, `ecx`, `edx`…).
They're super fast, but there are very few of them. **Memory** is the huge, slower street of
bytes. Variables live in memory. The CPU copies values into registers to work on them.

### d) `call` and `ret` (Day 8)
`call` **saves the return address** (where to come back to) and then jumps to the function.
`ret` jumps back to that saved address. Today you'll see **where** it's saved.

<details><summary><b>Check yourself:</b> an <code>int</code> starts at address <code>0x100</code>. Which addresses do its 4 bytes use? And what is <code>0x30</code> in decimal?</summary>

`0x100`, `0x101`, `0x102`, `0x103`. And `0x30` = 3 × 16 = **48**.
</details>

---

## 2. Scope: where a name can be used

A variable's **scope** is the part of the code where its name is known. The rule is simple:

> **A variable declared inside `{ }` exists from its declaration to the closing `}` of that
> block.**

A block is any pair of curly braces: a function body, an `if`, a loop, or even plain
`{ }` on its own.

```cpp
#include <iostream>

int main()
{
    int health = 100;

    if (health > 50)
    {
        int bonus = 10;
        std::cout << "health + bonus = " << health + bonus << "\n";
    }

    std::cout << bonus << "\n";

    for (int i = 0; i < 3; i++)
    {
    }
    std::cout << i << "\n";
    return 0;
}
```
g++ says:
```
scope1.cpp:13:18: error: 'bonus' was not declared in this scope
   13 |     std::cout << bonus << "\n";
      |                  ^~~~~
scope1.cpp:18:18: error: 'i' was not declared in this scope
   18 |     std::cout << i << "\n";
      |                  ^
```
- `bonus` was declared inside the `if`'s braces, so it disappeared at that `}`.
- `i` was declared in the `for (...)`, so it belongs to the loop and is gone after it.
- `health` is usable inside the `if` because the `if` block is **inside** `main`'s block.
  Inner blocks can see outward, but outer blocks can't see inward.

It's the same error as Day 8's "`sayHello` was not declared in this scope", and now you
know what the word **scope** means in it.

### Same name, different functions = different variables
```cpp
void heal()   { int amount = 50; }
void damage() { int amount = 20; }
```
These are two completely separate variables that just happen to share a name. Each one
belongs to its own function. That's why, on Day 8, `heal`'s `health` and `main`'s `health`
never interfered: they're in different scopes.

### Shadowing: an inner name hides an outer one
```cpp
#include <iostream>

int main()
{
    int score = 10;
    {
        int score = 99;      // a NEW variable, also called score
        std::cout << "inside:  " << score << "\n";
    }
    std::cout << "outside: " << score << "\n";
    return 0;
}
```
Output:
```
inside:  99
outside: 10
```
Inside the inner block, the name `score` means the **inner** variable. The outer one still
exists, but it's hidden ("shadowed"). This is legal, and it's a classic source of bugs: you
think you're changing one variable, but you're changing another. `-Wall` does **not** warn
about it. The extra flag `-Wshadow` does:
```
shadow.cpp:7:13: warning: declaration of 'score' shadows a previous local [-Wshadow]
```

<details><summary><b>Check yourself:</b> a variable is declared inside a <code>while</code> loop's body. Can you use it after the loop? Why?</summary>

No. It was declared inside the loop's `{ }`, so its scope ends at the loop's closing `}`.
If you need the value after the loop, declare the variable **before** the loop.
</details>

---

## 3. Lifetime: born and destroyed, every time

Scope is about **where** a name works. **Lifetime** is about **when** the variable exists in
memory. For the variables we've used so far (called **local variables**), the two match: a
local is **created** when its declaration runs, and **destroyed** at the closing `}`.

That means **every call to a function gets brand-new local variables**:
```cpp
#include <iostream>

void countCalls()
{
    int calls = 0;
    calls++;
    std::cout << "calls = " << calls << "\n";
}

int main()
{
    countCalls();
    countCalls();
    countCalls();
    return 0;
}
```
Output:
```
calls = 1
calls = 1
calls = 1
```
Not 1, 2, 3! Each call creates a fresh `calls`, sets it to 0, adds 1, prints it, and then
destroys it. Nothing survives from one call to the next.

**Unity comparison:** a local variable inside `Update()` is recreated every frame, too. To
remember something between frames, you use a **field** of the class. C++ has the same idea
with classes (Phase 2). Until then, there's one other way: a global variable.

<details><summary><b>Check yourself:</b> why did your Day 8 game keep <code>wins</code> in <code>main</code> instead of in <code>playRound</code>?</summary>

Because `playRound`'s locals are destroyed when it returns, at the end of every game. `wins`
must survive across many games, so it must live somewhere that lasts longer: `main`, which
runs for the whole program.
</details>

---

## 4. Global variables

A variable declared **outside every function** is a **global** variable:
```cpp
#include <iostream>

int totalHits = 0;          // global: outside every function

void hit()
{
    int hitsThisCall = 0;   // local: fresh every call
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
Output:
```
hitsThisCall = 1, totalHits = 1
hitsThisCall = 1, totalHits = 2
hitsThisCall = 1, totalHits = 3
```
A global's **scope** is the whole file (below its declaration), and its **lifetime** is the
whole program. It's created before `main` starts, and it isn't on the stack at all (it lives
in a separate, fixed area of memory).

**So why not make everything global?** Because **any** function can change it. When a
global has a wrong value, the bug could be in *any* function in the program. With locals
and parameters, you can see exactly what each function gets and gives back. This is the
same reason Unity developers are warned about overusing `static` fields and singletons.
Rule of thumb for now: **use locals and parameters; avoid global variables.** (On Day 13,
you'll meet the one kind of global that's fine everywhere: constants that never change.)

<details><summary><b>Check yourself:</b> a global <code>int lives = 3;</code> and a function that declares its own <code>int lives = 0;</code> and then does <code>lives--</code>. What happens to the global?</summary>

Nothing. The function's `lives` is a **local** that shadows the global. `lives--` changes
the local (to -1), which is destroyed when the function returns. The global stays 3.
</details>

---

## 5. The call stack: where locals really live

Here's the big question: if every call gets fresh local variables, **where** in memory are
they put, and how does the computer clean them up so fast?

The answer is the **call stack**: a region of memory (on your setup, **2 MB**) that works
like a **stack of plates**:
- When a function is **called**, a new plate goes **on top**. This plate is called a **stack
  frame**, and it holds that call's local variables, its parameters, and the **return
  address** (where to go back to).
- When the function **returns**, its plate is taken **off the top**. All its locals are gone
  in one step. Nothing is erased: that memory is simply considered free.
- The function currently running is always the **top** plate.

### See it for yourself
`&x` means "the address where `x` lives". You'll learn all about `&` on Day 15; today, use it
just to **look**:

```cpp
#include <iostream>

void level3()
{
    int c = 3;
    std::cout << "level3: c lives at " << &c << "\n";
}

void level2()
{
    int b = 2;
    std::cout << "level2: b lives at " << &b << "\n";
    level3();
}

int main()
{
    int a = 1;
    std::cout << "main:   a lives at " << &a << "\n";
    level2();
    level3();
    return 0;
}
```
A real run:
```
main:   a lives at 0x55609ffcfc
level2: b lives at 0x55609ffcbc
level3: c lives at 0x55609ffc7c
level3: c lives at 0x55609ffcbc
```
(The addresses change every run, because Windows starts the stack at a random place for
security. But the **differences** between them stay the same.)

Read it carefully:
1. **Each deeper call is at a lower address.** `fc` → `bc` → `7c`: each step is `0x40` =
   **64 bytes** lower. The stack **grows downwards**, towards smaller addresses. Each frame
   here is 64 bytes.
2. **The last line is the key.** The second call to `level3` (straight from `main`) put `c`
   at `...cbc`: exactly where `level2`'s `b` used to be! `level2` had returned, its plate was
   taken off, and the next call simply **reused** the same spot.

Here's the stack at the moment of the first `level3` call:
```
 higher addresses
 ┌─────────────────────────────┐
 │ main's frame      a = 1     │  ...fcfc
 ├─────────────────────────────┤
 │ level2's frame    b = 2     │  ...fcbc   (64 bytes lower)
 ├─────────────────────────────┤
 │ level3's frame    c = 3     │  ...fc7c   ← top of the stack (running now)
 └─────────────────────────────┘
 lower addresses   (the stack grows DOWN)
```
And after `level2` and `level3` have returned and `main` calls `level3` directly:
```
 ┌─────────────────────────────┐
 │ main's frame      a = 1     │  ...fcfc
 ├─────────────────────────────┤
 │ level3's frame    c = 3     │  ...fcbc   ← the SAME memory level2 used
 └─────────────────────────────┘
```

**Why is this so fast?** The CPU keeps the address of the top of the stack in a register
called **`rsp`** (the **stack pointer**). Making room for a frame is a **single subtraction**
from `rsp`, and removing it is a single addition. Compare that with Unity's `new` on a
class, which asks the garbage-collected heap for memory. That's why game programmers love
the stack. (The heap is Day 18.)

<details><summary><b>Check yourself:</b> <code>main</code>'s variable is at <code>0x...e1c</code> and the next function's is at <code>0x...ddc</code>. How big is that frame, and which way did the stack grow?</summary>

`1c` − `dc` doesn't work directly, so compare the last three digits: `e1c` − `ddc` = `040`
= **64 bytes**. The new address is **lower**, so the stack grew **downwards**.
</details>

---

## 6. Explained: the "garbage" in uninitialized variables

On Day 2, you learned that an uninitialized variable holds "garbage". Now you can see where
the garbage comes from:

```cpp
#include <iostream>

void setSecret()
{
    int secret = 42;
    std::cout << "setSecret: secret = " << secret << "\n";
}

void readLeftover()
{
    int leftover;              // NOT initialized
    std::cout << "readLeftover: leftover = " << leftover << "\n";
}

int main()
{
    setSecret();
    readLeftover();
    return 0;
}
```
g++ warns:
```
garbage.cpp:12:61: warning: 'leftover' is used uninitialized [-Wuninitialized]
```
And the output (with your g++, without optimization):
```
setSecret: secret = 42
readLeftover: leftover = 42
```
`readLeftover` printed **42**, a value it never set! Both functions are called from `main`,
so both get a frame in **the same spot** on the stack. `leftover` landed in exactly the bytes
where `secret` used to be. When `setSecret` returned, nothing erased its `42`: the memory was
only marked as free. "Garbage" is simply **whatever the previous user of that memory left
behind**.

This is **undefined behaviour**: it might print 42, 0 or anything else, especially with
optimization on. Don't rely on it. The lesson is the Day 2 rule, now with a reason: **always
initialize your variables.**

---

## 7. A function that calls itself

A function can call **itself**. This is called **recursion**. Every call gets its own frame,
with its own copy of `n`:

```cpp
#include <iostream>

void countdown(int n)
{
    std::cout << "countdown(" << n << ") starts\n";
    if (n > 0)
    {
        countdown(n - 1);
    }
    std::cout << "countdown(" << n << ") ends\n";
}

int main()
{
    countdown(3);
    return 0;
}
```
Output:
```
countdown(3) starts
countdown(2) starts
countdown(1) starts
countdown(0) starts
countdown(0) ends
countdown(1) ends
countdown(2) ends
countdown(3) ends
```
Why do the "ends" come out in **reverse** order? Picture the plates. At the deepest point,
four frames are stacked, each with its own `n`:
```
 ┌──────────────────┐
 │ main             │
 │ countdown  n = 3 │   waiting for countdown(2) to finish
 │ countdown  n = 2 │   waiting for countdown(1) to finish
 │ countdown  n = 1 │   waiting for countdown(0) to finish
 │ countdown  n = 0 │   ← top: n is not > 0, so no more calls. It prints "ends" and returns.
 └──────────────────┘
```
The top plate finishes first. Then the one under it continues from where it was waiting,
prints its own "ends" (with **its own** `n`), and returns, and so on down the stack.
**Last in, first out.**

The `if (n > 0)` is essential. It's called the **base case**: the point where the function
stops calling itself. Without it…

### Stack overflow
```cpp
#include <iostream>

int depth = 0;

void forever()
{
    depth++;
    if (depth % 10000 == 0)
    {
        std::cout << "depth " << depth << std::endl;
    }
    forever();
}

int main()
{
    forever();
    return 0;
}
```
g++ even warns you:
```
overflow.cpp:5:6: warning: infinite recursion detected [-Winfinite-recursion]
```
Running it printed `depth 10000`, `20000`, `30000`, `40000`, and then the program
**crashed** with exit code **`-1073741571`** (Windows' code for "stack overflow"). Each call
here uses a 48-byte frame, and 2 MB ÷ 48 bytes ≈ 43,690 frames. After that, there are no more
plates: the stack is full. This is a **stack overflow**, the same crash as Unity's
`StackOverflowException` (and the name of the famous website).

<details><summary><b>Check yourself:</b> in <code>countdown(3)</code>, how many different variables called <code>n</code> exist at the deepest moment?</summary>

**Four**: one in each frame, holding 3, 2, 1 and 0. Each call gets its own fresh
parameter, as a copy (Day 8).
</details>

---

## 8. Underneath: a frame in assembly

Now the Day 8 assembly makes sense. Take:
```cpp
int addOne(int x)
{
    int result = x + 1;
    return result;
}

int main()
{
    int a = 5;
    int b = addOne(a);
    return b;
}
```
`g++ -S -O0`, without the lines that start with a dot:
```asm
_Z6addOnei:
    pushq %rbp              ; ① save main's frame marker
    movq  %rsp, %rbp        ; ② rbp = "the base of MY frame"
    subq  $16, %rsp         ; ③ make room: move the stack top down 16 bytes
    movl  %ecx, 16(%rbp)    ;    store the argument x (above my base)
    movl  16(%rbp), %eax
    addl  $1, %eax          ;    x + 1
    movl  %eax, -4(%rbp)    ;    result = ...  (a local: BELOW my base)
    movl  -4(%rbp), %eax    ;    return value → eax
    addq  $16, %rsp         ; ④ give the 16 bytes back
    popq  %rbp              ; ⑤ restore main's frame marker
    ret                     ; ⑥ jump to the saved return address

main:
    pushq %rbp
    movq  %rsp, %rbp
    subq  $48, %rsp         ;    main's frame: 48 bytes
    call  __main
    movl  $5, -4(%rbp)      ;    a = 5           (main's local, at -4)
    movl  -4(%rbp), %eax
    movl  %eax, %ecx        ;    copy a into ecx (the argument)
    call  _Z6addOnei        ;    pushes the return address, then jumps
    movl  %eax, -8(%rbp)    ;    b = the result  (main's local, at -8)
```

Two registers run the whole stack:
- **`rsp`** (stack pointer) always points at the **top** of the stack. It moves as things
  are pushed and frames are made.
- **`rbp`** (base pointer) points at the **base of the current frame**. It stays still
  while the function runs, so the function can find everything by a fixed distance from it.

Steps ①–③ are called the **prologue** (building the frame), and ④–⑥ the **epilogue**
(taking it apart). Every function has them. Here's `addOne`'s frame:
```
 higher addresses
   ...  main's frame (a at -4, b at -8 from MAIN's rbp)
   ─────────────────────────────────
   24(%rbp) ...                     ┐ space main reserved at the bottom of its frame
   16(%rbp)  x  (copy of ecx)       ┘ for the called function's arguments
    8(%rbp)  return address         ← pushed by `call`
    0(%rbp)  main's old rbp         ← pushed by `pushq %rbp`   (rbp points here)
   -4(%rbp)  result                 ← addOne's local
   ─────────────────────────────────  ← rsp (the top) after `subq $16, %rsp`
 lower addresses
```
So now you can read the Day 6 and Day 8 mysteries:
- **Negative offsets** (`-4(%rbp)`, `-8(%rbp)`) are **this function's locals**.
- **Positive offsets** (`16(%rbp)`, `24(%rbp)`) are the **parameters**, stored in a space
  the caller reserved just above the return address. On Windows, every caller always
  reserves **32 bytes** for this (4 arguments × 8 bytes), even if it isn't used. That's
  why, in Day 8's Ex 7, the 5th argument went to `32(%rsp)`: just **past** those 32 bytes.
- **`8(%rbp)`** is the **return address** that `call` saved. That's exactly what `ret` uses
  to jump back.

You don't need to memorize offsets. The picture to keep is: **each call = one frame =
return address + saved `rbp` + locals, stacked downwards; returning pops it off.**

---

## Key ideas to remember
- **Scope** = where a name can be used: from its declaration to the end of its `{ }` block.
  Inner blocks can see outer variables; outer code can't see inner ones.
- Same name in different functions or blocks = **different variables**. An inner one
  **shadows** (hides) an outer one. `-Wshadow` warns about it; `-Wall` doesn't.
- **Lifetime:** a local is created when its declaration runs and destroyed at its `}`.
  **Every call gets fresh locals**, so nothing survives between calls.
- A **global** (declared outside all functions) lives for the whole program, and any
  function can change it, which makes bugs hard to find. Prefer locals and parameters.
- The **call stack** is a 2 MB region of memory. Each call pushes a **stack frame** (return
  address, saved `rbp`, locals). Returning pops it. **Last in, first out.**
- The stack **grows downwards** (to lower addresses). `rsp` points at the top, `rbp` at the
  base of the current frame. A frame is made and freed with a single subtraction/addition.
- "Garbage" in an uninitialized local = whatever an earlier frame left in that memory.
- **Recursion** = a function calling itself. It needs a **base case**, or the stack fills
  up: a **stack overflow** (exit code `-1073741571`).

**Connecting to games:** when Unity shows an error, the lines underneath it are a **stack
trace**:
```
NullReferenceException: Object reference not set to an instance of an object
  Enemy.TakeDamage (System.Int32 amount) (at Assets/Scripts/Enemy.cs:42)
  Bullet.OnTriggerEnter (UnityEngine.Collider other) (at Assets/Scripts/Bullet.cs:17)
```
That's a printout of the **call stack** at the moment of the crash: the top frame first
(`TakeDamage`, where it failed), then who called it (`OnTriggerEnter`), and so on downwards.
You've been reading call stacks for years! And in your own engine, the stack is also why
creating thousands of small temporary values each frame is cheap, while thousands of `new`s
are not (Day 18).

Now go to `EXERCISES.md`.
