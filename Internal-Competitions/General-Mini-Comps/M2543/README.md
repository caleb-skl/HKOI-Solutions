# M2543 Bar Chart

Source: [HKOI Online Judge — M2543](https://judge.hkoi.org/task/M2543) · Time limit: 1.000 s · Memory limit: 512 MB (256 MB on the first loads) · File I/O: barchart.in / barchart.out

## Problem

A bar chart has N side-by-side vertical bars of width 1; bar i has height H_i. Place squares inside the chart to maximise the total area, subject to:

1. Each square's bottom edge rests on the bottom line of the bar chart (no stacking, no floating).
2. Each square lies entirely within the chart: a square of side s spanning s adjacent bars needs every spanned bar to have height at least s.
3. Squares do not overlap (touching is allowed).

Side lengths may repeat — there is no distinctness rule. (Squares are taken with integer side lengths aligned to bar edges, as in the statement's figures; a non-integer or shifted placement can always be moved to one at least as good.)

## Input

First line: N. Second line: H_1 … H_N.

## Output

One integer: the maximum total area.

## Samples

Input:
```
6
1 2 5 3 4 3
```
Output:
```
14
```
(The statement's own worked example: squares of sides 1, 2 and 3 — the 1×1 in bar 1, the 2×2 spanning bars 2–3, the 3×3 spanning bars 4–6 — for 1 + 4 + 9 = 14.)

## Constraints

1 ≤ N ≤ 10^6; 1 ≤ H_i ≤ N. Additional property A (some cases): every H_i is a perfect square. Subtask groups: case 1: N ≤ 10, H_i ≤ 2, A; cases 2–3: N ≤ 10, H_i ≤ 2; case 4: N ≤ 1 (as printed), A; cases 5–6: N ≤ 500; case 7: N ≤ 1000, H_i ≤ 100, A; cases 8–10: N ≤ 1000, H_i ≤ 100; cases 11–16: N ≤ 10^5, A; cases 17–18: N ≤ 10^5; cases 19–25: N up to 3×10^5, 4×10^5, 5×10^5, 6×10^5, 8×10^5, 10^6, 10^6 respectively.

## Answer

[solution.cpp](solution.cpp) — dp[i] = max(dp[i−1], max over valid s of dp[i−s] + s²), where s is valid when the minimum height over the last s bars is at least s. Validity is monotone in s (a valid length's every shorter length is valid), so only the largest valid length S_i matters and the inner maximum becomes a range maximum of dp[j] + (i−j)² over j ∈ [i−S_i, i−1] — a maximum of lines (slope −2j, intercept dp[j] + j²) at x = i, maintained in a fanout-8 segment tree of monotone convex hull trick deques. S_i is read off the monotone stack of suffix minima by binary search. (The program reads barchart.in/barchart.out, falling back to stdin/stdout.) Verified on the sample and against the plain O(N²) DP on random small charts.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
