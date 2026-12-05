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
  - *Starter: "Scope is the part of the code where… A local variable can be used from… until…"*
-

- Two functions both have a variable called `amount`. Are they the same variable? Why? *(§2)*
-

- What is **shadowing**, and why is it a source of bugs? Which flag warns about it? *(§2)*
-

- What's the difference between **scope** and **lifetime**? Why does `countCalls()` print
  `calls = 1` three times? *(§3)*
  - *Starter: "Scope is about **where**…, lifetime is about **when**… Every call…"*
-

- What is a **global** variable? Why should you mostly avoid them? *(§4)*
-

- What is the **call stack**, and what is a **stack frame**? What's inside a frame? *(§5, §8)*
  - *Starter: "The call stack is a region of memory that works like… When a function is
    called… When it returns…"*
-

- Which way does the stack grow? How did the addresses in §5 prove it? *(§5)*
-

- Why did `readLeftover` print `42`? *(§6)*
-

- What is recursion, what is a **base case**, and what happens without one? *(§7)*
-

- What do `rsp` and `rbp` hold? In assembly, what do negative offsets like `-4(%rbp)` mean,
  and what do positive ones like `16(%rbp)` mean? *(§8)*
-

## Ex 1 — Scope detective
| Line | My prediction (error?) | Reason | Actual |
|---|---|---|---|
| A | | | |
| B | | | |
| C | | | |
| D | | | |
| E | | | |
| F | | | |
- My predicted output (Gold, Level):
- The strange "did you mean…?" suggestion, and why:

## Ex 2 — Shadows
- My predicted output (7 lines):
- Warnings with `-Wall`:
- Warnings with `-Wshadow` (copy one):
- My one-line fix, and the new "after:" value:

## Ex 3 — Fresh every call
- My prediction:
- Why the two counters behave differently:
- How I counted without a global:

## Ex 4 — See the stack
- Do the addresses change between runs? Does the distance?
- My subtractions (bytes per frame):
- Where the direct call to `d()` put its `x`, and whose spot it reused:
- My drawing of the stack:
```

```

## Ex 5 — Recursion
- Predicted output with the lines swapped:
- My `sumTo(3)` table:

| Frame | n | Calls | Returns |
|---|---|---|---|
| sumTo(3) | 3 | sumTo(2) | |
| sumTo(2) | 2 | sumTo(1) | |
| sumTo(1) | 1 | sumTo(0) | |
| sumTo(0) | 0 | nothing (base case) | 0 |

## Ex 6 — Break it on purpose
- `readLeftover` printed (42 version / 1234 version / initialized):
- No base case: the warning, how it ended, the exit code, the last message:
- `countdown(100000)` vs `countdown(10000)`, and why:

## Ex 7 (bonus) — A real frame
- Prologue / epilogue lines:
- `a` and `b` offsets, and why:
- `x` offset, and why:
- `main` reserves ___ bytes, `addOne` reserves ___ bytes.
- After adding `doubled`:

## What surprised me / what's still confusing
