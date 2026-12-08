# Day 9 — My Notes (Scope & the Call Stack)

> Each question says where its answer is. The sentence starters are optional, so use them
> if a blank line feels hard to begin. If you can't answer something after re-reading, write
> **"? I don't get: …"**. That's exactly what the review is for.

## Recall: 3 things I remember from Day 8 (without looking)
1.
2.
3.

## Explain it like I'm teaching a friend
- What is **scope**? Where does a local variable's scope start and end? *(§2)*
  - Scope is the part of the code where A local variable can be used from the declaration of it and to the end of it's {}.
- 

- Two functions both have a variable called `amount`. Are they the same variable? Why? *(§2)*
- No both of them are not same variable, each variable belongs to it's own block.

- What is **shadowing**, and why is it a source of bugs? Which flag warns about it? *(§2)*
-Shadowing means an inner one shadows the outer one, it is a source of bug because we think we are changing one variable but it changes other ones. "-Wshadow" flag warns about this.

- What's the difference between **scope** and **lifetime**? Why does `countCalls()` print
  `calls = 1` three times? *(§3)*
  - *Starter: "Scope is about **where**…, lifetime is about **when**… Every call…"*
- Scope is about where the name starts and lifetime is about when the variable exists in memory. it prints "calss = 1" 3 times because the calls variable is local to the function and everytime it runs the calls becomes 0 or the variable resets to default value.

- What is a **global** variable? Why should you mostly avoid them? *(§4)*
- Global variable means it is available throughout the program, the main reason to avoid them is mostly because everyone will have access to it so it can be modified easily, so this might cause the variable to have wrong values.

- What is the **call stack**, and what is a **stack frame**? What's inside a frame? *(§5, §8)*
  - *Starter: "The call stack is a region of memory that works like… When a function is
    called… When it returns…"*
- The call stack is a region of memory that works like a stack of plates. The frame holds the local variable's address.

- Which way does the stack grow? How did the addresses in §5 prove it? *(§5)*
- the stack grows downwards towards smaller addresses. Each call is at a lower address.

- Why did `readLeftover` print `42`? *(§6)*
- it got 42 because both variables were called in main, so they got the same frame and this way it got the value 42.

- What is recursion, what is a **base case**, and what happens without one? *(§7)*
- Recursion mean the function the calling itself. Base case mean the stopping point of the function, if the function doesnt have a base case then the Function calls itself infinite times and a stack overflow occurs.

- What do `rsp` and `rbp` hold? In assembly, what do negative offsets like `-4(%rbp)` mean,
  and what do positive ones like `16(%rbp)` mean? *(§8)*
- rsp points at the top of the stack and rbp points at the bottom of the stack. -4(%rbp) points to the local variable.

## Ex 1 — Scope detective
| Line | My prediction (error?) | Reason | Actual |
|---|---|---|---|
| A | No Error| | |
| B | No Error| | |
| C | Price is a local variable to shop() function, so we can't get price value.| | |
| D | reward variable belongs to the first if statement and once the block completes we cannot get access to it.| | |
| E | day was created in the for loop, and it belongs to that block, so we cannot use or get access to it after the block ends.| | |
| F | rent also belongs to the for the loop and once the block ends the variable is not reachable.| | |
- My predicted output (Gold, Level): gold 120, level = 3
- The strange "did you mean…?" suggestion, and why:

## Ex 2 — Shadows
- My predicted output (7 lines):
- Warnings with `-Wall`: zero warnings
- Warnings with `-Wshadow` (copy one): 6 warnings, shadows.cpp:7:9: warning: declaration of 'lives' shadows a global declaration [-Wshadow]
- My one-line fix, and the new "after:" value: my one change would be to remove lives = 0 from loseLife() function.

## Ex 3 — Fresh every call
- My prediction: totalHits will be 3 and hitsThisCall will be 1
- Why the two counters behave differently: the global variable stays throughout the program and it is accessible everywhere so if we modify it the global variable updates but for the hitsThisCall it is a local variable to the functions so everytime the function runs the values starts from default.
- How I counted without a global: we should make the function return an int and it should return hitsThisCall then we can get the exact count. 

## Ex 4 — See the stack
- Do the addresses change between runs? Does the distance?
  yes the address changes but the distance remians same
- My subtractions (bytes per frame):
  i am confused with this calculations.
- Where the direct call to `d()` put its `x`, and whose spot it reused:
  it uses the spot which was created in level3() function call.
- My drawing of the stack:
|d|
|d|
|c|
|b|
|a|
```

```

## Ex 5 — Recursion
- Predicted output with the lines swapped: it would be same but the text will be swapped that's it.

- My `sumTo(3)` table:

| Frame | n | Calls | Returns |
|---|---|---|---|
| sumTo(3) | 3 | sumTo(2) | 3 + 2|
| sumTo(2) | 2 | sumTo(1) | 3 + 2 + 1|
| sumTo(1) | 1 | sumTo(0) | 3 + 2 + 1 + 0|
| sumTo(0) | 0 | nothing (base case) | 0 |

## Ex 6 — Break it on purpose
- `readLeftover` printed (42 version / 1234 version / initialized):
for 42 it printed 42
for 1234 it printed 1234
for initialization with 0 it printed 0
- No base case: the warning, how it ended, the exit code, the last message: the warning says infine recursion detected - infinite recursion detected [-Winfinite-recursion], it ended by overflow and the program crashes or stops, the last exit code is -1073741571
- `countdown(100000)` vs `countdown(10000)`, and why:for the countdown(100000) problem the output stops because of Stack overflow and for the countdown(10000) it compiles and gives output.

## Ex 7 (bonus, optional) — Spot the pattern
- The line that stores `result`, plus or minus, and does it match the rule:
- The line that stores `x`, plus or minus, and why:
- The bigger frame (`main` with 48, or `addOne` with 16):
- (Optional) After adding `doubled`:

## What surprised me / what's still confusing
