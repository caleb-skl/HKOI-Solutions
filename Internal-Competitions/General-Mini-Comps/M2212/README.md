# M2212 Sort, Not Swap

Source: [HKOI Online Judge — M2212](https://judge.hkoi.org/task/M2212) · Function task (C++20 only): implement `answer(N, A)`, which must sort the grader's copy of the array using only the grader-provided operations below. No stdin/stdout or `exit()` is allowed. Time limit 1.000 s, memory 256 MB.

## Problem

The array A holds N distinct integers (1 ≤ A[i] ≤ 10⁹, N ≤ 10⁵). Two operations are provided:

- `not_swap(i, j)`: swap A[i] and A[j] (i ≠ j, 0-based). The number of calls is counted as S.
- `shift(i, j, k)`: A[i]→A[j], A[j]→A[k], A[k]→A[i] (i, j, k distinct). The number of calls is counted as T.

The goal is to sort the array into ascending order while minimising S. Scoring: subtask 1 (10 points, N ≤ 100) gives 100% iff max{S, T} ≤ N². Subtask 2 (90 points, N ≤ 10⁵) gives 100% iff S is minimised **and** T ≤ N/2; 70% iff S is minimised and T ≤ N; 10% iff max{S, T} ≤ N. Invalid indices or an unsorted result score 0.

## Sample

For N = 4, A = {4, 1, 2, 3}: `shift(0, 3, 2)` gives {2, 1, 3, 4}, then `not_swap(0, 1)` gives {1, 2, 3, 4}. Here S = 1 is minimal and T = 1 ≤ 2, scoring 100%.

## Answer

[solution.cpp](solution.cpp) — A `shift` is a 3-cycle, hence an even permutation, while `not_swap` is a transposition, hence odd. Writing μ(i) for the sorted position of the element currently at i, the 3-cycles generate exactly the alternating group, so the minimum possible S is 0 when μ is even and 1 when μ is odd — and μ is odd iff it has an odd number of even-length cycles. The construction attains this bound and keeps T ≤ N/2:

- An odd cycle (c₀ → c₁ → … → c_{L−1} → c₀) is resolved by shift(c₀, c₁, c₂), shift(c₀, c₃, c₄), … — each shift fixes two more entries — using (L−1)/2 shifts.
- If μ is odd, the single `not_swap` is spent inside one even cycle: not_swap(c₀, c₁) fixes c₁ and leaves an odd cycle (c₀ → c₂ → … → c₀), resolved with (L−2)/2 shifts. (A lone 2-cycle is sorted by the swap alone.)
- The remaining even cycles are handled in pairs: shift(a₀, a₁, b₀) fixes a₁ and merges the two cycles into one odd cycle (a₀ → b₁ → … → b₀ → a₂ → … → a₀), resolved as above — (L₁+L₂)/2 shifts per pair.

Summing over all cycles, T = (Σ over odd cycles of (L−1) + Σ over even cycles of L)/2 − (1 if a swap was used) ≤ N/2, so the solution scores **100% on both subtasks**: S is always minimal (0 or 1 by parity) and T ≤ N/2 (subtask 1's N² bound is then automatic). Runs in O(N log N) time and O(N) memory.

Testing: against a mock grader that validates every index and applies the operations to its own array — the statement scenario ends sorted with S = 1, T = 1; exhaustive verification over **all** permutations for N ≤ 7 (5,913 cases) plus 3,000 random permutations at N ≤ 500 and 2,000 random permutations at N = 10⁵: in every case the array ends sorted, S equals the parity minimum, and 2T ≤ N (the bound is tight — 2T = N occurs for permutations whose cycles are all even with S = 0).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
