*This project has been created as part of the 42 curriculum by dsaib, isel-had.*

## Description

**Push_swap** is an algorithmic project whose goal is to sort a list of unique integers in ascending order using two stacks (`a` and `b`) and a restricted set of stack operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`), while minimizing the total number of generated operations.

To explore algorithmic trade-offs under the Push_swap operation model, this implementation embeds four distinct sorting strategies selectable at runtime:
- **Simple (`--simple`)**: $O(n^2)$ minimum extraction and direct small-stack sorting.
- **Medium (`--medium`)**: $O(n\sqrt{n})$ chunk-based partitioning and greedy maximum reinsertion.
- **Complex (`--complex`)**: $O(n \log n)$ LSD binary radix sort on normalized indices.
- **Adaptive (`--adaptive`, default)**: Dynamically measures the initial **disorder metric** $\in [0, 1]$ before performing any move and selects the appropriate regime.

The project also includes:
- A benchmark mode (`--bench`) outputting disorder percentage, selected strategy, theoretical complexity class, total operation count, and per-operation breakdown to `stderr`.
- A bonus `checker` program that validates whether a sequence of instructions from `stdin` properly sorts stack `a` with stack `b` ending empty.

---

## Instructions

### Compilation

Compile the mandatory `push_swap` binary:
```bash
make
```

Compile both `push_swap` and the bonus `checker` binary:
```bash
make bonus
```

Clean object files or all build artifacts:
```bash
make clean
make fclean
make re
```

### Execution

Run `push_swap` with the default adaptive strategy:
```bash
./push_swap 4 67 3 87 23
```

Force a specific sorting strategy (`--simple`, `--medium`, `--complex`, `--adaptive`):
```bash
./push_swap --simple 5 4 3 2 1
./push_swap --medium "7 1 9 3 6"
./push_swap --complex 4 67 3 87 23
```

Enable benchmark metrics on `stderr` while piping operations to `checker`:
```bash
ARG="4 67 3 87 23"
./push_swap --bench --adaptive $ARG 2> bench.txt | ./checker $ARG
cat bench.txt
```

Test on larger random inputs (100 and 500 numbers):
```bash
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap $ARG | wc -l
./push_swap $ARG | ./checker $ARG
```

---

## Algorithm Design & Complexity Analysis

All inputs are first validated (integer syntax, 32-bit signed integer bounds, no duplicates) and mapped to normalized rank indices in $[0, n - 1]$ (`assign_index`). This decouples the sorting logic from negative values or arbitrary value gaps.

### 1. Disorder Metric

Before any stack operation is executed, `compute_disorder` evaluates all $\binom{n}{2} = \frac{n(n-1)}{2}$ ordered pairs $(i, j)$ with $i < j$ in stack `a`:

$$\text{disorder} = \frac{\text{mistakes}}{\text{total\_pairs}}, \quad \text{where } \text{mistakes} = \sum_{0 \le i < j < n} \mathbb{I}(a[i] > a[j])$$

- $\text{disorder} = 0$: stack `a` is already sorted.
- $\text{disorder} = 1$: stack `a` is strictly reverse-sorted.

### 2. Implemented Strategies & Upper Bounds

#### A. Simple Strategy — $O(n^2)$ (`sort_simple`)
- **Technique**: Iteratively locates the current minimum rank index in `a`, rotates it to the top using the shortest direction (`ra` or `rra`), and pushes it to `b` (`pb`) until $3$ elements remain in `a`. The remaining $3$ elements are sorted in at most $2$ operations (`sort_three`), and elements in `b` are pushed back (`pa`).
- **Time Complexity (Push_swap operations)**: Finding and bringing each of the $n - 3$ minimums to the top takes at most $\lfloor n/2 \rfloor$ rotations, resulting in $\sum_{k=4}^{n} O(k) = O(n^2)$ operations in the worst case.
- **Space Complexity**: $O(n)$ for doubly-linked stack nodes and $O(1)$ auxiliary variables.

#### B. Medium Strategy — $O(n\sqrt{n})$ (`sort_medium`)
- **Technique**: Uses range-based chunk partitioning with a dynamic window `range` $= \lfloor 1.5 \sqrt{n} \rfloor$. Elements whose rank falls within the sliding threshold are pushed to `b` (`pb`), with smaller elements rotated to the bottom of `b` (`rb`) to form a rough hourglass/butterfly distribution. Once `a` is empty, `push_back_to_a` repeatedly locates the current maximum in `b`, rotates it via the shortest path (`rb` or `rrb`), and pushes it back to `a` (`pa`).
- **Time Complexity (Push_swap operations)**:
  - *Phase 1 (Chunking to `b`)*: Partitioning into $\Theta(\sqrt{n})$ chunks requires $O(\sqrt{n})$ passes over elements in `a`, yielding $O(n\sqrt{n})$ rotations and $n$ `pb` operations.
  - *Phase 2 (Reinsertion to `a`)*: Because elements are pre-ordered by chunks in `b`, the maximum is always near the top or bottom of `b` (within $O(\sqrt{n})$ positions), yielding $O(n\sqrt{n})$ rotations and $n$ `pa` operations.
  - Total operation upper bound: $O(n\sqrt{n})$.
- **Space Complexity**: $O(n)$ for stack storage and $O(1)$ auxiliary memory.

#### C. Complex Strategy — $O(n \log n)$ (`sort_complex`)
- **Technique**: Least Significant Digit (LSD) binary radix sort on normalized indices. For each bit position $b \in [0, \lceil \log_2 n \rceil - 1]$ (skipping bits where all elements share the same bit value via `has_mixed_bits`), the algorithm inspects all $n$ elements of `a`: elements with bit $0$ are pushed to `b` (`pb`), and elements with bit $1$ are rotated to the bottom of `a` (`ra`). All elements in `b` are then returned to `a` (`pa`), stopping early if `a` becomes sorted.
- **Time Complexity (Push_swap operations)**: Each bit pass executes at most $n$ operations (`ra` or `pb`) plus at most $n$ `pa` operations, i.e., at most $2n$ operations per bit. Since normalized indices lie in $[0, n - 1]$, there are at most $\lceil \log_2 n \rceil$ bits, giving an upper bound of $2n \lceil \log_2 n \rceil = O(n \log n)$ operations.
- **Space Complexity**: $O(n)$ for stack storage and $O(1)$ auxiliary memory.

### 3. Adaptive Regime Thresholds (`sort_adaptive`)

The adaptive selector combines a small-stack guard with the subject's disorder regimes:
1. **Small-input guard ($n \le 5$)**: Dispatches directly to `sort_simple`. On tiny stacks, even a single misplaced element yields a high inversion ratio (e.g., `"3 1 2"` has $\text{disorder} = 2/3 \approx 0.67$), whereas `sort_simple` solves $n \le 3$ in at most $2$ moves and $n \le 5$ in under $12$ moves ($O(1)$ constant overhead).
2. **Low disorder ($\text{disorder} < 0.2$) $\rightarrow$ `sort_simple` ($O(n^2)$)**: When fewer than $20\%$ of pairs are inverted, the input is nearly sorted; simple minimum extraction and early `is_sorted` checks avoid the setup overhead of chunking or multi-bit passes.
3. **Medium disorder ($0.2 \le \text{disorder} < 0.5$) $\rightarrow$ `sort_medium` ($O(n\sqrt{n})$)**: Moderate disorder benefits from $\sqrt{n}$ chunk partitioning, which keeps constant factors very low on medium-to-large inputs without paying full radix pass costs.
4. **High disorder ($\text{disorder} \ge 0.5$) $\rightarrow$ `sort_complex` ($O(n \log n)$)**: When half or more of all pairs are inverted, deterministic bit-by-bit radix partitioning guarantees an $O(n \log n)$ upper bound regardless of adversarial permutations.

---

## Group Contributions

- **`<login1>`**: Argument parsing & validation (`ft_split`, `parse_args`, overflow/duplicate handling), doubly-linked stack data structure, stack operations (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`), `Simple` and `Medium` sorting algorithms.
- **`<login2>`**: Disorder metric computation, `Complex` (LSD radix) and `Adaptive` strategies, benchmark mode (`--bench` formatting and operation counters), bonus `checker` program (`get_next_line` and instruction executor), and project documentation.

---

## Resources

- Donald E. Knuth, *The Art of Computer Programming, Volume 3: Sorting and Searching* — Analysis of inversions, disorder measures, and radix/distribution sorting.
- Push_swap algorithmic references & complexity notes on stack-based sorting models (chunk partitioning and LSD radix sort).
- **AI Usage Disclosure**: AI tools were used as a review and coaching assistant to verify edge cases in argument parsing and floating-point rounding in benchmark output, analyze operation upper bounds for the adaptive thresholds, and structure this `README.md`. All C source code, data structures, and algorithms were written, tested, and validated by the authors.