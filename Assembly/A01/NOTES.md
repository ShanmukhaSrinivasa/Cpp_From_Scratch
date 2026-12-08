# Assembly 1 — My Notes

> Each question says where its answer is. If you can't answer something after re-reading,
> write **"? I don't get: …"**.

## Explain it like I'm teaching a friend
- What is assembly, and how does it relate to machine code and to C++? *(§2)*
  - *Starter: "Assembly is the … form of machine code. One line is …"*
-

- Explain the eight words in your own words, with an example for each: instruction,
  mnemonic, operand, immediate, register operand, memory operand, label, directive. *(§3)*
-

- Which operand is the destination in AT&T syntax? How is that different from C++? *(§4)*
-

- What do the letters `b`, `w`, `l`, `q` at the end of a mnemonic mean? *(§4)*
-

- What's the difference between `rax` and `eax`? *(§5)*
-

- Why can't `int c = a + b;` be done in one instruction? *(§6)*
-

- What is a trace table, and how do you fill it in? *(§7)*
-

- Why do we use `-O0` while learning? What did `-O2` do to `first.cpp`? *(§8)*
-

## Ex 1 — Name the parts
| Line | Mnemonic | Size | Operand 1 | Operand 2 |
|---|---|---|---|---|
| `movl -8(%rbp), %eax` | | | | |
| `addl %edx, %eax` | | | | |
| `movq %rsp, %rbp` | | | | |
| `movb $65, -1(%rbp)` | | | | |
| `subq $48, %rsp` | | | | |
- The label:
- Two directives:

## Ex 2 — Say it out loud
1.
2.
3.
4.
5.
6.
- Change memory: ___. Change only a register: ___.

## Ex 3 — Trace table
| # | Instruction | `eax` | `-4` | `-8` | `-12` |
|---|---|---|---|---|---|
| 1 | `movl $20, -4(%rbp)` | | | | |
| 2 | `movl $6, -8(%rbp)` | | | | |
| 3 | `movl -4(%rbp), %eax` | | | | |
| 4 | `imull -8(%rbp), %eax` | | | | |
| 5 | `movl %eax, -12(%rbp)` | | | | |
| 6 | `addl $1, -4(%rbp)` | | | | |
| 7 | `movl -4(%rbp), %eax` | | | | |
- `eax` at the end:
- The C++ I think it came from:

## Ex 4 — Predict, then check
| Variable | Predicted mnemonic | Predicted immediate | Actual |
|---|---|---|---|
| `grade = 'B'` | | | |
| `score = 90` | | | |
| `total = 7` | | | |

## Ex 5 — Backwards
- My trace, and what `main` returns:
- My C++:
- Did the lines match?
- Why `subl %eax, -4(%rbp)` is allowed:

## Ex 6 — The optimizer
- Lines with `-O0` / `-O2`:
- Where `a`, `b`, `c` went, and where `12` comes from:
- My prediction for `b = 70`, and the result:

## What surprised me / what's still confusing
