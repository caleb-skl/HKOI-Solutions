# M1623 Bishop Puzzle

Source: [HKOI Online Judge — M1623](https://judge.hkoi.org/task/M1623) · Standard I/O.

## Problem

On an N × N board (N even, N ≤ 100), place bishops so that exactly K squares are attacked by at least one bishop (a square is attacked iff it shares a diagonal with a bishop; a bishop attacks its own square). Output any such placement, or "No solution".

## Answer

[solution.cpp](solution.cpp). Any nonempty placement attacks at least N squares (one bishop's two diagonals already cover ≥ N squares), so 1 ≤ K < N is impossible — and brute force shows K = 3 is also impossible for N = 2, where the achievable set is exactly {0, 2, 4}. For N ≥ 4 every K ∈ {0} ∪ [N, N²] is achievable using bishops on at most two diagonals d1 = x − y:
- bishops only on d1 = 1, each with an odd d2 = x + y = s: attacked = (N − 1) + Σ (len2(s) − 1) over the chosen s, covering every K in [N, N²/2];
- bishops on d1 ∈ {0, 1}: attacked = (2N − 1) + Σ (len2(s) − 1) over chosen odd and even s, covering every K in [2N, N²];
where len2(s) = N − |s − (N − 1)| is the length of the anti-diagonal s. The needed subset sums are found by DP (sums ≤ N² ≤ 10^4).

Validated exhaustively: for N ∈ {2, 4} against brute-force enumeration of all placements, and for N ∈ {6, 8, 10, 12} for every K (plus spot checks at N = 100) with an independent attacked-square counter (0 mismatches).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
