# M26CD Dual Duel

Source: [HKOI Online Judge — M26CD](https://judge.hkoi.org/task/M26CD) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

On an N×N grid (2 ≤ N ≤ 50) you start at (0,0). Two bosses hide on distinct cells, neither at (0,0). Output one fixed sequence of at most 5000 moves (R/L/U/D, clamped at the walls) that lands on both bosses no matter where they are. Landing on a boss defeats it and instantly teleports you back to (0,0) — even if it was already defeated — so the sequence must work under every pattern of mid-sequence resets.

Sample: N = 2 → `URRU` (any valid string is accepted).

## Answer

[solution.cpp](solution.cpp). Block argument: call a block *resetting* if every suffix of it, executed from (0,0), ends at (0,0) — guaranteed when the block ends with the universal reset tail L^(N−1) D^(N−1) or D^(N−1) L^(N−1). A resetting block leaves the walker at (0,0) at its boundary regardless of teleports, and inside it the first run follows the block's own trajectory, defeating whichever boss comes first in the block's first-visit order. So blocks whose first-visit orders are mutual reverses defeat every pair between them.

- **Even N:** W = C + reverse(C), where C is a Hamiltonian cycle ending with the reset tail (serpentine over columns 1..N−1 × rows 0..N−2, then the top row right-to-left, then column 0 down). Every cell is visited once, so reverse(C) has exactly the reversed order. |W| = 2N² (5000 at N = 50).
- **Odd N:** no Hamiltonian cycle exists, so W = C′ + rev(C′) + P + rev(P): C′ is the even construction on the (N−1)×(N−1) subgrid at the origin (covers pairs inside the subgrid; it never leaves it) and P is the full grid's perimeter cycle (covers every pair touching the last row/column; it never enters the interior). |W| = 2(N−1)² + 8(N−1) ≤ 4992.

Validated by exhaustive simulation over all boss placements for N ≤ 8 and random placements at N = 12, 20, 49, 50. (Naive ideas fail here: plain snake concatenations and row/column probe families all have placements they miss — typically a boss at (0,1) shielding the cells behind it — which is what the block argument is designed to defeat.)

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
