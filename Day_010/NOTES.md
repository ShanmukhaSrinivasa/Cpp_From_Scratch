# Day 10 — My Notes (Arrays & Loops over Arrays)

> Each question says where its answer is. The sentence starters are optional. If you can't
> answer something after re-reading, write **"? I don't get: …"**. That's what the review
> is for.

## Recall: 3 things I remember from Day 9 (without looking)
1.
2.
3.

## Explain it like I'm teaching a friend
- What is an **array**? What do all its elements have in common, and can its size change?
  *(§2)*
-

- Why does the first element have index **0**? What's the last valid index of an array of
  `n` elements? *(§3)*
  - *Starter: "An index means how many elements to… so the first one is…"*
-

- How does the CPU find `scores[i]` in memory? Write the calculation. *(§3, §4, §10)*
-

- What's the difference between `sizeof(scores)` and `std::size(scores)`? *(§4)*
-

- What do `int a[4] = {7, 8};`, `int a[4] = {};` and `int a[4];` each contain? *(§5)*
-

- Why should "find the highest" start with `scores[0]` instead of `0`? *(§6)*
-

- When do you use `for (int i = 0; i < count; i++)`, and when `for (int s : scores)`? Why
  can't the second one change the array? *(§6)*
-

- What happens in C++ when you use an index outside the array? How is that different from
  C#? What is **undefined behavior**? *(§7)*
  - *Starter: "C++ doesn't check… it just calculates… so it reads or writes… Undefined
    behavior means…"*
-

- Explain how `scores[7] = 999;` changed `lives`. Use the addresses. *(§7)*
-

- When you pass an array to a function, what actually gets passed? Why can the function
  change the caller's array, when Day 8's `heal(hp)` couldn't change `hp`? *(§8)*
  - *Starter: "Only the… is passed, not a copy of the elements, so the function works
    on…"*
-

- Why must you pass the **count** along with an array? *(§8)*
-

- How is `int map[3][4]` stored in memory? Which index comes first in `map[row][col]`? *(§9)*
-

## Exercise notes

### Ex 1
- `sizeof` vs `std::size`, and why they're different:
- Last two hex digits of each address:

### Ex 2 — predictions
| Line | My prediction | Actual | Rule (if I was wrong) |
|---|---|---|---|
| A | | | |
| B | | | |
| C | | | |
| D | | | |
| E | | | |
| F | | | |

### Ex 3
- Did "highest" work with all-negative scores?

### Ex 4
- Results for first / last / missing target:

### Ex 5 — break it
| Part | Predicted | Real message / output |
|---|---|---|
| a | | |
| b | | |
| c | | |
| d | | |
| e | | |

- e) My addresses, the hex subtraction, and the index that hits `lives`:
- e) With `-O2`:

### Ex 6
- Will `doubleAll` change `main`'s array? Why is it different from Day 8's `heal`?
- How many swaps for 5 elements? For 6? What went wrong when the loop ran to `count`?

### Ex 7 (bonus)
- Why do the edge walls protect against going out of bounds?

## Questions I still have
-
