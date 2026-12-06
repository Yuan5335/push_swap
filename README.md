*This project has been created as part of the 42 curriculum by oben-el, aybaassi.*

# push_swap

## Description

`push_swap` sorts a list of integers with two stacks, `a` and `b`, and 11 operations:
`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb` and `rrr`.
The numbers are given as arguments, with the first one on top of stack `a`. The program
prints a list of operations that leaves `a` sorted in ascending order and `b` empty.

The program offers four strategies, chosen with a flag:

| Flag | Strategy | Complexity class |
|---|---|---|
| `--simple` | Minimum extraction | O(n²) |
| `--medium` | Chunk sort | O(n√n) |
| `--complex` | Binary LSD radix sort | O(n log n) |
| `--adaptive` (default) | Picks one of the three from the input's disorder | depends on the input |

It also computes the **disorder** of the input before sorting, and a `--bench` mode prints
statistics on stderr.

## Instructions

### Compilation

```sh
make        # builds libft, then push_swap
make clean  # removes the object files
make fclean # removes the object files, libft.a and push_swap
make re     # fclean, then all
```

The project compiles with `cc -Wall -Wextra -Werror` and does not relink when nothing changed.

### Usage

```sh
./push_swap [flags] numbers...
```

```sh
./push_swap 2 1 3 6 5 8                 # adaptive strategy (default)
./push_swap --simple 5 4 3 2 1
./push_swap --medium "42 -7 100 3"      # several numbers in one argument
./push_swap --complex "3 2" 1 0         # or mixed
./push_swap --bench --medium 4 67 3 87 23 > /dev/null
```

To check the result with the provided checker:

```sh
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap $ARG | ./checker_linux $ARG   # OK
./push_swap $ARG | wc -l                  # number of operations
```

### Argument rules

- Flags come **before** the numbers. Any argument that starts with `--` is read as a flag;
  a single `-` followed by digits is a negative number.
- If several strategy flags are given, **the last one is used**.
- An unknown flag (`--foo`) prints `Error`.
- One argument can hold several numbers separated by spaces (`"3 2 1"`).
- `Error` is printed on stderr when an argument is not a number, is a sign alone (`+`, `-`),
  is empty or only spaces, is outside the `int` range, or when a number appears twice
  (`0` and `-0` count as the same number).
- With no numbers (no arguments, or only flags), the program prints nothing.
- If the input is already sorted, the program prints nothing.

### Bench mode

With `--bench`, the program prints after sorting, on **stderr**:

```
[bench] disorder: 50.20%
[bench] strategy: Medium / O(n√n)
[bench] total_ops: 751
[bench] sa: 0 sb: 0 ss: 0 pa: 100 pb: 100
[bench] ra: 271 rb: 136 rr: 0 rra: 0 rrb: 144 rrr: 0
```

In adaptive mode, the strategy line shows the class that was actually used, for example
`Adaptive / O(n log n)`. Since stdout only contains the operations, the output can still be
piped into the checker.

## Algorithms

### Ranks

Right after parsing, each number gets a **rank**: the number of values smaller than it
(`42 -7 100 3` gets the ranks `2 0 3 1`). Ranks always go from `0` to `n - 1`, so:

- a rank is also the final position of the number;
- a group of values is a simple range of ranks, which the chunk sort uses;
- every rank is a small non-negative integer, which the radix sort needs.

### Cheapest rotation

To bring the element at position `p` (0 = top) of a stack of size `s` to the top, `ra` costs
`p` moves and `rra` costs `s - p`. The simple and medium strategies always choose the cheaper
direction.

### Disorder

Before any operation, the program counts the pairs `(i, j)` where `i` is above `j` and
`a[i] > a[j]`, then divides by the total number of pairs, `n(n - 1) / 2`.
The result is 0 for a sorted stack, 1 for a reversed one, and about 0.5 for random input.

### Simple: minimum extraction, O(n²)

As long as `a` is not empty: bring the smallest element to the top using the cheapest rotation,
then `pb`. When everything is in `b`, push it all back with `pa`. The smallest elements were
pushed first, so they come back last and end up on top: `a` is sorted.

**Complexity:** `n` pushes, each needing up to `n / 2` rotations, gives O(n²) operations.

### Medium: chunk sort, O(n√n)

**Phase 1.** The ranks are split into chunks of size `k`. The program pushes every element of
the chunk `[0, k)` to `b`, in the order it finds them: if the top of `a` belongs to the current
chunk, `pb`; otherwise `ra`. When `b` holds `k` elements, it moves on to `[k, 2k)`, and so on
until `a` is empty.

**Phase 2.** `b` is now ordered chunk by chunk, but not inside each chunk. The program brings
the largest element of `b` to the top (cheapest of `rb` and `rrb`), then `pa`, until `b` is empty.
`a` fills up in sorted order.

**Chunk size.** Chunks that are too small make phase 1 go around `a` many times; chunks that are
too large leave `b` disordered, so phase 2 rotates more. We measured several sizes on random
inputs:

| Chunk size | 100 numbers | 500 numbers |
|---|---|---|
| 4 | ~1,270 | ~26,300 |
| 10 | ~820 | ~13,300 |
| 15 | ~740 | ~10,000 |
| 20 | ~755 | ~8,600 |
| 30 | ~770 | ~7,400 |
| 40 | ~870 | ~7,270 |

The best size grows like √n, so we use `k = 3 × ⌊√n⌋ / 2`: 15 for 100 numbers and 33 for 500.
`math.h` is not allowed, so the square root is computed with a loop.

**Complexity:** with `k ≈ √n`, there are about √n chunks and each costs at most one pass over `a`
(`n` operations), so phase 1 is O(n√n). In phase 2, the largest element of `b` is always in the
top chunk, at most about `k` positions from the top or the bottom: O(√n) per element, so O(n√n)
in total.

### Complex: binary LSD radix sort, O(n log n)

The ranks are sorted one bit at a time, starting from the least significant bit. For each bit,
the program looks at each of the `n` elements of `a` once: `pb` if the bit is 0, `ra` if it is 1.
Then it moves everything back with `pa`. Each pass keeps the relative order inside the "0" group
and inside the "1" group, so after the pass on the highest bit the stack is sorted. The number of
passes is the number of bits of `n - 1`: 7 for 100 numbers, 9 for 500.

**Complexity:** ⌈log₂ n⌉ passes of at most `2n` operations each, so O(n log n). It always takes
exactly 1,084 operations for 100 numbers and 6,784 for 500.

### Adaptive

| Disorder | Strategy | Class |
|---|---|---|
| < 0.2 | Simple | O(n²) |
| 0.2 to < 0.5 | Medium | O(n√n) |
| ≥ 0.5 | Complex | O(n log n) |

**Why these thresholds.**
- **Low disorder:** the elements are mostly in order already, so minimum extraction finds each
  minimum close to the top. One swap of two distant numbers costs 241 operations for 100 numbers
  and 1,201 for 500.
- **Medium disorder:** the chunk sort gave the lowest counts in our measurements.
- **High disorder:** radix sort costs the same whatever the order, and it has the best
  complexity class.

**A method we tried and rejected: bubble sort.** In one pass, the program goes around `a` with
`ra`, using `sa` whenever the top two are in the wrong order. It is very good when the misplaced
elements are neighbours (`2 1 3 5 4 6` takes 8 operations), but an element far from its place
only moves one position per pass. With one swap of two distant numbers among 100, it needed
5,609 operations, against about 250 for minimum extraction, so we did not keep it.

### Results

Average number of operations on random inputs (20 runs each):

| Strategy | 100 numbers | 500 numbers |
|---|---|---|
| Simple | ~1,490 | ~32,560 |
| Medium | ~730 | ~7,310 |
| Complex | 1,084 | 6,784 |
| Adaptive (default) | ~930 (max 1,084) | ~7,040 (max 7,524) |

The subject asks for fewer than 2,000 operations for 100 numbers and fewer than 12,000 for 500.
Note that a complexity class describes how a strategy **grows**, not which is fastest at a given
size: radix sort has the best class, but at 100 numbers the chunk sort uses fewer operations.

## Technical choices

- **Stack:** a singly linked list. Each node stores `value`, `index` (its rank) and `next`.
  `ra` and `rra` walk the list to find the last nodes; that costs time, not printed
  operations, and is instant for 500 elements.
- **One context struct:** `t_data` holds both stacks, the chosen strategy, the bench flag and
  the 11 operation counters. Every function receives a pointer to it, so the project has no
  global variables.
- **Two layers of operations:** `swap`, `push`, `rotate` and `rev_rotate` only move nodes. The
  11 operations (`sa`, `pb`, `rrr`…) call them, increase their counter and print their own name
  once, which is why `ss` prints `ss` and not `sa` and `sb`.
- **Memory:** every error path frees the stack and, during parsing, the array returned by
  `ft_split`. Checked with `valgrind --leak-check=full`.

## Resources

- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort): minimum extraction is its version for stacks
- [Bubble sort](https://en.wikipedia.org/wiki/Bubble_sort)
- [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)): the idea behind the disorder metric
- [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation)

### Use of AI

We used Claude (Anthropic) as a tutor, asking it not to give us the algorithms directly.

- **Guidance:** it proposed an overall architecture and split the work into small steps, with
  questions and paper exercises (the orders of 3 numbers, chunk and radix sorts by hand). We
  wrote the parsing, the operations, the strategies, the ranks, the disorder and the bench mode.
- **Review and tests:** it compiled and tested our versions, with a memory checker and a script
  that replays the printed operations, and pointed out bugs that we then fixed.
- **Measurements:** it ran the chunk-size and bubble-sort experiments reported above.
- **Final cleanup:** on our rewritten version, it reformatted the code for the Norm (whitespace
  only), added the missing `stack_clear` calls at the end of `main` (memory leak), and wrote this
  README from the code and our measurements. We reviewed every change.

## Contributions

| Member | Main work |
|---|---|
| oben-el | … |
| aybaassi | … |
