# Day 10 — Exercises: Arrays & Loops over Arrays

Work inside `Day_010`, one folder per exercise (`Ex_1/`, `Ex_2/`…). **Type everything
yourself.**

Compile command:
```bash
g++ -std=c++20 -Wall -Wextra file.cpp -o file.exe
```

Every exercise only needs today's lesson and earlier days. Each one names the sections that
explain it. If you're stuck, re-read that section first. If it still doesn't make sense,
write "? I don't get: …" in NOTES and move on.

---

## Ex 1 — Your first array (§2, §3, §4)
Make `int highScores[5] = {1200, 950, 800, 640, 300};`, then:
1. Print every score with a `for` loop, in the form `#1: 1200` … `#5: 300`. (The index is
   `0`–`4`, but players count from 1, so print `i + 1`.)
2. A new score of `870` replaces 5th place (`300`). Change that element, then print the list
   again.
3. Print `sizeof(highScores)` and `std::size(highScores)` (remember `#include <iterator>`).
   In NOTES, explain why they're different numbers.
4. Print the address of every element (`&highScores[i]`). In NOTES, write the last two hex
   digits of each one, and check that they go up by 4.

---

## Ex 2 — Predict, then check (§3, §5, §6)
**Write all six predictions (A–F) in NOTES first.** Then type it, run it, and compare.

```cpp
#include <iostream>
#include <iterator>

int main()
{
    int a[5] = {4, 8};
    int b[] = {1, 2, 3, 4, 5, 6};
    int c[3] = {};

    std::cout << a[1] + a[4] << "\n";             // A
    std::cout << std::size(b) << "\n";            // B
    std::cout << sizeof(b) << "\n";               // C

    c[2] = a[0] * 2;
    std::cout << c[0] << " " << c[2] << "\n";     // D

    int i = 2;
    a[i + 1] = 7;
    std::cout << a[3] << " " << a[i] << "\n";     // E

    for (int x : b)
    {
        if (x % 2 == 0)
        {
            std::cout << x << " ";
        }
    }
    std::cout << "\n";                            // F
    return 0;
}
```
For any prediction you got wrong, write in NOTES which rule from §5 or §6 explains it.

---

## Ex 3 — Score statistics (§6)
Ask the player for **6** round scores with `std::cin`, storing them in an array with a
loop (`std::cin >> scores[i];`). Then print:
1. the total,
2. the average **with decimals** (`81.6`, not `81`),
3. the highest **and** the lowest score,
4. how many rounds were **above** the average.

Hint for 4: you need the average first, so that's a **second** loop over the array, after
the first one has finished.

Test it with negative numbers too (e.g. all scores `-5`). Does your highest still come out
right? If not, re-read the "Three things to notice" in §6.

---

## Ex 4 — Array functions (§6, §8)
Write these functions, and call each one from `main` with a test array:

```cpp
int findIndex(int values[], int count, int target);   // index of target, or -1 if not there
int countAbove(int values[], int count, int limit);   // how many elements are > limit
bool contains(int values[], int count, int target);   // true if target is anywhere in it
```

Rules:
- Every loop uses the `count` parameter, not a fixed `5`.
- `contains` must **call `findIndex`** instead of writing its own loop. (One line is enough!)
- Test a target that's the **first** element, one that's the **last**, and one that's
  **missing**. Write the results in NOTES.

---

## Ex 5 — Break it on purpose (§5, §6, §7, §8)
Make one small program for each part. For each one, write in NOTES: what you **predicted**,
then the **real message or output**, copied from the terminal.

- **a)** `int a[3] = {1, 2, 3, 4};`
- **b)** Two arrays `int a[3] = {1, 2, 3};` and `int b[3] = {};`, then `b = a;`
- **c)** A function `void printSize(int values[])` that prints `sizeof(values)`. Call it with a
  5-element array, and print `sizeof` in `main` too.
- **d)** A range-based loop that tries to reset the array: `for (int s : scores) { s = 0; }`.
  Then print `scores[0]`. Was it reset? Read the warning.
- **e) The silent one.** Type the `lives` / `scores[7]` program from §7 and run it.
  1. Does `lives` change on your computer? Was there any warning?
  2. Using **your** two printed addresses, work out (in hex, then in decimal) how many bytes
     apart `scores[0]` and `lives` are. Divide by 4. That's the index that hits `lives` on
     your machine. If it's not 7, change the program to use your index, and check that
     `lives` changes.
  3. Compile it again with `-O2` added. Is there a warning now? What does `lives` print?

---

## Ex 6 — Functions that change arrays (§8)
Write:
```cpp
void doubleAll(int values[], int count);   // every element × 2
void reverse(int values[], int count);     // {1, 2, 3, 4, 5} becomes {5, 4, 3, 2, 1}
void printArray(int values[], int count);  // prints like: 1 2 3 4 5
```
1. **Predict first (in NOTES):** after `doubleAll(nums, 5);`, will `main`'s `nums` be
   doubled? Compare with Day 8's `heal(hp)`, which did **not** change `hp`. Why is it different?
2. For `reverse`, swap the first and last elements, then the second and the second-to-last,
   and so on. To swap two elements, you need a temporary variable:
   `int temp = values[i]; values[i] = values[count - 1 - i]; values[count - 1 - i] = temp;`
3. **Think:** how many swaps does `reverse` need for 5 elements? For 6? What goes wrong if
   your loop runs all the way to `count`? (Try it, and print the result.)
4. Test `reverse` with a 5-element **and** a 6-element array.

---

## Ex 7 — Bonus: a walkable tile map (§9)
Optional, and the hardest one today. Take it step by step.

1. Make a map like this (`1` = wall, `0` = floor):
   ```cpp
   int map[5][8] = {
       {1, 1, 1, 1, 1, 1, 1, 1},
       {1, 0, 0, 0, 1, 0, 0, 1},
       {1, 0, 1, 0, 0, 0, 1, 1},
       {1, 0, 0, 0, 1, 0, 0, 1},
       {1, 1, 1, 1, 1, 1, 1, 1}
   };
   ```
2. Keep the player's position in two `int`s: `playerRow = 1`, `playerCol = 1`.
3. Print the map with nested loops: `P` where the player is, `#` for walls, `.` for floor.
4. In a loop, read one `char` (`w` = up, `s` = down, `a` = left, `d` = right, `q` = quit).
   Work out the **new** row and column first. **Only move if `map[newRow][newCol]` is `0`.**
   Then print the map again.
5. Think (in NOTES): the walls are all around the edge. Why does that protect you from going
   out of bounds (§7)? What could happen if row 0 had a floor tile and the player walked up?

Up is row **− 1** (row 0 is printed at the top), and down is row **+ 1**.
