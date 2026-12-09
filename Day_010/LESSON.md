# Day 10 — Arrays & Loops over Arrays

**Goal for today:**
1. **Arrays:** many values of the same type under one name, like the HP of 5 enemies.
2. **Indexes:** why counting starts at **0**, and what the CPU does with an index.
3. **Looping over an array:** sum, average, highest, search.
4. **The big danger:** C++ does **not** check whether an index is inside the array. You'll
   watch one array silently overwrite a different variable.
5. Arrays and functions, and 2D arrays (a tile map).

> As on Day 9, every section ends with a **"Check yourself"** box. Answer in your head first,
> then open it. If something isn't clear, write **"? I don't get: …"** in NOTES.

---

## 0. Quick fixes from Day 9

Your notes were mostly right. Five small corrections (all explained in full in
`Day_009/ANSWERS.md`):

**a) A frame holds the locals' *values*, not their addresses.** The frame *is* the memory
where the locals live. `&x` just tells you *where* in the frame `x` is.

**b) `rbp` marks the base of the *current* frame, not the bottom of the whole stack.** Each
function call moves `rbp` to its own new frame, and the epilogue moves it back.

**c) `readLeftover` printed 42 because of *reused memory*, not a shared frame.** `setSecret`
returned, so its frame was freed. Then `readLeftover`'s new frame was built in the **same
bytes**, and those bytes still held 42.

**d) A recursion table fills in from the bottom up.** `sumTo(0)` returns `0` first, then
`sumTo(1)` returns `1 + 0 = 1`, then `sumTo(2)` returns `2 + 1 = 3`, then `sumTo(3)` returns
`3 + 3 = 6`. Each call can only finish after the call below it has given it a number.

**e) Print what you compute.** In Ex 5, `sumTo(4);` on its own line throws the answer away
(Day 8: an unused return value is lost). Write `std::cout << sumTo(4) << "\n";`.

---

## 1. Warm-up: what you need for today

**a) Memory is a long row of numbered bytes (Days 2, 3, 9).** An `int` takes **4 bytes**
in a row. Its address is the number of its **first** byte.

**b) `sizeof` (Day 3)** tells you how many bytes something takes: `sizeof(int)` is `4`.

**c) The `for` loop (Day 6):**
```cpp
for (int i = 0; i < 5; i++)   // i = 0, 1, 2, 3, 4  (5 times, stops when i reaches 5)
```

**d) `&x` prints an address in hex (Day 9).** Addresses that are `4` apart are next to each
other for `int`s. For example, `0x...d0` and `0x...d4`.

**e) Locals live in the stack frame, and an uninitialized local holds garbage (Day 9).**

**f) Pass by value (Day 8):** a parameter is a **copy** of the argument. Today you'll meet
the one big exception.

---

## 2. What is an array?

Say your game has 5 enemies, and you want to store their HP. With what you know so far,
you'd write:

```cpp
int hp0 = 100;
int hp1 = 80;
int hp2 = 60;
int hp3 = 100;
int hp4 = 40;
```

That works for 5. But how do you heal *all* of them? You'd need 5 lines. With 100 enemies,
100 lines. And you can't write a loop over them, because `hp0`, `hp1`… are different names.

An **array** solves this. It's **a fixed number of values of the same type, stored side by
side in memory, under one name**:

```cpp
int hp[5] = {100, 80, 60, 100, 40};
```

Read it as: "`hp` is an array of **5** `int`s". Each value inside is called an **element**.

The pattern is:

```
type name[count];
 int   hp   [5];
```

- **`type`**: every element has this same type. No mixing `int` and `double` in one array.
- **`count`**: how many elements. It's fixed **forever**: an array can't grow or shrink.
  Write it as a **plain number** (like `5`). The compiler needs to know it while compiling,
  because it has to reserve the space in the stack frame.

> **Unity link:** C#'s `int[] hp = new int[5];` looks similar, but it's quite different
> underneath. You'll see the differences in §10.

<details><summary><b>Check yourself</b></summary>

1. Can one array hold an `int` and a `double`?
2. Can you add a 6th element to `int hp[5]` later?

**Answers:** 1. No. All elements have the same type. 2. No. The size is fixed when you
declare it.
</details>

---

## 3. Indexes: counting from 0

You reach one element with **square brackets** and a position number, called an **index**:

```cpp
#include <iostream>

int main()
{
    int scores[5] = {90, 75, 60, 85, 100};

    std::cout << "first: " << scores[0] << "\n";
    std::cout << "third: " << scores[2] << "\n";
    std::cout << "last:  " << scores[4] << "\n";

    scores[1] = 80;
    std::cout << "second is now " << scores[1] << "\n";
    return 0;
}
```
Output (real run):
```
first: 90
third: 60
last:  100
second is now 80
```

**The first element is `[0]`, and the last is `[count - 1]`.** An array of 5 has indexes
`0, 1, 2, 3, 4`. There is **no** `scores[5]`.

**Why does counting start at 0?** Because the index isn't "which one". It's **"how many
elements to skip from the start"**:
- `scores[0]` = skip 0 elements = the first one.
- `scores[2]` = skip 2 elements = the third one.

That's exactly how the CPU finds an element. It does one small calculation:

```
address of scores[i]  =  address of the start  +  i × 4        (4 = sizeof(int))
```

`scores[0]` is the start itself (`+ 0`). So 0 isn't a strange choice: it's the number that
needs no maths.

`scores[i]` works just like a normal variable. You can read it, assign it (`scores[1] = 80;`),
and use `+=` or `++` on it (`scores[1]++;`).

<details><summary><b>Check yourself</b></summary>

1. `int lives[3] = {3, 2, 1};`. What is `lives[1]`? What's the last valid index?
2. If `scores` starts at address 100, where does `scores[3]` start?

**Answers:** 1. `2` (skip 1 element). The last valid index is `2`. 2. `100 + 3 × 4 = 112`.
</details>

---

## 4. An array in memory

Let's look at the addresses (`&scores[i]` = the address of element `i`):

```cpp
#include <iostream>
#include <iterator>

int main()
{
    int scores[5] = {90, 75, 60, 85, 100};

    for (int i = 0; i < 5; i++)
    {
        std::cout << "scores[" << i << "] = " << scores[i] << "  at " << &scores[i] << "\n";
    }
    std::cout << "sizeof(scores) = " << sizeof(scores) << " bytes\n";
    std::cout << "sizeof(scores[0]) = " << sizeof(scores[0]) << " bytes\n";
    std::cout << "count = " << sizeof(scores) / sizeof(scores[0]) << "\n";
    std::cout << "std::size = " << std::size(scores) << "\n";
    return 0;
}
```
Output (real run; your addresses will be different):
```
scores[0] = 90  at 0x9b87dff6d0
scores[1] = 75  at 0x9b87dff6d4
scores[2] = 60  at 0x9b87dff6d8
scores[3] = 85  at 0x9b87dff6dc
scores[4] = 100  at 0x9b87dff6e0
sizeof(scores) = 20 bytes
sizeof(scores[0]) = 4 bytes
count = 5
std::size = 5
```

Look at the last hex digits: `d0, d4, d8, dc, e0`. Each element is **4 bytes after the one
before** (`dc + 4 = e0` in hex, because `c` = 12 and 12 + 4 = 16 = `0x10`). There are no
gaps. An array is **one solid block of memory**:

```
address:  ...d0   ...d4   ...d8   ...dc   ...e0
        +-------+-------+-------+-------+-------+
        |  90   |  75   |  60   |  85   |  100  |     20 bytes, one block
        +-------+-------+-------+-------+-------+
          [0]     [1]     [2]     [3]     [4]
```

**`sizeof` on an array** gives the size of the **whole block**: 5 × 4 = 20 bytes. So
`sizeof(scores) / sizeof(scores[0])` = 20 / 4 = **5 elements**. **`std::size(scores)`** gives
the same count more readably (it comes from `#include <iterator>`).

**Where does the array live?** `scores` is a local variable, so the whole 20-byte block sits
**inside `main`'s stack frame** (Day 9), just like any other local. Making an array costs
nothing extra at run time: the prologue's `subq` already reserves room for it.

**Why the "one solid block" matters for games:** the CPU reads memory fastest when it goes
**in order**, one address after the next. Looping over an array does exactly that. This is
the whole idea behind data-oriented design (Unity DOTS/ECS). You'll come back to it in
Phase 4.

<details><summary><b>Check yourself</b></summary>

1. `double speeds[4];`. What is `sizeof(speeds)`? (A `double` is 8 bytes.)
2. If `&speeds[0]` ends in `...00`, where does `speeds[1]` start?

**Answers:** 1. 4 × 8 = 32 bytes. 2. At `...08` (8 bytes later, because each element is a
`double`).
</details>

---

## 5. Giving an array its starting values

```cpp
#include <iostream>
#include <iterator>

int main()
{
    int full[4] = {1, 2, 3, 4};    // every element given
    int partial[4] = {7, 8};       // first two given, the REST become 0
    int zeros[4] = {};             // empty braces: ALL become 0
    int counted[] = {5, 6, 7};     // no count: the compiler counts for you (3)
    int garbage[4];                // no braces at all: GARBAGE (Day 9!)

    for (int i = 0; i < 4; i++) { std::cout << partial[i] << " "; }
    std::cout << "\n";
    for (int i = 0; i < 4; i++) { std::cout << zeros[i] << " "; }
    std::cout << "\n";
    std::cout << "counted has " << std::size(counted) << " elements\n";
    for (int i = 0; i < 4; i++) { std::cout << garbage[i] << " "; }
    std::cout << "\n";
    std::cout << full[0] << "\n";
    return 0;
}
```
Output (real run):
```
7 8 0 0
0 0 0 0
counted has 3 elements
-1150936752 32758 -1150937619 32758
1
```

The rules:

| You write | Result |
|---|---|
| `int a[4] = {1, 2, 3, 4};` | all four given |
| `int a[4] = {7, 8};` | `7 8 0 0`: missing ones become **0** |
| `int a[4] = {};` | `0 0 0 0`: the easy way to start with all zeros |
| `int a[] = {5, 6, 7};` | the size comes from the list (3) |
| `int a[4];` | **garbage**: leftovers from old stack frames (Day 9 §6) |

Notice that **g++ gave no warning** for printing `garbage`, unlike a plain uninitialized
`int` (Day 2). So the rule is simple: **always write at least `= {}`**.

Giving **more** values than the count is an error:
```cpp
int a[3] = {1, 2, 3, 4};
```
```
error: too many initializers for 'int [3]'
```
(`int [3]` is how g++ writes the type "array of 3 ints".)

<details><summary><b>Check yourself</b></summary>

1. What does `int ammo[5] = {30};` contain?
2. Why did `garbage` print strange numbers?

**Answers:** 1. `30 0 0 0 0`. 2. Without braces, nothing is written into its 16 bytes, so they
still hold whatever an earlier stack frame left there.
</details>

---

## 6. Loops over arrays

This is why arrays exist: **one loop handles every element**, whatever the count. The
standard pattern is:

```cpp
for (int i = 0; i < 5; i++)   // i goes 0, 1, 2, 3, 4
{
    // use scores[i]
}
```

Always **`i < count`**, never `i <= count`. With `<=`, `i` reaches 5, and `scores[5]` doesn't
exist (§7 shows what happens then).

### Sum, average and highest

```cpp
#include <iostream>

int main()
{
    int scores[5] = {90, 75, 60, 85, 98};

    int total = 0;
    int highest = scores[0];
    for (int i = 0; i < 5; i++)
    {
        total += scores[i];
        if (scores[i] > highest)
        {
            highest = scores[i];
        }
    }

    std::cout << "total   = " << total << "\n";
    std::cout << "average = " << total / 5 << "\n";
    std::cout << "average = " << total / 5.0 << "\n";
    std::cout << "highest = " << highest << "\n";
    return 0;
}
```
Output (real run):
```
total   = 408
average = 81
average = 81.6
highest = 98
```

Three things to notice:
- **`total` starts at 0** and collects (accumulates) one element per loop pass.
- **`highest` starts at `scores[0]`, not at 0.** If every score were negative, starting at 0
  would wrongly report 0 as the highest. Starting with a real element is always safe.
- **`total / 5` is integer division (Day 4)**, so `81.6` becomes `81`. Dividing by `5.0` (a
  `double`) keeps the fraction.

### Searching: "where is it?"

```cpp
for (int i = 0; i < 5; i++)
{
    if (scores[i] == 85)
    {
        std::cout << "found at index " << i << "\n";
        break;          // Day 6: stop the loop, we're done
    }
}
```

### The range-based `for`: "for each element"

When you need **every value** but **not the index**, there's a shorter loop. It's like C#'s
`foreach`:

```cpp
#include <iostream>

int main()
{
    int scores[5] = {90, 75, 60, 85, 100};

    for (int s : scores)
    {
        std::cout << s << " ";
    }
    std::cout << "\n";
    return 0;
}
```
Output: `90 75 60 85 100`

Read `for (int s : scores)` as **"for each `int s` in `scores`"**. Each pass, `s` is a
**copy** of the next element. So changing `s` does **not** change the array:

```cpp
for (int s : scores)
{
    s = 0;      // changes the copy only
}
// scores[0] is still 90
```
g++ even warns you: `warning: variable 's' set but not used`. To **change** elements, use the
index loop: `scores[i] = 0;`.

| Use | When |
|---|---|
| `for (int i = 0; i < count; i++)` | You need the index, or you want to **change** elements |
| `for (int s : scores)` | You only **read** every value |

<details><summary><b>Check yourself</b></summary>

1. Why should `highest` start at `scores[0]` instead of `0`?
2. `for (int s : scores) { s = s * 2; }`. Are the scores doubled?

**Answers:** 1. If every element were smaller than 0, the answer would wrongly stay 0.
2. No. `s` is a copy of each element. Use `scores[i] = scores[i] * 2;` in an index loop.
</details>

---

## 7. The big danger: going out of bounds

In C#, `scores[5]` on a 5-element array throws an **`IndexOutOfRangeException`**, so you
find the bug at once. **C++ does no check at all.** It just does the §3 calculation
(`start + 5 × 4`) and reads or writes **whatever memory is there**.

### Reading past the end
```cpp
int scores[5] = {90, 75, 60, 85, 100};
std::cout << scores[5] << "\n";
std::cout << scores[-1] << "\n";
```
Compiles with **no error and no warning**. Output (real run): `0` and `32758`. Just whatever
bytes happened to be there.

### Writing past the end
This is much worse. Here, writing to the array **changes a different variable**:

```cpp
#include <iostream>

int main()
{
    int lives = 3;
    int scores[5] = {90, 75, 60, 85, 100};

    std::cout << "lives     is at " << &lives << "\n";
    std::cout << "scores[0] is at " << &scores[0] << "\n";

    scores[7] = 999;
    std::cout << "lives = " << lives << "\n";
    return 0;
}
```
Output (real run, `-O0`, **no warning at all**):
```
lives     is at 0xdffd9ffe3c
scores[0] is at 0xdffd9ffe20
lives = 999
```

We never wrote `lives = 999`. So what happened? Do the §3 calculation:
- `lives` is at `...3c`, and `scores[0]` is at `...20`.
- `0x3c - 0x20` = `0x1c` = **28 bytes** apart. (`0x1c` = 1 × 16 + 12 = 28.)
- `scores[7]` = start + 7 × 4 = start + **28**. That's exactly where `lives` is!

```
  ...20   ...24   ...28   ...2c   ...30   ...34   ...38   ...3c
+-------+-------+-------+-------+-------+-------+-------+-------+
|  90   |  75   |  60   |  85   |  100  |   ?   |   ?   | lives |
+-------+-------+-------+-------+-------+-------+-------+-------+
  [0]     [1]     [2]     [3]     [4]     "[5]"   "[6]"   "[7]"
 |<---------- the real array ---------->|
```

The CPU did exactly what it was told: "write 999 at start + 28". It has no idea that those
bytes belong to `lives`. In a game, this is the "my player's lives changed and nothing in
the code touches lives!" kind of bug, the hardest kind to find.

**Undefined behavior (UB).** The C++ rules say that using an index outside the array is
**undefined behavior**: the language makes **no promise** about what happens. It might read
junk, change another variable, crash, or seem to work fine today and break when you change
something unrelated. For example, with `-O2`, the compiler placed `lives` somewhere else,
and the same program printed `lives = 3`. **"It seemed to work" proves nothing with UB.**

With `-O2`, g++ also does more analysis and can sometimes warn:
```
warning: array subscript 7 is above array bounds of 'int [5]' [-Warray-bounds=]
```
But at the normal `-O0`, it said **nothing**. **The compiler won't save you; your loop
conditions have to be right.**

The most common way this happens is `<=` in a loop:
```cpp
for (int i = 0; i <= 5; i++)   // BUG: i reaches 5
{
    scores[i] = 0;             // writes one int past the end
}
```

> **Why doesn't C++ check?** A check is an extra compare-and-jump on every single access.
> C++ chooses speed and trusts you. That's why your engine code must get bounds right, and
> why the safer containers you'll meet later (`std::vector`, Day 19) offer checked access as
> an option. Out-of-bounds writes are also the classic cause of security holes ("buffer
> overflows") in real software.

<details><summary><b>Check yourself</b></summary>

1. Does `int a[3]; a[3] = 5;` give a compile error?
2. Why did `scores[7] = 999` change `lives`?

**Answers:** 1. No. It compiles (at `-O0`, with no warning) and writes 4 bytes past the end:
undefined behavior. 2. `scores[7]` means "start + 28 bytes", and `lives` happened to live
exactly 28 bytes after the start of `scores` in this frame.
</details>

---

## 8. Arrays and functions

### `=` doesn't copy a whole array

```cpp
int a[3] = {1, 2, 3};
int b[3] = {};
b = a;
```
```
error: invalid array assignment
```
To copy, use a loop, one element at a time:
```cpp
for (int i = 0; i < 3; i++)
{
    b[i] = a[i];
}
```
Now `b` is a **separate** copy: changing `b[0]` doesn't touch `a[0]`.

### Passing an array to a function

Write the parameter as `int values[]`, **and always pass the count too**:

```cpp
#include <iostream>

int sumArray(int values[], int count)
{
    int total = 0;
    for (int i = 0; i < count; i++)
    {
        total += values[i];
    }
    return total;
}

void resetAll(int values[], int count)
{
    for (int i = 0; i < count; i++)
    {
        values[i] = 0;
    }
}

int main()
{
    int scores[5] = {90, 75, 60, 85, 100};
    std::cout << "sum = " << sumArray(scores, 5) << "\n";

    resetAll(scores, 5);
    std::cout << "after resetAll: scores[0] = " << scores[0] << "\n";
    return 0;
}
```
Output (real run):
```
sum = 410
after resetAll: scores[0] = 0
```

**Wait: `resetAll` changed `main`'s array!** On Day 8, `heal(hp)` couldn't change the
caller's `hp`, because the parameter was a copy. Arrays are the big exception:

**When you pass an array, C++ does not copy the elements. It passes only the address where
the array starts** (8 bytes). The function then uses the §3 calculation (`start + i × 4`) on
**`main`'s own memory**. So `values[i] = 0` writes straight into `main`'s `scores`.

Why doesn't C++ copy it? An array could be 10,000 elements. Copying 40,000 bytes on every
call would be very slow, so C++ just hands over the start address.

### The function doesn't know the count

Since the function only receives a start address, the array's size is **lost**:

```cpp
#include <iostream>

void printSize(int values[])
{
    std::cout << "inside the function: " << sizeof(values) << " bytes\n";
}

int main()
{
    int scores[5] = {90, 75, 60, 85, 100};
    std::cout << "in main: " << sizeof(scores) << " bytes\n";
    printSize(scores);
    return 0;
}
```
```
warning: 'sizeof' on array function parameter 'values' will return size of 'int*' [-Wsizeof-array-argument]
...
in main: 20 bytes
inside the function: 8 bytes
```

In `main`, `sizeof` sees the whole 20-byte block. Inside the function, it sees only the
**8-byte address**. (`int*` in the warning is the C++ name for "an address of an int". That's
a **pointer**, and it's coming on Day 16. For now, just read it as "an address".) This
"forgetting the size" is called **array decay**.

**That's why you always pass the count as a second parameter.**

<details><summary><b>Check yourself</b></summary>

1. `void addBonus(int values[], int count)` adds 10 to every element. After
   `addBonus(scores, 5);`, has `main`'s `scores` changed?
2. Why can't `sumArray` work out the count by itself with `sizeof`?

**Answers:** 1. Yes. The function got the address of `main`'s array, not a copy. 2. It only
receives the start address (8 bytes), so `sizeof(values)` is 8, not the array's size.
</details>

---

## 9. 2D arrays: grids and tile maps

An array can have **two** sizes: rows and columns. That's perfect for a tile map:

```cpp
#include <iostream>

int main()
{
    int map[3][4] = {
        {1, 1, 1, 1},
        {1, 0, 0, 1},
        {1, 1, 0, 1}
    };

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            if (map[row][col] == 1)
            {
                std::cout << "#";
            }
            else
            {
                std::cout << ".";
            }
        }
        std::cout << "\n";
    }
    std::cout << "map[1][2] = " << map[1][2] << "\n";
    std::cout << "&map[0][3] = " << &map[0][3] << "\n";
    std::cout << "&map[1][0] = " << &map[1][0] << "\n";
    return 0;
}
```
Output (real run):
```
####
#..#
##.#
map[1][2] = 0
&map[0][3] = 0xb9711ffacc
&map[1][0] = 0xb9711ffad0
```

- `int map[3][4]` = **3 rows, each of 4 columns** = 12 ints = 48 bytes.
- `map[row][col]`: **row first, then column**. `map[1][2]` is row 1, column 2 (both counted
  from 0).
- An **outer loop over rows** and an **inner loop over columns** (nested loops, Day 6) visits
  every tile. Print `"\n"` after each row.

**In memory, it's still one flat block**, stored **row after row**. The last element of row 0
(`...cc`) is followed directly by the first element of row 1 (`...d0`, 4 bytes later):

```
| row 0: [0][0] [0][1] [0][2] [0][3] | row 1: [1][0] [1][1] ... | row 2: ... |
```

So the CPU finds `map[row][col]` at `start + (row × 4 + col) × 4 bytes`.

<details><summary><b>Check yourself</b></summary>

1. `int grid[2][5];`. How many ints? How many bytes?
2. In the map above, is `map[2][1]` a wall (`1`) or a floor (`0`)?

**Answers:** 1. 2 × 5 = 10 ints = 40 bytes. 2. Row 2 is `{1, 1, 0, 1}`, and column 1 is `1`:
a wall.
</details>

---

## 10. Underneath: C++ arrays vs C# arrays, and one line of assembly

| | C# (Unity) `int[] a = new int[5];` | C++ `int a[5] = {};` |
|---|---|---|
| Where it lives | the heap (managed by the garbage collector) | right inside the stack frame |
| Size | fixed, but chosen at run time | fixed, chosen at compile time |
| Knows its length? | yes: `a.Length` | no: you track the count (`std::size` only works where the array is declared) |
| Bad index | throws `IndexOutOfRangeException` | **no check**: undefined behavior |
| `b = a;` | both names share the same array | error: `invalid array assignment` |
| Passed to a function | the function can change it | the function can change it (only the start address is passed) |

### Optional: indexing in assembly

You don't need this for the exercises. It just shows the §3 calculation happening for real.
This C++:
```cpp
int scores[5] = {90, 75, 60, 85, 100};
int i = 3;
int x = scores[i];
```
becomes this (real `g++ -O0 -S`, clean view, with the frame wrapper and `call __main` left out):
```
movl    $90, -32(%rbp)       # scores[0]
movl    $75, -28(%rbp)       # scores[1]   (4 bytes later)
movl    $60, -24(%rbp)       # scores[2]
movl    $85, -20(%rbp)       # scores[3]
movl    $100, -16(%rbp)      # scores[4]
movl    $3, -4(%rbp)         # i = 3
movl    -4(%rbp), %eax       # eax = i
cltq                         # widen eax to the full 8-byte rax
movl    -32(%rbp,%rax,4), %eax   # eax = the int at  rbp - 32 + rax × 4
movl    %eax, -8(%rbp)       # x = eax
```

- The five elements are **4 bytes apart** in the frame (`-32, -28, -24, -20, -16`): one block.
- **`-32(%rbp,%rax,4)`** is a new kind of memory operand, built for arrays. It means
  **address = `rbp - 32` + `rax × 4`**: the start of the array plus index × element size.
  That's §3, done by the CPU in **one** instruction.
- **`cltq`** just widens the 4-byte `int` index in `eax` to all 8 bytes of `rax`, because
  addresses are 8 bytes.

There's **no compare** anywhere. Nothing checks that `rax` is between 0 and 4. That's §7, in
the machine code.

---

## Key ideas to remember
- An **array** is a fixed number of elements of **one type**, side by side in **one block**
  of memory: `int scores[5];`.
- **Indexes start at 0.** The last one is `count - 1`. An index means "skip this many
  elements": the address is **start + index × element size**.
- `sizeof(array)` = the whole block in bytes. `std::size(array)` (from `<iterator>`) = the
  number of elements, only where the array is declared.
- Start values: `{1, 2}` fills the rest with 0, `{}` makes all 0, and **no braces = garbage**.
- Loop with **`i < count`**. Use the range-based `for (int s : arr)` for reading only, because
  `s` is a copy.
- **No bounds checking:** a bad index is **undefined behavior**. It can silently change
  other variables, usually without any warning.
- Arrays can't be copied with `=`. Copy them with a loop.
- A function gets only the array's **start address**: it **can change the caller's array**,
  and it **doesn't know the size**, so always pass the count.
- `int map[rows][cols]` is a grid stored row after row. Access it with `map[row][col]` and
  nested loops.

**Connecting to games:** inventory slots (`int itemIds[20]`), a high-score table
(`int highScores[10]`), a tile map (`int map[32][32]`), and the last 60 frame times for an FPS
counter are all fixed-size arrays. Engines love them because they're one solid block, with
no heap allocation and no garbage collector, and looping over them is as fast as memory gets.
When you need an array that can **grow**, like C#'s `List<T>`, that's `std::vector` (Day 19).
Underneath, it's built on exactly what you learned today.

Now go to `EXERCISES.md`.
