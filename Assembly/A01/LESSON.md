# Assembly 1 — Reading Your First Assembly

**The assembly track** is a slow, separate path that runs alongside the main course. Each
lesson is short and teaches only a few new words. You don't need it to finish the main
days, but it's what turns "the CPU does stuff" into "I can see exactly what the CPU does".
For an engine programmer, that's a superpower: it's how you understand performance, read
crash reports, and debug the bugs that make no sense in C++.

**Goal for today:**
1. Know what assembly is, and make it from your own C++.
2. Learn the **eight words** you need to talk about any line of assembly.
3. Read one line correctly, including the direction it goes.
4. Learn the **trace table**, the technique that makes any assembly readable.
5. Read a whole small program, line by line.

> As in the main course, every section ends with a **Check yourself** question. Answer it
> in your head before opening it.

---

## 1. Warm-up: what you already know

From the main course:
- The **CPU** only does tiny steps called **instructions**: copy a number, add, compare,
  jump (Day 1).
- **Memory** is a long row of numbered bytes. An `int` takes 4 of them (Days 1, 3).
- A **register** is one of a few tiny, very fast storage slots inside the CPU (Day 8).
- Every function call gets a **stack frame** on the call stack. Inside a function, the
  register `rbp` is a **bookmark** at the start of that frame, and the locals are found
  **below** it: `-4(%rbp)`, `-8(%rbp)`… (Day 9).

That's all you need. Everything else is explained here.

---

## 2. What assembly is

The CPU runs **machine code**: instructions stored as bytes, like `c7 45 fc 05 00 00 00`.
Humans can't read that comfortably, so each instruction also has a **written form**:

```
c7 45 fc 05 00 00 00      ← machine code (what the CPU really reads)
movl $5, -4(%rbp)         ← assembly (the same instruction, written for humans)
int a = 5;                ← the C++ line it came from
```

**Assembly** is the human-readable form of machine code. **One assembly line = one CPU
instruction.** There's no hidden magic below it. This is the bottom.

A C++ line can become one instruction or many. Assembly is *specific to a CPU family*: your
PC has an **x86-64** CPU (Intel or AMD, 64-bit), so that's the assembly we read. A phone
(ARM) has different instructions, but the same ideas.

### Make it from your own code
```cpp
int main()
{
    int a = 5;
    int b = 7;
    int c = a + b;
    return c;
}
```
Save that as `first.cpp`, then:
```powershell
g++ -std=c++20 -O0 -S first.cpp -o first.s
```
- `-S` means "stop after making assembly". You get a text file, `first.s`, instead of an
  `.exe`.
- `-O0` means "**no** optimization", so the assembly stays close to what you wrote. Always
  use it while learning (§8 shows why).

### The clean view
`first.s` has 28 lines, but about half of them start with a **dot** (`.seh_proc`, `.def`,
`.ident`…). Those aren't instructions; they're notes for other tools (§3). This PowerShell
command shows the file **without** the dot lines:
```powershell
(Get-Content first.s) -notmatch '^\s*\.'
```
You get the real program (this is the output on your g++):
```asm
main:
	pushq	%rbp
	movq	%rsp, %rbp
	subq	$48, %rsp
	call	__main
	movl	$5, -4(%rbp)
	movl	$7, -8(%rbp)
	movl	-4(%rbp), %edx
	movl	-8(%rbp), %eax
	addl	%edx, %eax
	movl	%eax, -12(%rbp)
	movl	-12(%rbp), %eax
	addq	$48, %rsp
	popq	%rbp
	ret
```
Fifteen lines for four lines of C++. By §7 you'll be able to read every one of them.

<details><summary><b>Check yourself:</b> how many CPU instructions is one line of assembly? And what does <code>-S</code> do?</summary>

Exactly **one** instruction. `-S` makes the compiler stop after producing assembly and write it to a `.s` text file, instead of making an `.exe`.
</details>

---

## 3. Eight words to describe any line

Learn these eight, and you can talk about any assembly you'll ever see. Read them slowly:
each one is used in the rest of the track.

| # | Word | Meaning | Example |
|---|---|---|---|
| 1 | **Instruction** | One command for the CPU. One line of assembly. | `movl $5, -4(%rbp)` |
| 2 | **Mnemonic** | The **name** of the instruction: a short, memorable word for what it does. | `mov` ("move"), `add`, `sub` |
| 3 | **Operand** | An input or output of the instruction: the things after the mnemonic, separated by a comma. | `$5` and `-4(%rbp)` |
| 4 | **Immediate** | An operand that's a **plain number written right in the instruction**. It starts with **`$`**. | `$5`, `$48` |
| 5 | **Register operand** | An operand that's a **register**. It starts with **`%`**. | `%eax`, `%rbp` |
| 6 | **Memory operand** | An operand that's a **place in memory**, written as `offset(%register)`: "the address in the register, plus the offset". | `-4(%rbp)` = "4 bytes below the bookmark" |
| 7 | **Label** | A **name for a place in the code**, ending in `:`. It isn't an instruction; it marks where something starts, so a `call` or jump can go there. | `main:` |
| 8 | **Directive** | A line starting with **`.`**. It's an instruction for the **assembler** (the tool that turns assembly into machine code), not for the CPU. It doesn't run. You can skip these. | `.def`, `.seh_proc` |

So the line `movl $5, -4(%rbp)` is an **instruction**. Its **mnemonic** is `mov`, and it
has two **operands**: an **immediate**, `$5`, and a **memory operand**, `-4(%rbp)`.

<details><summary><b>Check yourself:</b> in <code>addl %edx, %eax</code>, what is the mnemonic, and what kind of operands are there?</summary>

The mnemonic is `add` (with the size letter `l`, see §4). Both operands are **register operands**, because both start with `%`.
</details>

---

## 4. How to read one line

### Rule 1: the direction is source → destination
```
movl   $5,   -4(%rbp)
       ───   ────────
       FROM  TO
```
Read every instruction **left to right**: "move **5** into the 4 bytes at `-4(%rbp)`".
The **last** operand is the **destination**: it's the one that changes.

⚠️ This is the **opposite** of C++, where `a = 5` puts the destination first. Say it out
loud every time until it's automatic: **"from …, into …"**.

(This style is called **AT&T syntax**, and it's what g++ writes. Another style, Intel
syntax, puts the destination first. You'll see it online one day. The track sticks to AT&T,
because that's what your compiler shows.)

### Rule 2: the last letter of the mnemonic is the size
The mnemonic `movl` is really `mov` + `l`. The extra letter says **how many bytes** the
instruction works on:

| Suffix | Name | Bytes | C++ types it's used for |
|---|---|---|---|
| `b` | byte | 1 | `char`, `bool` |
| `w` | word | 2 | `short` |
| `l` | long | 4 | `int` |
| `q` | quad | 8 | `long long`, addresses |

(Decimals, `float` and `double`, use special instructions of their own, which come in a
later lesson.)

So `movl` moves 4 bytes (an `int`), and `movq %rsp, %rbp` moves 8 bytes (an address). Here's
the proof, from this C++:
```cpp
char letter = 'A';
short small = 300;
int number = 1000;
bool alive = true;
```
g++ wrote:
```asm
movb $65, -1(%rbp)       ; 1 byte.  65 is 'A' in ASCII (Day 3)
movw $300, -4(%rbp)      ; 2 bytes
movl $1000, -8(%rbp)     ; 4 bytes
movb $1, -17(%rbp)       ; 1 byte.  true is stored as 1 (Day 3)
```
Notice that `'A'` became `65`: at this level, a `char` really is just a number.

(Don't worry about *which* offsets the compiler picks, like `-17`. It places variables where
they fit neatly in memory, and that's a topic for a later lesson. Only the **size letter**
matters today.)

### Rule 3: what each kind of operand means

| Written as | Means | Example | In words |
|---|---|---|---|
| `$number` | that number itself | `$7` | "the value 7" |
| `%name` | the value in that register | `%eax` | "what's in eax" |
| `offset(%reg)` | the value in **memory**, at the address in `reg` + `offset` | `-8(%rbp)` | "the 4 bytes at 8 below the bookmark" (a local variable) |

<details><summary><b>Check yourself:</b> read <code>movl -8(%rbp), %eax</code> out loud. Which operand changes? How many bytes move?</summary>

"Move the 4 bytes at 8 below the bookmark **into** eax." `%eax` changes, because it's the last operand, the destination. It's **4** bytes, because of the `l`.
</details>

---

## 5. The registers you'll meet first

Your CPU has **16 general-purpose registers**, each 8 bytes (64 bits) wide. Today you only
need **four**:

| Register | Its job in our programs |
|---|---|
| `rax` / `eax` | The "**accumulator**": the favourite scratch register for calculations, and it holds a function's **return value** (Day 8). |
| `rdx` / `edx` | Another scratch register for calculations. (Also the 2nd argument of a call, Day 8.) |
| `rbp` | The **base pointer**: the bookmark at the start of the current frame (Day 9). |
| `rsp` | The **stack pointer**: always points at the **top** of the stack (Day 9). |

### Why two names, like `rax` and `eax`?
They're the **same register**, seen at two sizes:
```
 rax  ┌───────────────────────────────┬───────────────────────────────┐
      │        upper 4 bytes          │       lower 4 bytes = eax     │
      └───────────────────────────────┴───────────────────────────────┘
       ◄────────────────────── 8 bytes (64 bits) ─────────────────────►
```
- The **`r`** name (`rax`) means the **whole 8 bytes**.
- The **`e`** name (`eax`) means only the **lower 4 bytes**, exactly the size of an `int`.

So `movl $5, %eax` (4 bytes, `e` name) and `movq %rsp, %rbp` (8 bytes, `r` names) always
match: the size letter and the register name agree. (The history: early PCs had 2-byte
registers called `ax`; "e" for **extended** came with 4 bytes, and "r" with 8.)

<details><summary><b>Check yourself:</b> an <code>int</code> calculation would use <code>eax</code> or <code>rax</code>? Why?</summary>

`eax`, because an `int` is 4 bytes, and `eax` is the 4-byte (lower) half of `rax`.
</details>

---

## 6. Your first instructions

You only need **four** mnemonics today. In each one, the **last operand is the destination
and it's the one that changes**:

| Instruction | Meaning | Like C++ |
|---|---|---|
| `mov A, B` | Copy A into B. A is unchanged. | `B = A;` |
| `add A, B` | Add A to B. | `B = B + A;` |
| `sub A, B` | Subtract A **from** B. | `B = B - A;` ⚠️ |
| `imul A, B` | Multiply B by A. (`i` = "integer", the signed version) | `B = B * A;` |

⚠️ `subl %edx, %eax` means `eax = eax - edx`: it subtracts the **first** from the
**second**. Read it as "subtract edx **from** eax".

### One limit that explains a lot
**An instruction can use at most one memory operand.** `addl -4(%rbp), -8(%rbp)` (adding
memory to memory) **doesn't exist** on x86. To add two variables, the CPU must first copy at
least one into a register. That's why `int c = a + b;` becomes three steps instead of one,
as you'll see next.

<details><summary><b>Check yourself:</b> what does <code>addl $1, -4(%rbp)</code> do, in C++ terms, if <code>a</code> lives at <code>-4(%rbp)</code>?</summary>

`a = a + 1;` (or `a++`). It adds the immediate 1 **into** the memory where `a` lives. That's allowed: only **one** operand is memory.
</details>

---

## 7. The technique: the trace table

Here's the most useful skill in the whole track. To understand assembly, **pretend to be the
CPU**: go one line at a time, and write down what changes. You keep a table with a column
for each register and each memory slot you care about. Only the **destination** changes on
each line.

Here's `first.cpp` again. We'll skip the **frame wrapper** for now: the first four lines
(`pushq` … `call __main`) build `main`'s frame, and the last three (`addq` … `ret`) take it
apart. You met them on Day 9, and they're the same in every function. Later lessons open them
up. (`call __main` is MinGW's own startup code. Ignore it.)

The interesting part, traced:

| # | Instruction | In words | `eax` | `edx` | `-4` (a) | `-8` (b) | `-12` (c) |
|---|---|---|---|---|---|---|---|
| 1 | `movl $5, -4(%rbp)` | 5 → a | ? | ? | **5** | ? | ? |
| 2 | `movl $7, -8(%rbp)` | 7 → b | ? | ? | 5 | **7** | ? |
| 3 | `movl -4(%rbp), %edx` | a → edx | ? | **5** | 5 | 7 | ? |
| 4 | `movl -8(%rbp), %eax` | b → eax | **7** | 5 | 5 | 7 | ? |
| 5 | `addl %edx, %eax` | eax = eax + edx | **12** | 5 | 5 | 7 | ? |
| 6 | `movl %eax, -12(%rbp)` | eax → c | 12 | 5 | 5 | 7 | **12** |
| 7 | `movl -12(%rbp), %eax` | c → eax (the return value) | **12** | 5 | 5 | 7 | 12 |

(`?` = "we don't know yet": garbage, Day 9. **Bold** = changed on this line.)

Now match it to the C++:
```
int a = 5;          → line 1
int b = 7;          → line 2
int c = a + b;      → lines 3–6: load a, load b, add, store into c
return c;           → line 7: put c in eax (Day 8: the return value goes in eax)
```
`int c = a + b;` took **four** instructions, because of the "one memory operand" limit: both
values are loaded into registers, added there, and the result is stored back to memory.

This is the whole technique: **one row per line, only the destination changes, and match
the groups of rows back to C++ lines.** With it, you can read any assembly, slowly but
surely.

<details><summary><b>Check yourself:</b> after line 5, why is <code>edx</code> still 5?</summary>

Because only the **destination** (`%eax`, the last operand) changes. `%edx` was only *read*.
</details>

---

## 8. Why we always use `-O0` while learning

The same `first.cpp` with optimization on (`-O2`):
```asm
main:
	subq	$40, %rsp
	call	__main
	movl	$12, %eax
	addq	$40, %rsp
	ret
```
The variables are **gone**. The compiler worked out `5 + 7 = 12` itself, at **compile
time**, and simply puts `12` in `eax`. That's great for speed, but terrible for learning:
you can't see your code in it anymore. So: **`-O0` to learn what your code means, `-O2` to
see what the compiler can do with it.** You'll compare the two more in later lessons.

---

## Key ideas to remember
- **Assembly** is the human-readable form of machine code. **One line = one CPU
  instruction.** Make it with `g++ -std=c++20 -O0 -S file.cpp -o file.s`.
- Show the clean view in PowerShell: `(Get-Content file.s) -notmatch '^\s*\.'`
- The eight words: **instruction, mnemonic, operand, immediate (`$`), register (`%`),
  memory operand (`offset(%reg)`), label (`name:`), directive (`.something`)**.
- **AT&T direction: source → destination.** The **last** operand is the one that changes.
- **Size letter:** `b` = 1, `w` = 2, `l` = 4, `q` = 8 bytes.
- `eax` is the lower 4 bytes of the 8-byte `rax`. The `e` names are used for `int`s.
- `mov` copies, `add`/`sub`/`imul` calculate **into** the last operand. `sub A, B` is
  `B = B - A`.
- **At most one memory operand per instruction**, so values are loaded into registers,
  worked on, and stored back.
- **The trace table:** one row per instruction, a column per register or variable, and only
  the destination changes.
- `-O0` keeps your code visible; `-O2` can calculate things at compile time and remove whole
  variables.

**Connecting to games:** when a Unity game crashes in native code, or when a profiler says
one function is slow, the only "ground truth" is the instructions the CPU actually ran. Engine
programmers check the assembly to answer questions like *"did the compiler really remove this
check?"* or *"why is this loop slow?"*. You've just taken the first step.

Now go to `EXERCISES.md`.
