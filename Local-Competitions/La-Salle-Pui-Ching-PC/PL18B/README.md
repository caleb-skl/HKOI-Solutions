# PL18B — Bob the Builder

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL18B). Time limit 2.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

Choose heights H₀, …, H_N (1 ≤ N ≤ 10⁶), non-negative integers with H_N = 0 and each step flat or down by exactly 1. From point i, f_i is the furthest visible point: the largest j such that no intermediate point lies strictly above the segment (i, H_i)–(j, H_j). A point is exciting if its f_i exceeds all earlier f values (point 0 always counts); the exciting index is the number of exciting points. Output the maximum possible exciting index and a design attaining it.

Sample: N = 9 → index 4 (e.g. H = 4 4 3 3 3 2 2 1 1 0).

## Answer

`solution.cpp` (C++17). Since a point (t, H_t) is strictly above the segment from i to j iff the average drop rate over [i, t) is smaller than over [i, j), f_i is exactly the **last position where the average drop rate from i attains its minimum**. In an optimal design the exciting points form a chain of segments with strictly increasing average drop rates r₁ < … < r_k in [0, 1], drops front-loaded within each segment; the visibility conditions then hold with f at each segment start equal to the next segment start. A segment of reduced rate a/b needs length at least b, so the cheapest rates are those with the smallest reduced denominators: denominator d occurs φ(d) times (with both 0 and 1 at d = 1), giving cost sequence 1, 1, 2, 3, 3, 4, 4, 5, 5, 5, 5, … The maximum index is the largest k whose prefix cost S(k) satisfies S(k) ≤ N (S = 1, 2, 4, 7, 10, 14, 18, 23, …). Construction: take the k cheapest rates in increasing order, build each segment with front-loaded drops, and pad the final rate-1 segment with the leftover length (for k = 1 the single rate-0 segment is padded flat).

## Verification

Sample reproduces (index 4; the produced design 5 5 4 4 4 3 3 2 1 0 also has index 4). The claimed maximum equals exhaustive brute force over all drop patterns for every N ≤ 14, and the constructed designs attain exactly the claimed index for all N ≤ 14 and for sampled N up to 1000 (including 20, 30, 50, 100, 200, 500).
