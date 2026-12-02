# M24A1 Balance

Source: Internal Competitions / Special Topics — M24A1 Balance (CEOI 2023). Standard input/output, no language restriction, 2.000 s / 1024 MB.

## Problem

There are `N` cores, each with `S` submissions in a fixed order; `S` is a power of two. Submission `j` of core `i` is a task `a[i][j]` (1 ≤ task ≤ `T`). Reorder the submissions within each core (equivalently, assign each submission a distinct minute `0..S−1` per core) so that for every task `t`, the numbers of submissions of `t` assigned to each minute differ by at most one across the `S` minutes (minutes with zero submissions of `t` count towards the minimum). A valid assignment is guaranteed to exist. Constraints: `1 ≤ N, S, T ≤ 100000`, `N·S ≤ 500000`.

Sample 1: `N=3, S=2, T=3`, rows `(1 2) (2 3) (2 3)` — one valid answer is `(2 1) (3 2) (2 3)`. Sample 2: `N=3, S=4, T=3`, rows `(2 3 2 2) (2 3 3 2) (2 2 3 2)` — one valid answer is `(2 2 2 3) (3 2 3 2) (2 3 2 2)`.

## Answer

Equitable edge colouring of the bipartite multigraph cores × tasks by recursive halving (`solution.cpp`):

- One halving step splits a set of submissions into two groups so that every core and every task keeps ⌊d/2⌋ or ⌈d/2⌉ of its `d` submissions in each group: add dummy edges to make all degrees even (odd-degree cores are paired with a dummy task vertex, odd-degree tasks with a dummy core vertex, plus one dummy–dummy edge when the odd counts are odd), take an Euler circuit of each component of the augmented bipartite graph, orient it consistently, and let one group be the edges oriented from the core side to the task side. Along an Euler circuit the edges at every vertex alternate in/out, so each vertex keeps ⌊·⌋ or ⌈·⌉ of half its augmented degree on each side.
- Recurse on both halves with the two halves of the minute range. After `log2(S)` levels, each core holds every minute exactly once, and each task's per-minute counts are ⌊C_t/S⌋ or ⌈C_t/S⌉, hence differ by at most one.

Verified locally: both samples produce valid outputs (checked, not string-matched — the judge uses a special judge), 300 random instances (`N ≤ 8`, `S ∈ {2,4,8,16}`, `T ≤ 8`) all valid, and a near-maximal stress case (`N·S = 499,712`) valid.

File: `solution.cpp` (C++20).
