# M2124 Division Assignment

Source: [HKOI Online Judge — M2124](https://judge.hkoi.org/task/M2124) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

Given an array A of N integers, process Q operations in order:

- Type 1, with a parameter K: replace every A_i by ⌊A_i / K⌋.
- Type 2: increase every A_i by 1.

After each operation, output the sum of the array.

Input: N Q; then A_1..A_N; then Q lines, each either `1 K` or `2`. Output: Q lines, the sum after each operation.

Constraints: 1 ≤ N, Q ≤ 10^5; 1 ≤ A_i, K_i ≤ 10^9.

## Note on versions

The judge page rotates between two entirely different problems under this task ID and title. This solution implements the **array-operations** version above — the live version when the statement was researched (2026-11-29), confirmed again on first load in a fresh session the same day. The other version is an actual division-assignment problem (students with strengths P_i; K divisions with bounds [L_j, R_j]; assign every student to a division, each division non-empty, maximising the sum over divisions of strongest − weakest, or −1 if impossible). Its sample as served was internally inconsistent (the numbers do not match its own explanation), so it is documented here but deliberately not implemented.

## Sample

Input:
```
4 2
5 6 10 11
1 5
2
```
Output:
```
6
10
```
(After the division by 5 the array is [1, 1, 2, 2]; after the increment it is [2, 2, 3, 3].)

## Answer

[solution.cpp](solution.cpp) — The array is kept compressed as a sorted list of (base value, count) pairs with distinct values, plus one global offset `add`; an element's actual value is base + add, and the running sum is maintained throughout.

- Type 2 is O(1): `add += 1`, `sum += N`.
- Type 1 with K = 1 is the identity and is skipped.
- Type 1 with K ≥ 2 rebuilds the list in a single linear pass: ⌊(base + add) / K⌋ is non-decreasing in base, so equal images are adjacent and merge on the fly; the offset is folded in and reset to 0, and the sum is recomputed. The pass costs O(D), where D is the number of distinct values.

Amortisation. Let S = max A − min A be the spread. Type 2 leaves S unchanged; type 1 with K ≥ 2 sends S to at most S/K + 1 ≤ S/2 + 1, so S never grows and at least halves (up to the +1) at every real division. The distinct values are integers in an interval of length S, so D ≤ min(N, S + 1), and a division costs O(min(N, S + 1)). While S > N there can be at most about log2(Amax / N) ≈ 14 such divisions (S starts below 10^9 + Q), each costing O(N); once S ≤ N the division costs form a geometric series summing to O(N), with an O(1) tail per division once S is constant-sized. Total work is therefore O(N log N + Q + N log(Amax / N)) — the divisions together process O(N log(Amax / N)) entries, not O(N) per division.

Testing: the sample matches exactly. 2500 randomised small cases (N ≤ 30, Q ≤ 200, values and K ≤ 50 mixed with huge K, K = 1 divisions and injected long runs of type 2) match a naive per-element simulation on every output line, as do medium pattern checks at N = Q = 3000 (consecutive values under the division/block pattern; random values up to 10^9 under K = 2-heavy and mixed-K streams). Full-size stress runs (N = Q = 10^5) on this VM: consecutive values 1..10^5 with 10^4 divisions by 2 interleaved with +1 blocks — 0.023 s; strictly alternating division/+1 — 0.023 s; random values with random K — 0.033 s; random values with ~5×10^4 divisions by 2 (the worst case above: D stays near N until the spread falls below N) — 0.044 s, and an instrumented build counts 1,489,996 entries processed by all divisions together (≈ 15N, matching the bound); an all-equal array — 0.031 s, with its full output verified against an independent scalar simulation.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
