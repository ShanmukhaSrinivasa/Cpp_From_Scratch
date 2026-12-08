# Assembly 1 — Exercises

Work in `Assembly/A01/`. Each exercise names the lesson section it uses. Write your answers
in `NOTES.md`. Exercises 1–3 need **no computer**: just the lesson and a pen.

To make assembly and show the clean view (PowerShell):
```powershell
g++ -std=c++20 -O0 -S file.cpp -o file.s
```
```powershell
(Get-Content file.s) -notmatch '^\s*\.'
```

---

## Ex 1 — Name the parts (§3, §4)
For each line, write: the **mnemonic**, the **size letter and how many bytes**, and each
**operand's kind** (immediate / register / memory). The first is done for you.

| Line | Mnemonic | Size | Operand 1 | Operand 2 |
|---|---|---|---|---|
| `movl $5, -4(%rbp)` | `mov` | `l` = 4 bytes | immediate | memory |
| `movl -8(%rbp), %eax` | | | | |
| `addl %edx, %eax` | | | | |
| `movq %rsp, %rbp` | | | | |
| `movb $65, -1(%rbp)` | | | | |
| `subq $48, %rsp` | | | | |

Also: in the `first.s` listing (lesson §2), which line is a **label**? And name two
**directives** from the full file (the lines that the clean view hides).

## Ex 2 — Say it out loud (§4, §6)
Translate each line into plain words using the pattern "**from … into …**", and then into a
C++-like line. Assume `a` lives at `-4(%rbp)` and `b` at `-8(%rbp)`.

1. `movl $10, -4(%rbp)`
2. `movl -4(%rbp), %eax`
3. `addl $3, %eax`
4. `subl %edx, %eax`
5. `imull -8(%rbp), %eax`
6. `movl %eax, -8(%rbp)`

Which of the six change **memory**, and which change only a **register**?

## Ex 3 — Trace table (§7)
This is real g++ output for a program with three variables. Fill in the trace table in
NOTES, one row per line (`?` = unknown yet). Then answer: what's the value of `eax` at the
end, and what C++ program do you think this came from?

```asm
movl  $20, -4(%rbp)
movl  $6, -8(%rbp)
movl  -4(%rbp), %eax
imull -8(%rbp), %eax
movl  %eax, -12(%rbp)
addl  $1, -4(%rbp)
movl  -4(%rbp), %eax
```

## Ex 4 — Predict, then check (§2, §4)
Write `sizes.cpp`:
```cpp
int main()
{
    char grade = 'B';
    int score = 90;
    long long total = 7;
    return 0;
}
```
**Before** making the assembly, predict for each variable: which mnemonic (`movb`, `movw`,
`movl` or `movq`), and which immediate (`$…`)? Careful with `'B'`: what number is it in
ASCII (Day 3: `'A'` is 65)?

Then make the assembly, show the clean view, and check. Ignore the offsets (`-1`, `-8`…):
only the mnemonic and the immediate matter here.

## Ex 5 — Backwards: from assembly to C++ (§6, §7)
Here's the middle of a real `main` (the frame wrapper is left out):
```asm
movl  $100, -4(%rbp)
movl  $30, -8(%rbp)
movl  -8(%rbp), %eax
subl  %eax, -4(%rbp)
movl  -4(%rbp), %eax
```
1. Trace it (a small table is enough). What does `main` return?
2. Write a C++ `main` that you think produces exactly these lines. Use the variable names
   `hp` (at `-4`) and `damage` (at `-8`).
3. Make the assembly from your C++ and compare. Do the lines match?
4. Notice the 4th line: `subl %eax, -4(%rbp)` has a **memory destination**. Why is that
   allowed? (§6, the one-memory-operand rule.)

## Ex 6 — The optimizer (§8)
Make the assembly of `first.cpp` (lesson §2) twice: once with `-O0` and once with `-O2`
(write it to a different file, like `first_O2.s`). Compare the clean views.
1. How many lines does each have?
2. In the `-O2` version, where did `a`, `b` and `c` go? Where does the `12` come from?
3. Change `first.cpp` so `b` is `70` instead of `7`. Predict the one number that changes in
   the `-O2` version, then check.

---

When you're done, fill in `NOTES.md` and tell me **"review asm 1"**.
