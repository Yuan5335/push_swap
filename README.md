*This project has been created as part of the 42 curriculum by oben-el, aybaassi.*

# push_swap

## Description

`push_swap` sorts a list of integers with two stacks, `a` and `b`, and 11 operations:
`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb` and `rrr`.
The numbers are given as arguments, the first one being the top of stack `a`. The program
prints a list of operations that leaves `a` sorted in ascending order and `b` empty.

Four strategies are available:

| Flag | Strategy | Complexity class |
|---|---|---|
| `--simple` | Minimum extraction | O(n²) |
| `--medium` | Chunk sort | O(n√n) |
| `--complex` | Binary LSD radix sort | O(n log n) |
| `--adaptive` (default) | Picks one of the three from the input's disorder | depends on the input |

The program measures the **disorder** of the input before sorting, and a `--bench` mode
prints statistics on stderr. As a bonus, a `checker` program verifies that a list of
operations really sorts the stack.

## Instructions

### Compilation

```sh
make        # builds libft, then push_swap
make bonus  # builds checker
make clean  # removes the object files
make fclean # removes the object files, libft.a, push_swap and checker
make re     # fclean, then all
```

Everything compiles with `cc -Wall -Wextra -Werror`, and neither `make` nor `make bonus` relinks
when nothing has changed.

### Usage

```sh
./push_swap [flags] numbers...
```

```sh
./push_swap 2 1 3 6 5 8                 # adaptive strategy (default)
./push_swap --simple 5 4 3 2 1
./push_swap --medium "42 -7 100 3"      # several numbers in one argument
./push_swap --complex "3 2" 1 0         # or mixed
./push_swap --bench 4 67 3 87 23 > /dev/null
```

To check the result:

```sh
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap $ARG | ./checker $ARG         # our checker (bonus)
./push_swap $ARG | ./checker_linux $ARG   # the provided checker
./push_swap $ARG | wc -l                  # number of operations
```

### Argument rules

- Flags come **before** the numbers. An argument starting with `--` is a flag; a single `-`
  followed by digits is a negative number.
- If several strategy flags are given, **the last one is used**.
- An unknown flag (`--foo`) prints `Error`.
- One argument may contain several numbers separated by spaces (`"3 2 1"`).
- `Error` is printed on stderr if an argument is not a number, is a sign alone (`+`, `-`), is
  empty or only spaces, is outside the `int` range, or if a number appears twice
  (`0` and `-0`, or `00` and `0`, are the same number).
- With no numbers (no arguments, or only flags), nothing is printed.
- If the numbers are already sorted, nothing is printed.

### Bench mode

With `--bench`, after sorting, the program prints on **stderr**:

```
[bench] disorder: 48.62%
[bench] strategy: Medium / O(n√n)
[bench] total_ops: 751
[bench] sa: 0 sb: 0 ss: 0 pa: 100 pb: 100
[bench] ra: 279 rb: 141 rr: 0 rra: 0 rrb: 131 rrr: 0
```

In adaptive mode, the strategy line shows the class of the method that was used, for example
`Adaptive / O(n log n)`. stdout only contains the operations, so the output can still be piped
into a checker.

## Algorithms

### Ranks

After parsing, each number receives a **rank**: how many values are smaller than it
(`42 -7 100 3` has the ranks `2 0 3 1`). Ranks always go from `0` to `n - 1`, so:

- a rank is also the number's final position;
- a group of values is a simple range of ranks, which the chunk sort uses;
- every rank is a small non-negative integer, which the radix sort needs.

### Cheapest rotation

To bring the element at position `p` (0 = top) of a stack of size `s` to the top, `ra` costs
`p` moves and `rra` costs `s - p`. The simple and medium strategies always use the cheaper one.

### Disorder

Before any operation, the program counts the pairs `(i, j)` where `i` is above `j` and
`a[i] > a[j]`, then divides by the number of pairs, `n(n - 1) / 2`.
The result is 0 for a sorted stack, 1 for a reversed one, and about 0.5 for a random one.

### Simple: minimum extraction, O(n²)

While `a` is not empty: bring the smallest number to the top with the cheapest rotation, then
`pb`. When everything is in `b`, push it all back with `pa`. The smallest numbers were pushed
first, so they come back last and end up on top: `a` is sorted.

**Complexity:** `n` pushes, each needing up to `n / 2` rotations, gives O(n²) operations.

### Medium: chunk sort, O(n√n)

**Phase 1.** The ranks are split into chunks of size `k`. Every element of the chunk `[0, k)` is
pushed to `b` in the order it is found: if the top of `a` belongs to the current chunk, `pb`,
otherwise `ra`. When `b` holds `k` elements, the next chunk `[k, 2k)` starts, until `a` is empty.

**Phase 2.** `b` is now ordered chunk by chunk, but not inside each chunk. The largest element
of `b` is brought to the top (cheapest of `rb` and `rrb`) and pushed with `pa`, until `b` is
empty. `a` fills up in sorted order.

**Chunk size.** Chunks that are too small make phase 1 go around `a` many times; chunks that are
too large leave `b` in disorder, so phase 2 rotates more. Measured on random inputs:

| Chunk size | 100 numbers | 500 numbers |
|---|---|---|
| 4 | ~1,270 | ~26,300 |
| 10 | ~820 | ~13,300 |
| 15 | ~740 | ~10,000 |
| 20 | ~755 | ~8,600 |
| 30 | ~770 | ~7,400 |
| 40 | ~870 | ~7,270 |

The best size grows like √n, so we use `k = 28 × ⌊√n⌋ / 10`: 15 for 100 numbers, 33 for 500.
`math.h` is not allowed, so the square root is computed with a loop.

**Complexity:** with `k ≈ √n`, there are about √n chunks and each one costs at most one pass over
`a` (`n` operations), so phase 1 is O(n√n). In phase 2, the largest element of `b` is always in the
top chunk, at most about `k` positions from the top or the bottom: O(√n) per element, so O(n√n).

### Complex: binary LSD radix sort, O(n log n)

The ranks are sorted bit by bit, starting from the least significant one. For each bit, each of
the `n` elements of `a` is looked at once: `pb` if the bit is 0, `ra` if it is 1. Then everything
comes back with `pa`. A pass keeps the order inside the "0" group and inside the "1" group, so
after the pass on the highest bit the stack is sorted. The number of passes is the number of bits
of `n - 1`: 7 for 100 numbers, 9 for 500.

**Complexity:** ⌈log₂ n⌉ passes of at most `2n` operations, so O(n log n). It always takes
1,084 operations for 100 numbers and 6,784 for 500.

### Adaptive

| Disorder | Method | Class |
|---|---|---|
| < 0.2 | Simple | O(n²) |
| 0.2 to < 0.5 | Medium | O(n√n) |
| ≥ 0.5 | Complex | O(n log n) |

**Why these thresholds.**
- **Low disorder:** the numbers are mostly in order, so each minimum is found close to the top.
  For example, one swap of two distant numbers costs about 240 operations for 100 numbers and
  about 1,200 for 500.
- **Medium disorder:** the chunk sort gave the lowest counts in our measurements.
- **High disorder:** radix sort costs the same whatever the order, and it has the best class.

### Results

Operations on random inputs, all verified with `checker_linux`:

| Strategy | 100 numbers | 500 numbers |
|---|---|---|
| Simple | ~1,480 | ~31,900 |
| Medium | ~730 (max 819) | ~7,370 (max 7,584) |
| Complex | 1,084 | 6,784 |
| **Adaptive (default)** | **~905 (max 1,084)** | **~7,030 (max 7,448)** |

The subject asks for fewer than 2,000 operations for 100 numbers and fewer than 12,000 for 500.
A complexity class describes how a strategy **grows**, not which one is fastest at a given size:
radix sort has the best class, but at 100 numbers the chunk sort uses fewer operations.

## Bonus: checker

```sh
./checker numbers...     # then type operations, one per line, and Ctrl+D
```

`checker` takes the same numbers as `push_swap` (with the same parsing and the same errors,
but no flags). It reads operations from stdin with `get_next_line`, one per line, each ending
with `\n`. It runs them **without printing them**, then prints:

- `OK` if `a` is sorted and `b` is empty;
- `KO` otherwise;
- `Error` on stderr if an argument is invalid, or if a line is not exactly one of the 11
  operations followed by `\n` (`"sa"` without a newline, `"sa \n"`, `"SA\n"` or an empty line
  are all errors).

With no arguments it prints nothing. An operation on a stack that is too small (`pa` with `b`
empty, `sa` with one number) does nothing, as in the provided checker. When an invalid line
is found, the checker reads and frees the rest of the input before printing `Error`, so the
buffer kept by `get_next_line` is freed too.

The checker reuses the parsing, the stack functions and the four "silent" movements of
`push_swap`. We compared its answers with `checker_linux` on more than 1,000 inputs (correct
sequences, sequences with one operation removed or added, invalid lines and random
operations), and they were identical every time.

## Technical choices

- **Stack:** a singly linked list; each node stores `value`, `index` (its rank) and `next`.
  `ra` and `rra` walk the list to reach the last nodes, which costs time but no extra printed
  operations, and stays instant for 500 numbers.
- **One context struct:** `t_data` holds both stacks, the chosen strategy, the bench flag and the
  11 operation counters. Every function receives a pointer to it, so there are no global variables.
- **Two layers of operations:** `swap`, `push`, `rotate` and `rev_rotate` only move nodes; the
  checker uses them directly. The 11 operations of `push_swap` call them, increase their counter
  and print their own name once, so `ss` prints `ss`, not `sa` and `sb`.
- **Memory:** every exit path frees the stacks and, during parsing, the array returned by
  `ft_split`. Checked with `valgrind --leak-check=full` on both programs.

## Resources

- [Radix sort](https://en.wikipedia.org/wiki/Radix_sort)
- [Selection sort](https://en.wikipedia.org/wiki/Selection_sort): minimum extraction in its version for stacks
- [Inversion (discrete mathematics)](https://en.wikipedia.org/wiki/Inversion_(discrete_mathematics)): the idea behind the disorder metric
- [Big O notation](https://en.wikipedia.org/wiki/Big_O_notation)

### Use of AI

- **Guidance:** it proposed an overall architecture and split the work into small steps, with
  questions and paper exercises (the chunk and radix sorts by hand).
- **Measurements:** it ran the chunk-size and bubble-sort experiments reported above.
- **Final cleanup:** on our final version, it reformatted the code for the Norm (whitespace only),
  fixed two bugs in the checker (it answered `OK` when `b` was not empty, and `pa`/`pb` on an empty
  stack crashed it), removed trailing spaces from the bench lines, and wrote this README from the
  code and the measurements. The operations printed by `push_swap` are unchanged. We reviewed
  every change.

## Contributions

| Member | Work |
|---|---|
| oben-el | Parsing and error handling, the `checker` bonus program, the complex strategy (radix sort), Makefile |
| aybaassi | Stacks and operations, the simple and medium strategies, ranks, disorder, adaptive strategy, bench mode |
