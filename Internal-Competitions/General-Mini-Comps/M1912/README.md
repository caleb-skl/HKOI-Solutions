# M1912 Visiting Museums

Source: [HKOI Online Judge — M1912](https://judge.hkoi.org/task/M1912) · Standard I/O task (no language restriction). Time limit 1.000 s, memory 256 MB.

## Problem

You have M dollars to spend visiting museums. There are N museums; museum i charges an entrance fee c_i and is rated by a_i and b_i. You visit each museum at most once, in some order of your choosing. If museum i is the x-th museum you visit, its interesting value is a_i − (x − 1) × b_i. The total fee of the museums you visit must not exceed M (this budget rule is implied by the story and confirmed by the samples). Maximise the total interesting value.

Input: N M; then N lines, the i-th containing a_i, b_i and c_i. Output: on the first line V_max and K — the maximum total interesting value and the number of museums visited; on the second line the K museum indices in visiting order. Any optimal sequence is accepted.

Constraints: 1 ≤ N, M ≤ 500; 1 ≤ a_i ≤ 10^9; 0 ≤ b_i ≤ 10^9; 0 ≤ c_i ≤ M.

## Sample

Input:
```
2 2
10 1 1
1 10 1
```
Output:
```
10 1
1
```
(Visiting museum 1 alone gives 10. Visiting museum 2 then museum 1 gives 1 + (10 − 1) = 10 as well, so `10 2` / `2 1` is also accepted.)

Input:
```
4 1
10 1 0
9 1 0
20 15 1
40 50 1
```
Output:
```
56 3
4 2 1
```
(Order 4, 2, 1 costs 1 + 0 + 0 = 1 ≤ M and gives 40 + (9 − 1) + (10 − 2) = 56.)

## Answer

[solution.cpp](solution.cpp) — For a fixed set of museums, Σa_i is constant, so only the penalty Σ (x − 1)·b_{π(x)} depends on the order. Swapping two adjacent museums p (position x) and q (position x + 1) changes the total by b_p − b_q, so an optimal order sorts b descending. Therefore sort all museums by b descending once; every subset's optimal visiting order is its relative order in this sequence. Ties are safe: swapping two adjacent museums with equal b changes the total by 0, so any tie order yields the same value for every subset.

Then a 0/1 knapsack DP over the sorted sequence: dp[j][cost] is the maximum total contribution of a selection of j museums with total fee exactly cost, where taking museum i as the (j + 1)-th selected adds a_i − j·b_i (it sits at position j + 1, and exactly the previously selected museums precede it). The answer is the maximum dp[j][cost] over j ≥ 1 and cost ≤ M; it is always attained, since a single first visit contributes a_i ≥ 1 and every c_i ≤ M. The visiting sequence is reconstructed from a take-decision bitset over (item, j, cost) — 500 × 501 × 501 bits ≈ 16 MB.

Complexity: O(N²·M) ≈ 1.25 × 10^8 transitions, well under a second in practice (a random N = M = 500 instance solves in ~0.1 s). All values fit in int64.

Testing: all four official samples reproduce the expected V_max with sequences re-validated from the input (fee ≤ M, recomputed value = V_max); 400 randomised small cases (N ≤ 8, including all-c_i = 0, all-b_i equal, all-b_i = 0, and large-b_i styles) match a brute force over all subsets × permutations exactly; directed edge cases (N = 1, a high-b museum that must go first or be dropped) check out.

## Variant note

The task page served two variants during research on 29 Nov 2026. Variant B above was live last and is the one implemented. Variant A, seen only in the first loads of the session, is a different travel-time version: revisits are allowed (the j-th visit to museum i gains ⌊A_i / j⌋), travel between museums costs a matrix D_{i,j}, the journey starts at a given museum s with a time budget T, and N ≤ 10^5. As served it was incomplete — a bridge paragraph could not be re-verified, its subtask 4 references an undefined P_i, and the samples displayed on its page match variant B's input format rather than A's — so it is recorded here but not implemented.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
