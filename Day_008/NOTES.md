# Day 8 — My Notes (Functions)

## Recall: 3 things I remember from Day 7 (without looking)
1.
2.
3.

## Explain it like I'm teaching a friend
- What's the difference between **defining** a function and **calling** it?
- Defining a function mean we defin=e what the function does and it doesn't run anything. Calling it means it implements or runs the tasks defined inside it.

- What's the difference between a **parameter** and an **argument**? How are they matched?
- Parameters are the variables defined in the function, arguments are the variables that are called , they match by position.

- Why doesn't `heal(health);` change `main`'s `health`? What really happens in memory?
- It doesn't change because here the health value is pass by value and is a copy of the health variable. In the function the value is copied and we modify the copied value. So for this reason the health value doesn't change.

- What does `return` do? What happens to the code after it?
- return ends the function immediately and the code after is ignored.

- Why does the compiler say "'sayHello' was not declared in this scope" when the function
  is below `main`? What are the two ways to fix it?
- The program runs from top to bottom so if the function is declared after the main it fails and the compiler says it was not declared. If we create a prototype version of that function above main and then modify the program after main, then we don't get those errors.

- What do `call` and `ret` do? Which register holds the return value?
- call saves the return address and ret jumps back.

## Ex 1 — What does `printLine(0)` print?
- if we don't add a safety guard for number zero then it just prints a blank line in the output.

## Ex 2 — clamp
- How I used early returns:

## Ex 3 — Predict, then check
| Line | My prediction | Actual | If wrong: why |
|---|---|---|---|
| A | 5 | 5 | |
| B | 15| 15| |
| C | 99| 99| |
| D | 33| 33| |
| E | 16| 16| |
- The warning, and what it means: parameter 'score' set but not used [-Wunused-but-set-parameter=].

## Ex 4 — Break it on purpose
| # | Error or warning? | Exact message |
|---|---|---|
| 1 | | |
| 2 | | |
| 3 | | |
| 4 | | |
| 5 | | |
- What happened when `sign(0)` ran (exit code):
- The most dangerous warning, and why:
1- Error - 'sayHello' was not declared in this scope
2 - Error - too few arguments to function 'int add(int, int)' and one more Error - too many arguments to function 'int add(int, int)'
3 - Error - a value of type "void" cannot be used to initialize an entity of type "int"
4 - Warning - statement is a reference, not call, to function 'sayHello' [-Waddress], no it doesn't print Hello.
5 - it gave -1 for sign(0).

## Ex 5 — Why does `d * d <= n` work for isPrime?
- i am confused with this.

## Ex 6 — Refactoring the game
- Did `playRound` print the "out of tries" message, or `main`? Why:
- What was hard to split into functions: playround prints "out of tries"

## Ex 7 (bonus) — Registers
- First four arguments: 
- The fifth argument:
- Exit code, and why: 15, because it is the addition of 1+2+3+4+5.

## What surprised me / what's still confusing
