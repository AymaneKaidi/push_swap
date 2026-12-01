*This project has been created as part of the 42 curriculum by akaidi, ybouhadm.*

# push_swap

## Description

**push_swap** is an algorithmic sorting project from the 42 curriculum focused on data manipulation under strict operation constraints and asymptotic complexity analysis.

Given a list of unique signed integers loaded onto **Stack A** (with **Stack B** initially empty), the program computes and outputs the shortest sequence of restricted stack instructions (`sa`, `sb`, `ss`, `pa`, `pb`, `ra`, `rb`, `rr`, `rra`, `rrb`, `rrr`) required to sort Stack A in ascending order.

Beyond generating valid instruction streams, this implementation measures initial input disorder prior to sorting, embeds four distinct complexity-class strategies selectable at runtime (`--simple`, `--medium`, `--complex`, `--adaptive`), provides detailed diagnostic telemetry via `--bench` on `stderr`, and includes a bonus **`checker`** executable to validate arbitrary instruction sequences.

---

## Group Contributions

This project was developed collaboratively by two learners:

* **`akaidi`**:
  * Core stack architecture (`t_node`, `t_stack` with `top`/`bottom` $O(1)$ tail access), coordinate compression (`index_stack`), and inversion-based disorder metric (`compute_disorder`).
  * Implementation of the 11 stack operations (`ops_*.c`), sorting engines (`sort_simple.c`, `sort_medium.c`, `sort_complex.c`), and adaptive strategy dispatcher.
  * Benchmark telemetry (`bench.c`), build system (`Makefile`), and bonus `checker` (`checker_bonus.c`, `checker_utils_bonus.c`).
* **`ybouhadm`**:
  * Input validation, strict overflow/duplicate detection (`ft_atol_strict`), and CLI strategy/flag parsing (`parse.c`, `parse_flags.c`).
  * Edge-case testing, memory-leak verification, Norminette compliance audits, and complexity benchmarking across disorder regimes.

---

## Instructions

### Compilation

The project compiles with `cc` using `-Wall -Wextra -Werror` and includes a bundled `libft` library.

```bash
# Build mandatory push_swap binary
make

# Build bonus checker binary
make bonus

# Remove object files
make clean

# Remove object files and binaries
make fclean

# Full rebuild
make re
```

### Execution

```bash
# Default execution (--adaptive)
./push_swap 4 67 3 87 23

# Force a specific complexity strategy
./push_swap --simple 5 4 3 2 1
./push_swap --medium 4 67 3 87 23
./push_swap --complex 4 67 3 87 23

# Run with benchmark metrics (printed to stderr)
ARG=$(shuf -i 0-9999 -n 500 | tr '\n' ' ')
./push_swap --bench $ARG 2> bench.txt | ./checker $ARG
cat bench.txt

# Bonus checker standalone usage
./push_swap 3 2 1 0 | ./checker 3 2 1 0
```

---

## Algorithm & Complexity Justification

### 1. Data Representation & Coordinate Compression
* **Stack Structure:** Both stacks are implemented as singly linked lists augmented with `top`, `bottom`, and `size` metadata. Maintaining a direct `bottom` pointer allows `ra`, `rb`, `rra`, and `rrb` to execute in **$O(1)$** pointer rewirings rather than $O(n)$ list traversals.
* **Coordinate Compression (`index_stack`):** Before sorting, every input integer is mapped to its zero-based rank in $[0, n - 1]$. This eliminates sign-bit complications for negative numbers in bitwise operations and normalizes range calculations across arbitrary integer distributions.

### 2. Disorder Metric (`compute_disorder`)
Before any stack operation is executed, initial disorder $D \in [0, 1]$ is computed over all $\binom{n}{2} = \frac{n(n-1)}{2}$ index pairs:

$$D = \frac{\text{mistakes}}{\text{total\_pairs}}, \quad \text{mistakes} = \#\{(i<j) : a[i] > a[j]\}, \quad \text{total\_pairs} = \frac{n(n-1)}{2}$$

* $D = 0.0$ indicates an already sorted stack (0 moves emitted).
* $D = 1.0$ indicates a strictly descending stack.

### 3. Implemented Strategies (Push_swap Operation Model)

Within the `push_swap` cost model, time complexity measures the **total number of stack operations emitted**, while auxiliary space measures additional heap memory allocated during sorting (beyond the $O(n)$ input nodes).

| Strategy | Technique | Operation Time Complexity | Auxiliary Space |
| :--- | :--- | :---: | :---: |
| **`--simple`** | Min-Extraction Selection + Optimal 3-Sort | $O(n^2)$ | $O(1)$ |
| **`--medium`** | Two-Ended Sliding-Window (Butterfly) Chunk Sort | $O(n\sqrt{n})$ | $O(1)$ |
| **`--complex`** | Binary Least Significant Digit (LSD) Radix Sort | $O(n \log n)$ | $O(1)$ |
| **`--adaptive`** | Disorder-Driven Hybrid Dispatcher | Regime-dependent | $O(1)$ |

#### Simple Strategy (`sort_simple.c`) — $O(n^2)$
* **Mechanism:** Repeatedly locates the current minimum rank in Stack A, rotates it to `a.top` via the shortest direction (`ra` if $\text{pos} \le \lfloor \text{size}/2 \rfloor$, otherwise `rra`), and pushes it to Stack B (`pb`) until 3 elements remain. The final 3 elements are sorted in-place in at most 2 operations (`sort_three`), and Stack B is drained back onto Stack A (`pa`).
* **Upper Bound:** Extracting $n - 3$ minimums requires at most $\lfloor n/2 \rfloor$ rotations each, yielding at most $\frac{n^2}{4} + 2n \in O(n^2)$ operations and $O(1)$ extra space.

#### Medium Strategy (`sort_medium.c`) — $O(n\sqrt{n})$
* **Mechanism:** Uses a sliding window of width $w = \lfloor 1.5\sqrt{n} \rfloor$ (`ft_isqrt(n) * 3 / 2`) with a moving threshold $i$:
  1. **Phase 1 (`A -> B`):** Elements with $\text{index} \le i$ are pushed to B and rotated to the bottom (`pb` + `rb`), while elements with $i < \text{index} \le i + w$ stay at the top (`pb`). Both branches increment $i$. Elements outside the window are skipped via `ra`. This constructs a pre-grouped hourglass distribution in Stack B.
  2. **Phase 2 (`B -> A`):** Repeatedly locates the maximum rank in B (guaranteed to lie within $O(\sqrt{n})$ positions of either `b.top` or `b.bottom`), brings it to `b.top` via shortest-path `rb` or `rrb`, and pushes it to A (`pa`).
* **Upper Bound:** Both Phase 1 skips and Phase 2 extractions require $O(\sqrt{n})$ rotations per element across $n$ elements, giving an upper bound of $O(n\sqrt{n})$ operations and $O(1)$ extra space. Empirically, the $1.5\sqrt{n}$ constant balances Phase 1 rotations against Phase 2 extractions, achieving ~540–650 operations for $n = 100$ (avg ≈ 580) and ~4,900–5,200 for $n = 500$ (avg ≈ 5,050).

#### Complex Strategy (`sort_complex.c`) — $O(n \log n)$
* **Mechanism:** Binary LSD Radix Sort operating on compressed indices $0 \dots n-1$. It computes $b_{\max} = \lceil \log_2 n \rceil$ bit positions and iterates from the least significant bit ($\text{bit} = 0$) to the most significant bit ($\text{bit} = b_{\max} - 1$). On each pass, all $n$ elements in A are inspected: if `(index >> bit) & 1 == 0`, the node is pushed to B (`pb`); otherwise it stays in A (`ra`). Stack B is then drained back onto A (`pa`), preserving relative stability from prior passes.
* **Upper Bound:** Each bit pass performs at most $2n$ operations ($n$ checks + at most $n$ returns). Across $\lceil \log_2 n \rceil$ passes, the strict upper bound is $2n\lceil \log_2 n \rceil \in O(n \log n)$ operations (~1,084 moves for $n = 100$ and ~6,784 moves for $n = 500$) with $O(1)$ extra space.

### 4. Adaptive Regime Design & Threshold Rationale (`--adaptive`)

When `--adaptive` (or no strategy flag) is used, `push_swap` dispatches based on the measured disorder $D$:

1. **Low Disorder ($D < 0.2$) $\rightarrow$ `sort_simple` ($O(n^2)$):**
   * *Rationale:* When fewer than 20% of pairs are inverted, most elements are already near their target positions. Avoids the full $n$-element chunk/bit partitioning overhead of Medium and Complex engines.
2. **Medium Disorder ($0.2 \le D < 0.5$) $\rightarrow$ `sort_medium` ($O(n\sqrt{n})$):**
   * *Rationale:* Moderately disordered inputs incur significant overhead under quadratic selection, whereas Butterfly Chunk Sort resolves partial order in fewer operations than full bit-by-bit Radix passes.
3. **High Disorder ($D \ge 0.5$) $\rightarrow$ `sort_complex` ($O(n \log n)$):**
   * *Rationale:* Heavily randomized or reverse-biased inputs benefit from the deterministic $2n\lceil \log_2 n \rceil$ guarantee of Binary LSD Radix Sort, scaling cleanly without degradation.

#### Measured data behind the thresholds

Operation counts measured with `--bench` (random inputs: 20 runs each; partially sorted inputs: a sorted list with $k$ random swaps).

| Input | $D$ | `--simple` | `--medium` | `--complex` | Adaptive picks |
| :--- | :---: | :---: | :---: | :---: | :--- |
| $n=100$, random | ≈ 50% | 1330–1562 | 538–645 | 1084 | medium or complex (boundary) |
| $n=500$, random | ≈ 50% | 30149–33400 | 4928–5177 | 6784 | medium or complex (boundary) |
| $n=100$, $k=10$ | 11.8% | 441 | — | — | simple |
| $n=100$, $k=40$ | 31.8% | — | 496 | — | medium |
| $n=500$, $k=10$ | 3.0% | 3018 | — | — | simple |

Radix sort costs a fixed $2n\lceil\log_2 n\rceil$ regardless of input order, so it is predictable but never exploits partial order; the selection-based simple sort is cheap only when few elements need to move. The thresholds $0.2$ and $0.5$ are the regime boundaries given by the subject; the measurements above are what we used to decide which engine fits each regime.

---

## Resources

### Classic References
* Donald E. Knuth, *The Art of Computer Programming, Volume 3: Sorting and Searching* — Asymptotic complexity, inversion metrics, and radix sorting foundations.
* Cormen, Leiserson, Rivest, Stein (CLRS), *Introduction to Algorithms* — Analysis of selection sort, radix sort stability, and asymptotic bounds.
* 42 `push_swap` Subject Specification (Version 1.2).
* Peer learning.

### AI Usage Disclosure
In accordance with Chapter III of the subject, AI assistance was used transparently as a learning and verification aid:
* **Conceptual Exploration & Complexity Verification:** Used to compare asymptotic operation bounds across stack-adapted algorithms (Butterfly Chunk Sort vs. Binary LSD Radix Sort) and verify Big-O upper-bound derivations.
* **Interactive Visualization & Test Design:** Used to build standalone HTML/JS visualizers for stepping through pointer movements and bitwise partitions, as well as designing edge-case shell test suites for `--bench` and the bonus `checker` (`stdin` pipe handling, malformed tokens, and duplicate/overflow checks).
.