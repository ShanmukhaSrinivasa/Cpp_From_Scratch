# Day 8 — Functions: Parameters & Return Values

**Goal for today:**
1. Package code into a **function**: write it once, give it a name, and run it whenever you
   want.
2. Send values **in** (parameters) and get a value **out** (`return`).
3. Understand that parameters are **copies**, which is one of the most important facts in
   C++.
4. See what a function call really is to the CPU: a `call` (a jump that remembers where to
   come back to) and a `ret`.
5. Finally write the "read a number safely" code **once**, instead of copying it into every
   program.

---

## 0. Quick fixes from Day 7

Your game works now, and your seed answer is spot on. Two notes are worth one more look:

**a) "Which loop" is about *why*, not just *where*.** Your answer lists the order of the
whole program, which is right, but the key idea is **how often each thing must change**:
- the generator: **never** (created once, before any loop),
- the secret: once per **game** (and it must *not* change between guesses: that was E2),
- the guess: once per **turn**.

Asking "how often does this change?" tells you which loop a line belongs in. You'll ask the
same question today about *which function* a variable belongs in.

**b) Binary search isn't a C++ thing.** It's a strategy that works anywhere: a dictionary,
a phone book, even "guess the number" with a friend. And the answer to "why **7**?" is the
count: 100 → 50 → 25 → 12 → 6 → 3 → 1, and **2⁷ = 128 ≥ 100**.

Your Day 7 NOTES still have empty sections (milestones, E1–E3). You did the experiments, so
a line each, in your own words, is worth it. `ANSWERS.md` is there to check against
afterwards.

---

## 1. Why functions?

In your Day 7 game, you wrote the "read a number, handle letters, check the range" code
**twice**: once for the difficulty and once for the guess. That's two places to get it
wrong, and two places to fix when you change it. (Remember fixing the range check in one
place but not the other?)

A **function** is a named block of code you can run from anywhere, as many times as you
like. You already use them every day in Unity:

```csharp
void Update() { ... }                 // a function Unity calls every frame
Mathf.Clamp(health, 0, 100);          // a function you call
```

And you've been *writing* one since Day 1: `int main()` is a function. It's the one the
operating system calls to start your program.

## 2. Your first function

```cpp
#include <iostream>

void printBanner()
{
    std::cout << "======================\n";
    std::cout << "    DUNGEON OF DOOM   \n";
    std::cout << "======================\n";
}

int main()
{
    std::cout << "Loading...\n";
    printBanner();
    std::cout << "Game over.\n";
    printBanner();
    return 0;
}
```
Output:
```
Loading...
======================
    DUNGEON OF DOOM   
======================
Game over.
======================
    DUNGEON OF DOOM   
======================
```

Two separate things are happening:
- **Defining** the function (the block above `main`): "here's what `printBanner` means". On
  its own, this **runs nothing**.
- **Calling** it: `printBanner();`. The program jumps into the function, runs its body, and
  then comes **back** to the line after the call and carries on.

The parts of the definition:
```
void        printBanner   ()            { ... }
 │               │         │               │
return type     name     parameters      body
("gives back    (verb!)  (none here)
 nothing")
```
`void` means "this function doesn't give a value back". Name functions with a **verb**
(`printBanner`, `readNumber`, `isEven`): a function *does* something.

## 3. Parameters: sending values in

A function that always prints the same thing is limited. **Parameters** let the caller hand
it values:

```cpp
#include <iostream>

void printHealthBar(int health, int maxHealth)
{
    std::cout << "HP [";
    for (int i = 0; i < maxHealth; i += 10)
    {
        if (i < health)
        {
            std::cout << "#";
        }
        else
        {
            std::cout << "-";
        }
    }
    std::cout << "] " << health << "/" << maxHealth << "\n";
}

int main()
{
    printHealthBar(100, 100);
    printHealthBar(35, 100);
    int bossHealth = 140;
    printHealthBar(bossHealth, 200);
    printHealthBar(0, 50);
    return 0;
}
```
Output:
```
HP [##########] 100/100
HP [####------] 35/100
HP [##############------] 140/200
HP [-----] 0/50
```
Each `#` or `-` stands for 10 HP. The bar for 35 shows four `#` because 0, 10, 20 and 30
are all below 35.

Two words, often mixed up:
- **Parameters** are the variables in the definition: `int health, int maxHealth`.
- **Arguments** are the values you pass in the call: `35, 100`, or `bossHealth, 200`.

The arguments are matched to the parameters **by position**: the first argument goes into
the first parameter, and so on. The names don't matter. `bossHealth` lands in `health`
because it's first.

## 4. Parameters are copies (pass by value)

This is the most important idea today. **Predict** the output before reading on:

```cpp
#include <iostream>

void heal(int health)
{
    health = health + 50;
    std::cout << "inside heal:  health = " << health << "\n";
}

int main()
{
    int health = 30;
    heal(health);
    std::cout << "back in main: health = " << health << "\n";
    return 0;
}
```
Output:
```
inside heal:  health = 80
back in main: health = 30
```

`main`'s `health` is still **30**. When you call `heal(health)`, the function gets its
**own new box** (Day 2) called `health`, and the **value** 30 is **copied** into it. The
function changes its copy. `main`'s box is never touched. The two variables happen to share
a name, but they're two different boxes in memory.

This is called **pass by value**, and it's the default in C++. Unity users have met this
before: when you pass an `int`, a `float` or a `Vector3` (a struct) to a C# method, it's
copied too. In C++, **everything** is passed by value unless you ask otherwise. (Day 17
shows how to pass the *original* box instead.)

So how do you get a changed value back out? With `return`.

## 5. Return values: getting a value out

```cpp
#include <iostream>

int heal(int health, int amount)
{
    int result = health + amount;
    if (result > 100)
    {
        result = 100;
    }
    return result;
}

int main()
{
    int health = 30;
    health = heal(health, 50);
    std::cout << "health = " << health << "\n";

    health = heal(health, 50);
    std::cout << "health = " << health << "\n";

    std::cout << "a potion would give " << heal(10, 25) << "\n";
    heal(health, 5);
    return 0;
}
```
Output:
```
health = 80
health = 100
a potion would give 35
```

- The return type is now `int`: "this function gives back an `int`".
- `return result;` **ends the function immediately** and hands the value back.
- The call `heal(health, 50)` then *becomes* that value, like a variable. That's why you
  can store it (`health = heal(...)`), print it, or use it in maths.
- `health = heal(health, 50);` is the usual pattern: send the value in, store the answer.
- The last line, `heal(health, 5);`, computes 100 and then **throws the result away**. That
  compiles with no warning, and it's a classic bug: the call "did nothing".

### `return` can end a function early
```cpp
int absolute(int x)
{
    if (x < 0)
    {
        return -x;      // finished: the rest is skipped
    }
    return x;
}

void printDamage(int damage)
{
    if (damage <= 0)
    {
        std::cout << "Blocked!\n";
        return;         // a void function can leave early too, with no value
    }
    std::cout << "You take " << damage << " damage.\n";
}
```
`absolute(-7)` and `absolute(7)` both give `7`. `printDamage(12)` prints
`You take 12 damage.` and `printDamage(0)` prints `Blocked!`.

Leaving early is often cleaner than nesting: check the bad cases at the top, `return`, and
let the normal case run at the bottom. It's like `break` for loops, but for the whole
function.

### Calls inside calls
A call is a value, so you can pass it straight into another call:
```cpp
int doubleIt(int x) { return x * 2; }
int addOne(int x)   { return x + 1; }

std::cout << doubleIt(addOne(3)) << "\n";   // 8
std::cout << addOne(doubleIt(3)) << "\n";   // 7
```
It works from the **inside out**: `addOne(3)` runs first and becomes `4`, then `doubleIt(4)`
gives `8`.

### `bool` functions: questions with yes/no answers
```cpp
bool isInRange(int value, int min, int max)
{
    return value >= min && value <= max;
}
```
The comparison itself is already a `bool` (Day 5), so you can return it directly: no `if`
needed. Then the call reads like English:
```cpp
if (!isInRange(guess, 1, maxNumber))
{
    std::cout << "Out of range!\n";
}
```
Name them as yes/no questions: `isEven`, `isInRange`, `hasKey`, `canJump`.

## 6. The compiler reads from top to bottom

Move `sayHello` *below* `main`:
```cpp
#include <iostream>
int main()
{
    sayHello();
    return 0;
}
void sayHello()
{
    std::cout << "Hello!\n";
}
```
g++ says:
```
order.cpp:4:5: error: 'sayHello' was not declared in this scope
    4 |     sayHello();
      |     ^~~~~~~~
```
The compiler reads your file **once, from top to bottom**. When it reaches line 4, it has
never heard of `sayHello`, so it can't check that the call is correct. (C# reads the whole
class first, so order doesn't matter there. C++ is older and stricter.)

Two fixes:
1. Put the functions **above** `main` (what we've done so far).
2. Write a **declaration** (also called a **prototype**) at the top. It's just the first line
   of the function, with a `;` instead of the body:
```cpp
#include <iostream>

int square(int x);      // declaration: "this exists, here's how to call it"
void sayHello();

int main()
{
    sayHello();
    std::cout << square(9) << "\n";     // 81
    return 0;
}

int square(int x)       // definition: the actual code
{
    return x * x;
}

void sayHello()
{
    std::cout << "Hello!\n";
}
```
A declaration is a **promise** to the compiler: "trust me, a function with this name, these
parameter types and this return type exists somewhere". That's enough to check every call.
On Day 24 this becomes **header files** (`.h`): files full of declarations. That's exactly
what `#include <iostream>` gives you.

## 7. What a call really is (underneath)

Let's see the machine code for a tiny function:
```cpp
int add(int a, int b)
{
    int sum = a + b;
    return sum;
}

int main()
{
    int result = add(2, 3);
    return result;
}
```
`g++ -S -O0 add.cpp`, trimmed:
```asm
main:
    movl  $3, %edx          ; 2nd argument (3) goes into register edx
    movl  $2, %ecx          ; 1st argument (2) goes into register ecx
    call  _Z3addii          ; jump to add, and REMEMBER where to come back
    movl  %eax, -4(%rbp)    ; result = whatever add left in eax
    ...

_Z3addii:                   ; this is add
    pushq %rbp              ; set up add's own little area of memory
    movq  %rsp, %rbp
    subq  $16, %rsp
    movl  %ecx, 16(%rbp)    ; COPY argument 1 into parameter a
    movl  %edx, 24(%rbp)    ; COPY argument 2 into parameter b
    movl  16(%rbp), %edx
    movl  24(%rbp), %eax
    addl  %edx, %eax        ; a + b
    movl  %eax, -4(%rbp)    ; sum = ...
    movl  -4(%rbp), %eax    ; put the return value in eax
    addq  $16, %rsp         ; clean up add's area
    popq  %rbp
    ret                     ; jump BACK to just after the call
```

What this shows:
1. **Arguments travel in registers.** A register is a tiny, super-fast storage slot inside
   the CPU itself. On Windows 64-bit, the first four arguments go in `ecx`, `edx`, `r8d`,
   `r9d`. (With more than four, the rest go into memory.)
2. **Parameters are copies.** The function copies `ecx` and `edx` into its **own** memory
   (`16(%rbp)`, `24(%rbp)`). That's §4 in machine code: the function never sees `main`'s
   variables, only copies of their values. (You saw `16(%rbp)` on Day 6: that was the
   parameter `n` in `sumTo`.)
3. **The return value comes back in `eax`.** `return sum;` puts `sum` in `eax`, and the
   caller picks it up from there.
4. **`call` is a jump that remembers.** Unlike the `jmp` from Day 5, `call` first saves the
   **return address** (where to come back to), and then jumps. `ret` jumps back to that
   address. That's how one `printBanner` can be called from two places and always return to
   the right one.
5. **The name is `_Z3addii`, not `add`.** The compiler stores the parameter types in the
   name: `3add` is the name (3 letters), and `ii` means `(int, int)`. This is called **name
   mangling**. It's how C++ allows two functions with the same name but different
   parameters (overloading, coming later).

Where does the return address get saved, and what is that "little area of memory" with
`%rbp`? That's the **call stack**, and it's the whole of **tomorrow's** lesson.

**Is a function call slow?** It's a handful of instructions: copy arguments, `call`, set up,
`ret`. With optimization on (`-O2`), the compiler often **inlines** small functions: it
pastes the body in where you called it, so the call costs nothing at all. Write functions
for clarity, and let the compiler worry about speed.

## 8. Common mistakes (all real g++ messages)

**Wrong number of arguments:**
```cpp
int add(int a, int b) { return a + b; }
...
add(2);          // error: too few arguments to function 'int add(int, int)'
add(2, 3, 4);    // error: too many arguments to function 'int add(int, int)'
```

**Using the "value" of a `void` function:**
```cpp
int x = sayHello();   // error: void value not ignored as it ought to be
```
`sayHello` gives nothing back, so there's nothing to store.

**Forgetting the parentheses:**
```cpp
sayHello;    // warning: statement is a reference, not call, to function 'sayHello'
```
Without `()`, you only *named* the function. Nothing runs. It's only a **warning**, which
is one more reason to always compile with `-Wall`.

**Forgetting to return a value:**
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
}    // warning: control reaches end of non-void function [-Wreturn-type]
```
What does `sign(0)` give back? **Nothing**: it reaches the closing `}` without a `return`.
That's **undefined behaviour**. On your g++, the compiler puts a trap instruction (`ud2`) at
that spot, and the program **crashes** with exit code `-1073741795` ("illegal instruction").
Other compilers may just give back garbage. The warning is telling you about a real crash,
so never ignore it.

(When I ran it, even the lines printed *before* the crash were lost, because they were still
waiting in the output buffer when the program died. That's the Day 3 `"\n"` vs `std::endl`
story: `std::endl` flushes, and with it, those lines did appear.)

## 9. The payoff: write the input code once

Here's the code you wrote twice in your game, now as **one** function:

```cpp
#include <iostream>
#include <limits>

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
        return value;      // a good number: leave the loop AND the function
    }
}

int main()
{
    std::cout << "Choose difficulty (1-3): ";
    int difficulty = readNumber(1, 3);

    std::cout << "Your guess (1-100): ";
    int guess = readNumber(1, 100);

    std::cout << "difficulty " << difficulty << ", guess " << guess << "\n";
    return 0;
}
```
A real run, typing `abc`, `7`, `2`, then `0`, `xyz`, `55`:
```
Choose difficulty (1-3): Numbers only, please: Between 1 and 3, please: Your guess (1-100): Between 1 and 100, please: Numbers only, please: difficulty 2, guess 55
```
(In a real terminal, each of your answers appears on its own line.)

Look how `main` reads now: almost like plain English. The messy details live in **one**
place. If you find a bug in `readNumber`, you fix it once, and every caller is fixed. And
notice the `return` **inside** the `while (true)`: it leaves the loop *and* the function at
once.

---

## Key ideas to remember
- A **function** is a named block of code. **Defining** it runs nothing; **calling** it
  (`name(...)`) runs it and then comes back to the line after the call.
- The **return type** says what comes back (`int`, `bool`…), or `void` for nothing.
- **Parameters** are the variables in the definition; **arguments** are the values in the
  call. They're matched **by position**.
- Parameters are **copies** (pass by value). Changing a parameter never changes the
  caller's variable. To get a result out, `return` it and store it:
  `health = heal(health, 50);`.
- `return` ends the function **immediately**, even from inside a loop. A non-`void`
  function must return a value on **every** path, otherwise it's undefined behaviour (a
  crash with your g++).
- The compiler reads **top to bottom**: define a function above its first use, or declare it
  first with a **prototype** (`int square(int x);`).
- Underneath: arguments go in registers (`ecx`, `edx`, `r8d`, `r9d` on Windows), the
  function copies them into its own memory, `call` saves the return address and jumps,
  the result comes back in `eax`, and `ret` jumps back.
- Name functions with **verbs** (`readNumber`), and `bool` functions as questions
  (`isInRange`).

**Connecting to games:** a game engine is thousands of small functions:
`updatePlayer()`, `checkCollision()`, `drawSprite()`. Unity's `Update()`, `Start()` and
`OnCollisionEnter()` are functions the engine **calls** for you at the right moment. When
you build your own engine, *you* will write the loop that calls them. `Mathf.Clamp`,
`Mathf.Abs` and `Vector3.Distance` are exactly the kind of small functions you're writing
today, and in Exercise 2 you'll write your own `clamp`.

Now go to `EXERCISES.md`.
