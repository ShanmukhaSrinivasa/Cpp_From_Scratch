# C++ Glossary & Daily Review

Every important word, rule and fact from the course, in one place, written to be **read
again and again**. Each entry says which day taught it, so you can go back to the full
lesson.

Parts 1–6 cover what you've **already learned**. Part 7 is a short **preview** of words
you'll meet later, so they won't feel strange when you see them online or in Unity docs.

All numbers here (sizes, limits, exit codes, error messages) were checked on your
compiler: MinGW **g++ 16.1**, Windows 64-bit.

---

## How to use this every day (10–15 minutes)

1. **Read one part a day**, in order. When you reach the end, start again. Each round, it
   gets faster and you'll notice more.
2. **Say each definition out loud, or write it, without looking.** Cover the right column
   of a table with your hand or a sheet of paper, and read only the term. If you can explain
   it the way you'd explain it to a friend, you know it.
3. **Mark what you can't explain** with a ★ in your own copy, or keep a list in a notes file.
   Re-read that day's lesson for every ★.
4. **Do the "Quick self-test" at the end of each part** before opening the answers.
5. When a word confuses you, type **"explain X again"** and I'll explain it a different way.

This file grows with the course: each new day's terms get added here.

---

## Contents
- [Part 1 — Programs, compiling and the machine](#part-1--programs-compiling-and-the-machine) (Days 1, 3, 5, 8, 9)
- [Part 2 — Variables, types and binary](#part-2--variables-types-and-binary) (Days 2, 3)
- [Part 3 — Operators, input and output](#part-3--operators-input-and-output) (Days 4, 5)
- [Part 4 — Control flow: decisions and loops](#part-4--control-flow-decisions-and-loops) (Days 5, 6, 7)
- [Part 5 — Functions, scope and the call stack](#part-5--functions-scope-and-the-call-stack) (Days 8, 9)
- [Part 5½ — Assembly track](#part-5--assembly-track) (Assembly lessons)
- [Part 6 — Arrays](#part-6--arrays) (Day 10)
- [Part 7 — Coming later: a preview](#part-7--coming-later-a-preview)
- [Appendix A — Error and warning messages you've met](#appendix-a--error-and-warning-messages-youve-met)
- [Appendix B — Rules of thumb](#appendix-b--rules-of-thumb)
- [Appendix C — C# (Unity) vs C++ at a glance](#appendix-c--c-unity-vs-c-at-a-glance)
- [Appendix D — Numbers worth knowing](#appendix-d--numbers-worth-knowing)

---

## Part 1 — Programs, compiling and the machine

### The machine
| Term | Meaning | Day |
|---|---|---|
| **CPU** | The chip that runs your program. It can only do very simple steps (instructions): copy a number, add, compare, jump. It does billions per second. | 1 |
| **Instruction** | One tiny step the CPU can do, like "add these two numbers" or "jump to another place in the code". | 1 |
| **Memory (RAM)** | A very long row of numbered boxes, each holding **1 byte**. Your variables live here while the program runs. | 1 |
| **Address** | The number of a memory box. "A variable lives at address X" means its bytes start at box X. Printed in hex, like `0x5ffe9c`. | 1, 9 |
| **Register** | One of a few tiny, super-fast storage slots **inside** the CPU (`eax`, `ecx`, `edx`, `rsp`, `rbp`…). The CPU copies values from memory into registers to work on them. | 8 |
| **Machine code** | The CPU's own language: instructions as bytes. This is what's inside an `.exe`. | 1 |
| **Assembly** | Machine code written as readable words (`movl`, `addl`, `call`, `ret`). One assembly line ≈ one CPU instruction. See yours with `g++ -S`. | 5, 8 |

### Building a program
| Term | Meaning | Day |
|---|---|---|
| **Source code** | The text you write (`.cpp` files). The CPU can't run it directly. | 1 |
| **Compiler** | The program (`g++`) that **translates** your source code into machine code. It also checks your code and reports errors. | 1 |
| **Compiling** | Translating source to machine code. Happens **once**, before running. | 1 |
| **Executable (`.exe`)** | The file the compiler produces. Running it makes the CPU do your program. | 1 |
| **Compile time** | When the compiler is working on your code. Errors here mean **no `.exe` is made**. Variable *names* only exist at compile time. | 1, 2 |
| **Run time** | When the `.exe` is actually running. Crashes and wrong output happen here. | 1, 2 |
| **Compiler error** | A problem that stops compiling, so no `.exe`. Format: `file:line:column: error: message`. **Fix the first one first**: later errors are often caused by it. | 1 |
| **Compiler warning** | "This compiles, but it's probably a bug." The `.exe` is still made. Treat every warning as a bug. | 1, 8 |
| **`-std=c++20`** | Use the C++20 version of the language. | 1 |
| **`-Wall -Wextra`** | Turn on most warnings. Always use them. | 1 |
| **`-o name.exe`** | Choose the output file's name. | 1 |
| **`-S`** | Stop after translating to assembly; write a `.s` file instead of an `.exe`. | 5 |
| **`-O0` / `-O2`** | Optimization off / on. With `-O2`, the compiler rewrites your code to be faster (for example, by inlining functions). `-O0` keeps the assembly close to what you wrote. | 5, 8 |
| **Exit code** | The number a program hands back to the operating system when it ends. `return 0;` from `main` means "success". In PowerShell: `echo $LASTEXITCODE`. | 1, 8 |

### The pieces of a program
| Term | Meaning | Day |
|---|---|---|
| **`main()`** | The function where **every** program starts running, wherever it is in the file. Its return value becomes the exit code. | 1 |
| **Statement** | One instruction in C++, ending with `;`. | 1 |
| **Block** | Code between `{` and `}`. It groups statements, and it defines a **scope**. | 1, 9 |
| **`#include <...>`** | "Paste in this library's code before compiling." `<iostream>` gives you `std::cout` and `std::cin`. | 1 |
| **`std::`** | "This comes from the **st**andar**d** library", the toolbox that comes with every C++ compiler. | 1 |
| **Comment** | `// text` is ignored by the compiler. It's a note for humans. | 1 |
| **Undefined behaviour (UB)** | Code that breaks C++'s rules in a way the compiler isn't required to catch. Anything can happen: garbage values, crashes, or seeming to work today and failing tomorrow. Examples: reading an uninitialized variable, integer division by zero, signed `int` overflow, a missing `return`. | 2, 3, 4, 8 |

<details><summary><b>Quick self-test (Part 1)</b></summary>

1. What's the difference between a compile-time error and a run-time crash?
2. You get 12 errors. Which one do you fix first, and why?
3. What is a register, and how is it different from memory?

**Answers:**
1. A compile-time error is found by the compiler, so no `.exe` is made. A run-time crash
   happens while the `.exe` runs.
2. The **first** one: later errors are often confused side effects of it.
3. A register is a tiny, very fast slot *inside* the CPU, and there are very few of them.
   Memory is huge and slower, and it's outside the CPU.
</details>

---

## Part 2 — Variables, types and binary

### Variables
| Term | Meaning | Day |
|---|---|---|
| **Variable** | A **named box in memory** that holds one value of one type. The name only exists at compile time. At run time, there's just an address and bytes. | 2 |
| **Declaration** | Creates the variable (reserves its box): `int score;` | 2 |
| **Initialization** | Gives it a value **at the moment it's created**: `int score = 0;` or `int score{0};` | 2 |
| **Assignment** | Changes the value of a variable that **already exists**: `score = 5;` | 2 |
| **Uninitialized variable** | Declared without a value. Reading it is **undefined behaviour**: you get "garbage", meaning whatever bytes were left in that memory (often from an earlier function's frame, Day 9). **Always initialize.** | 2, 9 |
| **`{}` initialization** | `int x{5};`. It's stricter than `=`: it refuses conversions that lose data (`int x{3.7};` is an error). | 2 |
| **Narrowing conversion** | Converting to a type that can't hold the whole value (a `double` to an `int` loses the decimals). | 2 |
| **Literal** | A value written directly in the code: `42`, `3.14`, `'A'`, `"hello"`, `true`. | 2 |
| **Identifier** | A name you choose (for a variable or function). Letters, digits and `_`, not starting with a digit, and not a keyword like `int`. Case matters: `Score` ≠ `score`. | 2 |

### Types
A **type** tells the compiler how many bytes a value takes, and what those bits mean.

| Type | Size (your g++) | Holds | Example | Day |
|---|---|---|---|---|
| `bool` | 1 byte | `true` / `false` (stored as 1 / 0) | `bool alive = true;` | 2, 3 |
| `char` | 1 byte | one character, which is really a small number (ASCII) | `char grade = 'A';` | 2, 3 |
| `int` | 4 bytes | whole numbers, −2,147,483,648 to 2,147,483,647 | `int hp = 100;` | 2, 3 |
| `unsigned int` | 4 bytes | whole numbers ≥ 0: 0 to 4,294,967,295 | `unsigned u = 3;` | 3 |
| `long long` | 8 bytes | very big whole numbers | `long long big = 10000000000;` | 3 |
| `float` | 4 bytes | decimals, about **6–7** correct digits | `float speed = 5.5f;` | 3 |
| `double` | 8 bytes | decimals, about **15** correct digits. The default for decimals in C++. | `double pi = 3.14159;` | 2, 3 |
| `std::string` | (varies) | text; needs `#include <string>` | `std::string name = "Geralt";` | 2 |

(On Windows, `long` is 4 bytes, the same as `int`. On Linux it's 8. That's why people use
`int` or `long long` instead.)

| Term | Meaning | Day |
|---|---|---|
| **Signed / unsigned** | A **signed** type can be negative (`int`). An **unsigned** one can't, but goes twice as high. An unsigned value going below 0 **wraps around** to a huge number: `0u - 1` = 4,294,967,295. | 3, 6 |
| **Overflow** | A result too big (or too small) for its type. For `int`, it **wraps around silently**: 2,147,483,647 + 1 → −2,147,483,648. No error, and usually no warning. (For signed `int`, it's technically undefined behaviour.) | 3 |
| **ASCII** | The table that maps characters to numbers: `'A'` = 65, `'a'` = 97, `'0'` = 48. A `char` is just that number. | 3 |
| **`static_cast<type>(value)`** | Converts a value to another type, on purpose and visibly: `static_cast<int>('A')` → 65. | 3 |
| **Floating-point approximation** | `float`/`double` store most decimals **approximately**: `0.1 + 0.2 == 0.3` is **false**. Never compare decimals with `==`. | 3 |
| **`std::boolalpha`** | Makes `cout` print `true`/`false` instead of `1`/`0`. | 3 |

### Binary and hexadecimal
| Term | Meaning | Day |
|---|---|---|
| **Bit** | One binary digit: `0` or `1`. The smallest unit of data. | 3 |
| **Byte** | 8 bits. It can hold 2⁸ = **256** different patterns (0–255). The smallest thing with its own address. | 3 |
| **Binary (base 2)** | Counting with only 0 and 1. Each place is worth double the one to its right: 1, 2, 4, 8, 16… `1011` = 8 + 2 + 1 = 11. Written in C++ as `0b1011`. | 3 |
| **Hexadecimal (base 16)** | Digits `0–9` then `a–f` (10–15). Each place is worth 16× the one to its right. Written with `0x`: `0x40` = 4 × 16 = 64. Addresses are printed in hex. One hex digit = exactly 4 bits. | 3, 9 |
| **Powers of 2** | 2¹⁰ = 1,024 (about a thousand: 1 KB), 2²⁰ ≈ a million (1 MB), 2³⁰ ≈ a billion (1 GB). n bits can tell apart 2ⁿ different values. | 3, 7 |

<details><summary><b>Quick self-test (Part 2)</b></summary>

1. What's the difference between initialization and assignment?
2. What does `int x = 2147483647; x = x + 1;` leave in `x`, and do you get an error?
3. Why is `0.1 + 0.2 == 0.3` false?
4. What is `0x20` in decimal? What is binary `110` in decimal?

**Answers:**
1. Initialization gives a value when the variable is **created**. Assignment changes a
   variable that already exists.
2. −2,147,483,648 (it wraps around). There's no error, and usually no warning.
3. Neither 0.1 nor 0.2 can be stored exactly in binary, so the sum is very slightly off.
4. `0x20` = 2 × 16 = **32**. `110` = 4 + 2 = **6**.
</details>

---

## Part 3 — Operators, input and output

### Expressions and operators
| Term | Meaning | Day |
|---|---|---|
| **Expression** | Anything that produces a value: `5`, `x`, `x + 1`, `health > 0`, `add(2, 3)`. | 4 |
| **Operator / operand** | In `a + b`, `+` is the operator, and `a` and `b` are the operands. | 4 |
| **Arithmetic operators** | `+ - * /`, and `%` (remainder, whole numbers only). | 4 |
| **Integer division** | `int / int` gives an `int`: the decimals are **cut off** (toward zero). `7 / 2` = 3, `-7 / 2` = −3. If either side is a `double`, you get decimals: `7.0 / 2` = 3.5. | 4 |
| **Modulo `%`** | The remainder: `7 % 2` = 1. Its sign follows the **left** side: `-7 % 2` = −1. `n % 2 == 0` means "n is even". | 4 |
| **Division by zero** | `int / 0` is undefined behaviour, and on Windows it crashes (exit code `-1073741676`). `double / 0.0` gives `inf` (infinity) and doesn't crash. | 4 |
| **Precedence** | Which operator runs first. `* / %` before `+ -`, then comparisons, then `&&`, then `||`. Same level: left to right. **When unsure, add `()`**. | 4, 5 |
| **The `cout` trap** | `<<` binds tighter than `==`, so `std::cout << a == b;` doesn't do what you mean. Write `std::cout << (a == b);`. | 4 |
| **Compound assignment** | `x += 5` is short for `x = x + 5`. Also `-=`, `*=`, `/=`, `%=`. | 4 |
| **Increment / decrement** | `x++` / `++x` add 1, and `x--` / `--x` subtract 1. They only differ when you use the value in the same expression: `x++` gives the **old** value, `++x` gives the **new** one. | 6 |
| **Comparison operators** | `==` (equal), `!=` (not equal), `<`, `>`, `<=`, `>=`. They produce a `bool`. | 5 |
| **`=` vs `==`** | `=` **stores** a value; `==` **compares**. `if (x = 0)` stores 0, and the condition is false. A classic bug. | 5 |
| **Logical operators** | `&&` AND (both true), `\|\|` OR (at least one true), `!` NOT. | 5 |
| **Short-circuit** | `&&` stops if the left side is false; `\|\|` stops if the left side is true. The right side then never runs. That's useful as a guard: `if (count != 0 && total / count > 5)`. | 5 |
| **Always-true / always-false trap** | `x >= 5 \|\| x <= 5` is always true; `x < 1 && x > 100` is always false. Read the condition on a number line. | 7, 8 |

### Input and output
| Term | Meaning | Day |
|---|---|---|
| **Stream** | A flow of characters. `std::cout` is the output stream (to the screen); `std::cin` is the input stream (from the keyboard). | 1, 4 |
| **`std::cout << x`** | Print `x`. `<<` can be chained: `std::cout << "HP: " << hp << "\n";` | 1 |
| **`std::cin >> x`** | Read one **token** (a piece of text up to the next space or Enter) and convert it to `x`'s type. Reading a `std::string` with `>>` stops at the first space. | 4 |
| **Fail state** | If the text can't be converted (letters into an `int`), `cin` goes into a **failed state**, the variable gets 0, and every later `>>` **does nothing** until you reset it. Check with `std::cin.fail()`. | 4, 5 |
| **`std::cin.clear()`** | **Resets** the failed state, so `cin` works again. It does **not** remove the bad text. | 6 |
| **`std::cin.ignore(max, '\n')`** | **Throws away** the leftover input, up to the end of the line. You need **both** `clear()` and `ignore()` to recover from bad input. | 6 |
| **Buffer** | A waiting area in memory. Typed text waits in the input buffer until something reads it. Printed text waits in the output buffer until it's **flushed** to the screen. | 3, 6 |
| **`"\n"` vs `std::endl`** | Both end the line. `std::endl` also **flushes** the buffer (pushes the text out to the screen right away), which is slower. Use `"\n"` normally. If a program crashes, text still in the buffer can be lost. | 3, 5, 8 |

<details><summary><b>Quick self-test (Part 3)</b></summary>

1. What do `7 / 2`, `7.0 / 2` and `-7 % 2` give?
2. The user types `abc` into `cin >> number`. What happens, and what two lines fix it?
3. Why is `if (y != 0 && x / y > 2)` safe when `y` is 0?

**Answers:**
1. `3`, `3.5`, `-1`.
2. `cin` goes into the failed state, `number` becomes 0, and `abc` stays in the input.
   `std::cin.clear();` then `std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');`
3. Short-circuit: `y != 0` is false, so `&&` never evaluates the division.
</details>

---

## Part 4 — Control flow: decisions and loops

### Decisions
| Term | Meaning | Day |
|---|---|---|
| **Control flow** | The order the statements run in. Normally top to bottom; `if`, loops and function calls change it. | 5 |
| **Condition** | An expression used as true/false. For numbers: `0` is false, anything else is true. | 5 |
| **`if` / `else if` / `else`** | The conditions are checked top to bottom, and only the **first** true branch runs. Order matters. | 5 |
| **Branch** | One of the possible paths through an `if` or `switch`. | 5 |
| **Compare + jump** | What an `if` becomes in machine code: compare two values, then **jump over** the code that shouldn't run. The jump uses the *opposite* condition (`if (hp > 100)` → `jle`, "jump if ≤"). | 5 |
| **`switch` / `case`** | Picks a branch by matching a whole-number value (`int`, `char`) against constant `case` labels. | 5 |
| **`break` (in `switch`)** | Ends the `case`. Without it, execution **falls through** into the next case. | 5 |
| **Fall-through** | Running on into the next `case` because there was no `break`. Usually a bug, except for stacked labels like `case 'a': case 'A':`. | 5 |
| **`default`** | The `switch` branch for "anything else". | 5 |

### Loops
| Term | Meaning | Day |
|---|---|---|
| **Loop / iteration** | Code that repeats. One run of the body is one **iteration**. | 6 |
| **`while (cond) { }`** | Checks **before** each iteration. It may run 0 times. | 6 |
| **`do { } while (cond);`** | Runs **once first**, then checks. Good for "ask until the answer is valid" and "play again?". | 6 |
| **`for (start; cond; step)`** | A counting loop. `for (int i = 0; i < n; i++)` runs exactly **n** times. | 6 |
| **Loop variable** | The counter declared in a `for`. It only exists inside that loop. | 6, 9 |
| **Infinite loop** | A loop whose condition never becomes false. **Ctrl + C** stops it. Sometimes deliberate: `while (true)` with a `break` or `return` inside. | 6 |
| **Off-by-one error** | Looping one time too many or too few, usually `<=` where `<` was meant. | 6 |
| **`break` (in a loop)** | Leaves the **innermost** loop immediately. | 6 |
| **`continue`** | Skips the rest of this iteration and goes to the next check. | 6 |
| **Nested loop** | A loop inside a loop. The inner one runs completely for each iteration of the outer one. | 6 |
| **Loop in machine code** | Compare + a jump **backwards** to the top of the body. | 6 |
| **Game loop** | The loop at the heart of every game: read input → update the world → draw, repeated until quit. | 6, 7 |

### Building programs (Day 7)
| Term | Meaning | Day |
|---|---|---|
| **Milestone** | A small step that ends with a program that compiles and **works**. Build big programs as a chain of milestones. | 7 |
| **Testing the edges** | Trying the boundary cases, not just the happy path: bad input, 0, the maximum, the last try, the first try. | 7 |
| **Refactoring** | Changing the **structure** of code (for example, splitting it into functions) **without changing what it does**. | 8 |
| **Random number generator** | `std::mt19937`: a formula that produces a long sequence of numbers that look random. Create it **once**. | 7 |
| **Seed** | The **starting number** of a generator. The same seed gives the same sequence (it's deterministic). Used for world seeds, replays and testing. `std::random_device` gives an unpredictable seed. | 7 |
| **Distribution** | `std::uniform_int_distribution<int> range(1, 100);` turns the generator's output into your range, with all values equally likely. | 7 |
| **Binary search** | Find a value by checking the **middle** and throwing away half each time. 1–100 needs at most **7** guesses, because 2⁷ = 128 ≥ 100. | 7 |

<details><summary><b>Quick self-test (Part 4)</b></summary>

1. What's the difference between `while` and `do-while`?
2. A `switch` case has no `break`. What happens?
3. How many times does `for (int i = 1; i <= 10; i++)` run? And with `i < 10`?
4. Why does the same seed always give the same "random" numbers?

**Answers:**
1. `while` checks first (it may run 0 times); `do-while` runs once before checking.
2. It falls through and runs the next case's code too.
3. 10 times; 9 times.
4. The generator is a deterministic formula. The same start gives the same results.
</details>

---

## Part 5 — Functions, scope and the call stack

### Functions
| Term | Meaning | Day |
|---|---|---|
| **Function** | A named block of code that you can run from anywhere, any number of times. | 8 |
| **Definition** | The full function, with its body: what it does. Defining **runs nothing**. | 8 |
| **Call** | `name(arguments)` runs the function, then comes back to the line after the call. | 8 |
| **Declaration / prototype** | Just the first line plus `;`: `int square(int x);`. It's a promise to the compiler that "this exists". It lets you call a function defined further down. | 8 |
| **Return type** | What the function gives back: `int`, `bool`… or `void` for nothing. | 8 |
| **`void`** | "No value." A `void` function returns nothing, so you can't store its result. | 8 |
| **Parameter** | A variable in the function's definition: `int health` in `void heal(int health)`. | 8 |
| **Argument** | The value passed in a call: `heal(30)` or `heal(myHp)`. Arguments are matched to parameters **by position**. | 8 |
| **Pass by value** | The default in C++: each parameter is a **copy** of the argument. Changing the parameter never changes the caller's variable. To get a result out, **return** it and store it: `hp = heal(hp, 50);`. | 8 |
| **`return`** | Ends the function **immediately** (even from inside a loop) and hands a value back. | 8 |
| **Early return** | Checking the bad or special cases at the top and returning right away, so the normal case is the last line. | 8 |
| **Ignored return value** | `clamp(hp, 0, 100);` on its own computes the answer and **throws it away**. It compiles, but does nothing. | 8 |
| **Missing return** | A non-`void` function reaching `}` without `return` is undefined behaviour. With your g++, it **crashes** ("illegal instruction", exit code `-1073741795`). Warning: `control reaches end of non-void function`. | 8 |
| **Name mangling** | The compiler adds the parameter types to the name in the machine code: `add(int, int)` becomes `_Z3addii`. That's what allows two functions with the same name but different parameters. | 8 |
| **`call` / `ret`** | `call` **saves the return address** (where to come back to) and jumps to the function. `ret` jumps back to that address. | 8, 9 |
| **Return address** | The place in the caller to continue from after the function ends. `call` pushes it onto the stack. | 8, 9 |
| **Calling convention** | The rules for how arguments and results travel. On Windows 64-bit: the first four arguments go in `ecx`, `edx`, `r8d`, `r9d`, the rest go on the stack, and the result comes back in **`eax`**. | 8 |
| **Inlining** | With optimization on, the compiler may paste a small function's body where it's called, so the call costs nothing. | 8 |

### Scope and lifetime
| Term | Meaning | Day |
|---|---|---|
| **Scope** | **Where** in the code a name can be used: from its declaration to the closing `}` of its block. Inner blocks can see outer names, but not the other way round. | 9 |
| **Local variable** | A variable declared inside a function or block. Its scope is that block. | 9 |
| **Lifetime** | **When** a variable exists in memory. A local is created when its declaration runs and destroyed at its `}`. **Every call gets fresh locals.** | 9 |
| **Global variable** | Declared outside every function. It lives for the whole program and can be used anywhere below it. **Avoid it**: any function can change it, so bugs are hard to trace. | 9 |
| **Shadowing** | An inner variable with the same name **hides** an outer one. It's legal, but bug-prone. `-Wall` does **not** warn about it; the extra flag **`-Wshadow`** does. | 9 |

### The call stack
| Term | Meaning | Day |
|---|---|---|
| **Call stack** | A region of memory (2 MB on your setup) that holds the data of every function call in progress. It works like a **stack of plates**: **last in, first out**. | 9 |
| **Stack frame** | One call's "plate" on the stack: its **return address**, the **saved `rbp`**, its **local variables**, and the space its parameters were copied into. A frame is **pushed** on a call and **popped** on return. | 9 |
| **LIFO** | Last In, First Out: the most recently called function finishes first. | 9 |
| **Stack grows downwards** | Each new frame is at a **lower** address than its caller's. | 9 |
| **`rsp` (stack pointer)** | The register that always points at the **top** of the stack. A frame is made by **subtracting** from `rsp`, and freed by adding back, so it's very fast. | 9 |
| **`rbp` (base pointer)** | The register that points at the **base of the current frame**. Locals are found at **negative** offsets (`-4(%rbp)`); the return address is at `8(%rbp)`, and parameters are at positive offsets (`16(%rbp)`). | 9 |
| **Prologue / epilogue** | The few instructions at the start of a function that build its frame (`push rbp`, `mov rsp, rbp`, `sub …, rsp`), and the ones at the end that take it apart (`add`, `pop rbp`, `ret`). | 9 |
| **Shadow space** | On Windows, every caller reserves 32 bytes for the called function's first four arguments. That's why a 5th argument goes to `32(%rsp)`. | 8, 9 |
| **Recursion** | A function calling itself. Each call gets its own frame, with its own copies of the parameters. | 9 |
| **Base case** | The condition where a recursive function **stops** calling itself. Without one, the recursion never ends. | 9 |
| **Stack overflow** | The stack is full (too many nested calls, usually because a base case is missing). The program crashes with exit code `-1073741571`. Warning: `infinite recursion detected`. | 9 |
| **Stack trace** | A printout of the call stack at a moment, like the lines under a Unity error. The top line is where it happened, and each line below it is the function that called it. | 9 |

<details><summary><b>Quick self-test (Part 5)</b></summary>

1. Parameter vs argument?
2. `void heal(int hp) { hp += 50; }` is called as `heal(myHp);`. Does `myHp` change? Why?
3. What's the difference between scope and lifetime?
4. What three things are in a stack frame?
5. Why do you need a base case in recursion?

**Answers:**
1. A parameter is a variable in the definition; an argument is the value passed in the call.
2. No. `hp` is a **copy** (pass by value).
3. Scope is **where** a name can be used (in the code); lifetime is **when** the variable
   exists (while the program runs).
4. The return address, the saved `rbp`, and the local variables (plus the space for
   parameters).
5. Without one, every call makes another call, the frames pile up, and the stack overflows.
</details>

---

## Part 5½ — Assembly track

Taught in `Assembly/A01` onwards (the "A" column is the lesson number).

| Term | Meaning | A |
|---|---|---|
| **Assembly** | The human-readable form of machine code. **One line = one CPU instruction.** Your PC's CPU family is **x86-64**. | 1 |
| **`.s` file** | The assembly text file made by `g++ -std=c++20 -O0 -S file.cpp -o file.s`. Clean view in PowerShell: `(Get-Content file.s) -notmatch '^\s*\.'` | 1 |
| **Mnemonic** | The name of an instruction: `mov`, `add`, `sub`, `imul`. | 1 |
| **Operand** | An input or output of an instruction, after the mnemonic, separated by commas. | 1 |
| **Immediate** | A plain number written in the instruction, starting with `$`: `$5`. | 1 |
| **Register operand** | A register, starting with `%`: `%eax`. | 1 |
| **Memory operand** | `offset(%reg)`: the memory at the address in `reg` plus `offset`. `-4(%rbp)` = a local, 4 bytes below the frame's bookmark. | 1 |
| **Label** | A name for a place in the code, ending in `:` (`main:`). Not an instruction. | 1 |
| **Directive** | A line starting with `.`: a note for the assembler, not a CPU instruction. Skip them. | 1 |
| **AT&T syntax** | The style g++ writes: **source → destination**. The **last** operand is the one that changes (the opposite of C++'s `a = 5`). | 1 |
| **Size suffix** | The last letter of the mnemonic: `b` = 1 byte, `w` = 2, `l` = 4 (`int`), `q` = 8 (`long long`, addresses). | 1 |
| **`rax` / `eax`** | The same register: `rax` is all 8 bytes, `eax` is the lower 4 (the size of an `int`). Used for calculations and for return values. The same goes for `rdx`/`edx`, `rcx`/`ecx`… | 1 |
| **`mov A, B`** | `B = A` (copy). | 1 |
| **`add A, B` / `sub A, B` / `imul A, B`** | `B = B + A` / `B = B - A` / `B = B * A`. | 1 |
| **One-memory-operand rule** | An x86 instruction can use at most one memory operand, so values are loaded into registers, worked on, and stored back. | 1 |
| **Trace table** | Reading assembly by pretending to be the CPU: one row per instruction, a column per register or variable, and only the destination changes. | 1 |
| **Frame wrapper** | The prologue and epilogue lines around every function's body (`pushq %rbp` … `ret`, Day 9). | 1 |
| **Constant folding** | With `-O2`, the compiler does calculations at compile time (`5 + 7` → `12`), and the variables can disappear. | 1 |

---

## Part 6 — Arrays

| Term | Meaning | Day |
|---|---|---|
| **Array** | A fixed number of values of **one type**, side by side in **one block** of memory: `int scores[5];`. The size can't change. | 10 |
| **Element** | One value inside an array. | 10 |
| **Index** | The position of an element, in `[ ]`, counting from **0**. It means "skip this many elements". The last index is `count - 1`. | 10 |
| **Element address** | `&a[i]` = the start of the array + `i` × the element size. For `int`, the elements are 4 bytes apart. | 10 |
| **`sizeof(array)`** | The whole block in bytes: `int a[5]` → 20. `sizeof(a) / sizeof(a[0])` = the number of elements. | 10 |
| **`std::size(array)`** | The number of elements (`#include <iterator>`). It only works where the array is declared, not on a function parameter. | 10 |
| **Initializer list** | `{1, 2}` gives the first values and fills the rest with **0**. `{}` = all zeros. `int a[] = {5, 6, 7};` lets the compiler count. **No braces = garbage.** | 10 |
| **Range-based `for`** | `for (int s : scores)` = "for each element". `s` is a **copy**, so use it to read, not to change. Like C#'s `foreach`. | 10 |
| **Out of bounds** | Using an index outside `0 … count-1`. C++ **does not check**: it reads or writes whatever memory is there, and can silently change other variables. | 10 |
| **Undefined behavior (UB)** | Code the C++ rules give **no meaning** to (like going out of bounds). Anything can happen, including "seems to work". | 10 |
| **Array parameter** | `void f(int values[], int count)`. Only the array's **start address** (8 bytes) is passed, not a copy, so the function **can change the caller's array**. | 10 |
| **Array decay** | When an array is passed to a function, it turns into just its start address and **forgets its size**. That's why you always pass the count. | 10 |
| **2D array** | `int map[rows][cols];`, accessed as `map[row][col]`. Stored **row after row** in one flat block. | 10 |
| **Scaled-index operand** (asm) | `-32(%rbp,%rax,4)` = the address `rbp - 32 + rax × 4`: an array element in one instruction. | 10 |
| **`cltq`** (asm) | Widens the 4-byte `int` in `eax` to the full 8-byte `rax`, so it can be used in an address. | 10 |

<details><summary><b>Quick self-test (Part 6)</b></summary>

1. `int a[6];`. What are the first and last valid indexes? What is `sizeof(a)`?
2. What does `int a[4] = {9};` contain?
3. Does `a[10] = 1;` on that array give a compile error? What can happen?
4. Why can a function change an array you pass to it, but not an `int`?
5. Why can't you write `b = a;` with two arrays? How do you copy one?

**Answers:**
1. `0` and `5`. `sizeof(a)` is 24 bytes.
2. `9 0 0 0`.
3. No error (and usually no warning). It's undefined behavior: it writes into whatever memory
   is 40 bytes after the start, which may be another variable.
4. For an array, only its start address is passed, so the function works on the caller's
   memory. An `int` is copied.
5. C++ doesn't allow it (`invalid array assignment`). Copy it with a loop, element by element.
</details>

---

## Part 7 — Coming later: a preview

You **don't need to understand these yet**. They're here so the words aren't strange when
you meet them. Each one gets a full lesson on the day shown (from `ROADMAP.md`).

| Term | In one line | Day |
|---|---|---|
| **Debugger / breakpoint** | A tool that pauses your program at a line so you can look at variables and step line by line. | 12 |
| **`const`** | "This value can't change after it's set." | 13 |
| **Reference (`&`)** | Another name for an existing variable. It lets a function change the caller's variable (no copy). | 15, 17 |
| **Pointer (`*`)** | A variable that holds an **address**. | 16 |
| **`nullptr`** | A pointer that points at nothing. | 16 |
| **Heap** | A big region of memory for data that must outlive a function call. You ask for it with `new`. | 18 |
| **`new` / `delete`** | Get memory from the heap / give it back. | 18 |
| **Memory leak** | Heap memory that's never given back. | 18 |
| **`std::vector`** | A growable array, like C#'s `List<T>`. | 19 |
| **`struct`** | Several variables grouped into one new type (like a Unity `struct`). | 22 |
| **`enum class`** | A type with a fixed set of named values (game states, item types). | 23 |
| **Header (`.h`) / source (`.cpp`)** | Splitting a program into files: declarations go in headers, definitions in source files. | 24 |
| **Preprocessor** | The step before compiling that handles `#include` and other `#` lines. | 25 |
| **Linker** | The step after compiling that joins all the compiled pieces into one `.exe`. | 25 |
| **Class / object** | A type with data and functions together (like a C# class). An object is one instance of it. | Phase 2 |
| **Constructor / destructor** | Functions that run automatically when an object is created / destroyed. | Phase 2 |
| **`virtual` / vtable** | How C++ does polymorphism (overriding functions), and the table that makes it work. | Phase 2 |
| **RAII** | "Resource Acquisition Is Initialization": an object cleans up its own resources in its destructor. The most important idea in C++. | Phase 3 |
| **Smart pointer** | `std::unique_ptr` / `std::shared_ptr`: pointers that free their memory automatically. | Phase 3 |
| **Move semantics** | Transferring an object's insides instead of copying them. | Phase 3 |
| **Template** | Code that works for any type, like C# generics: `std::vector<int>`. | Phase 3 |
| **STL** | The Standard Template Library: C++'s containers and algorithms. | Phase 3 |
| **Big-O** | A way to describe how an algorithm's work grows with the input size: O(n), O(log n)… | Phase 4 |
| **Cache** | Small, fast memory inside the CPU. Code that uses memory in order is much faster. | Phase 4 |
| **ECS** | Entity-Component-System, the data-oriented design behind Unity DOTS. | Phase 5 |
| **Delta time** | The time since the last frame (Unity's `Time.deltaTime`). | Phase 5 |

---

## Appendix A — Error and warning messages you've met

All are real messages from your g++.

| Message | What it means | Day |
|---|---|---|
| `error: 'x' was not declared in this scope` | The name isn't known here: a typo, it's used before its declaration, or it's out of its scope. | 1, 8, 9 |
| `error: expected ',' or ';' before 'std'` | A missing semicolon, usually at the end of the line **above** the one the error points to. | 1 |
| `error: redeclaration of 'int x'` | The same name was declared twice in the same scope. | 2 |
| `error: too few arguments to function 'int add(int, int)'` | The call passes fewer arguments than the function has parameters. | 8 |
| `error: too many arguments to function ...` | The call passes more arguments than it has parameters. | 8 |
| `error: void value not ignored as it ought to be` | You tried to use the "result" of a `void` function. | 8 |
| `warning: 'x' is used uninitialized [-Wuninitialized]` | Reading a variable that was never given a value. | 2, 9 |
| `warning: unused variable 'x' [-Wunused-variable]` | Declared but never used. Often a sign that you're using a different variable than you think. | 8 |
| `warning: parameter 'x' set but not used` | A parameter is changed, but the change is never read. Usually a pass-by-value mistake. | 8 |
| `warning: statement is a reference, not call, to function 'f'` | You wrote `f;` instead of `f();`. | 8 |
| `warning: control reaches end of non-void function [-Wreturn-type]` | Some path has no `return`. It's a real crash with your g++. | 8 |
| `warning: infinite recursion detected [-Winfinite-recursion]` | A function always calls itself. The stack will overflow. | 9 |
| `warning: declaration of 'x' shadows a previous local [-Wshadow]` | An inner variable hides an outer one (only with `-Wshadow`). | 9 |
| `error: too many initializers for 'int [3]'` | More values in `{ }` than the array's size. | 10 |
| `error: invalid array assignment` | `b = a;` with two arrays. Copy them with a loop instead. | 10 |
| `warning: 'sizeof' on array function parameter 'values' will return size of 'int*' [-Wsizeof-array-argument]` | Inside a function, an array parameter is only an address (8 bytes). Pass the count instead. | 10 |
| `warning: array subscript 7 is above array bounds of 'int [5]' [-Warray-bounds=]` | An index past the end. Only shown with `-O2`. At `-O0` there's usually **no warning at all**. | 10 |
| `warning: variable 's' set but not used [-Wunused-but-set-variable=]` | Often a range-based `for` that changes the copy `s` instead of the array. | 10 |

**Windows exit codes** (in PowerShell: `echo $LASTEXITCODE`):

| Exit code | Meaning | Day |
|---|---|---|
| `0` | Success (`return 0;`) | 1 |
| `-1073741676` | Integer division by zero | 4 |
| `-1073741795` | Illegal instruction: the trap g++ puts where a `return` is missing | 8 |
| `-1073741571` | Stack overflow | 9 |

---

## Appendix B — Rules of thumb

1. **Compile with `-std=c++20 -Wall -Wextra`, and fix every warning.**
2. **Fix the first error first.** Copy messages from the terminal, not from VS Code's
   squiggles.
3. **Always initialize variables.** `int x = 0;` and never just `int x;`.
4. **Never compare `float`/`double` with `==`.**
5. **Watch integer division:** `5 / 2` is 2. Make one side a `double` if you want decimals.
6. **When in doubt about precedence, add parentheses.**
7. **Always use braces** `{ }`, even for a one-line `if` or loop.
8. **`=` stores, `==` compares.**
9. **`for (int i = 0; i < n; i++)`** runs n times. Be suspicious of `<=`.
10. **After bad input:** `clear()` **and** `ignore()`.
11. **Store return values:** `x = f(x);`
12. **Every path of a non-`void` function must `return`.**
13. **Keep variables in the smallest scope that works.** Avoid globals.
14. **Recursion needs a base case.**
15. **Build in small working steps.** Compile and test after every few lines.
16. **Test the edges:** 0, negative numbers, the max, bad input, the first and last try.
17. **Name functions with verbs** (`readNumber`), and `bool` functions as questions
    (`isEven`).
18. **Array loops use `i < count`.** The last index is `count - 1`. C++ won't check it for you.
19. **Always initialize arrays,** at least with `= {}`.
20. **Pass the count with every array** you give to a function.

---

## Appendix C — C# (Unity) vs C++ at a glance

| | C# / Unity | C++ |
|---|---|---|
| Runs as | Compiled to an intermediate language, then by the .NET/Mono runtime (or IL2CPP) | Compiled straight to machine code (`.exe`) |
| Entry point | Unity calls your `Start()`, `Update()`… | Your program starts at `main()` |
| Order of functions in a file | Doesn't matter | The compiler reads top to bottom: declare before use |
| Uninitialized local | Compile **error** | Allowed, holds **garbage** (only a warning) |
| `int` overflow | Wraps (unless `checked`) | Wraps (signed overflow is undefined behaviour) |
| Passing an `int` / `struct` | By value (a copy) | By value (a copy). **Everything** is a copy by default. |
| Passing a `class` object | By reference | By value (a copy) unless you use `&` or a pointer (Days 15–17) |
| Memory cleanup | Garbage collector | You, with the stack, RAII and smart pointers (later) |
| `string` | `string` (built in) | `std::string` (`#include <string>`) |
| Printing | `Debug.Log(...)` | `std::cout << ... ;` |
| `Mathf.Clamp`, `Mathf.Abs` | Built in | You wrote your own (Day 8). `std::clamp` and `std::abs` exist too. |
| Stack trace in errors | Shown in the Console | Use a debugger (Day 12) |
| Array | `int[] a = new int[5];` on the heap, has `a.Length` | `int a[5] = {};` in the stack frame, no length: track the count |
| Bad array index | Throws `IndexOutOfRangeException` | **No check**: undefined behavior |
| `b = a` with arrays | Both names share one array | Error: `invalid array assignment` |

---

## Appendix D — Numbers worth knowing

| Fact | Value |
|---|---|
| Bits in a byte | 8 |
| Patterns in 1 byte | 256 (0–255) |
| `int` range | −2,147,483,648 to 2,147,483,647 (about ±2.1 billion) |
| `unsigned int` max | 4,294,967,295 |
| `char` range (signed) | −128 to 127 |
| `float` / `double` precision | about 6–7 / 15 digits |
| Size of an address (64-bit) | 8 bytes |
| ASCII `'A'`, `'a'`, `'0'` | 65, 97, 48 |
| 2⁷, 2⁸, 2¹⁰, 2¹⁶, 2²⁰ | 128, 256, 1,024, 65,536, ≈ 1 million |
| Stack size (your MinGW `.exe`) | 2 MB |
| Arguments passed in registers (Windows x64) | the first 4: `ecx`, `edx`, `r8d`, `r9d` |
| Register holding the return value | `eax` |
| Address of `a[i]` | start + `i` × `sizeof(element)` |
