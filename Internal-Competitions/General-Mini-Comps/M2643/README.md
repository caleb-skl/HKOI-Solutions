# M2643 Positive or Negative

Source: [HKOI Online Judge — M2643](https://judge.hkoi.org/task/M2643) · Time limit: 3.000 s · Memory limit: 1024 MB

## Problem

A tree has N stations and N−1 tracks; track i joins Ui and Vi and has comfort Ci = Xi × 2^{Yi}. For a query (Ai, Bi), let R1, …, RL be the tracks on the path from Ai to Bi, in order. The satisfaction of the query is Σ_{j=1..L} 2^j × C_{R_j} (the page's formula is printed with weights 2^{j−1}; the worked examples use 2, 4, 8, …, and the factor of 2 does not affect the sign). Output `+` if the satisfaction is positive, `−` if negative, and `0` if zero.

Input is read from the file `posneg.in` and output written to `posneg.out`. The first line of the file is the test-case number K (0 for the sample; it does not affect the answers), the second line is T, the number of test cases in the file.

## Input

For each test case: a line N Q; then N−1 lines Ui Vi Xi Yi; then Q lines Ai Bi.

## Output

One line per query, in order: `+`, `−` or `0`.

## Samples

Input (posneg.in):
```
0
1
7 6
1 2 0 7
1 3 -9 0
4 2 22 1
2 5 5 2
3 6 1 1
7 3 -1 0
3 4
4 7
5 3
6 7
7 4
7 1
```
Output (posneg.out):
```
+
0
-
0
+
-
```

(The page's worked examples confirm the weighting: query (3, 4) gives 2×(−9) + 4×0 + 8×44 = 334 > 0, and query (4, 7) gives exactly 0.)

## Constraints

1 ≤ T ≤ 5; 1 ≤ N, Q ≤ 10^5 with ΣN and ΣQ over the file each ≤ 10^5; −10^9 ≤ Xi ≤ 10^9; 0 ≤ Yi ≤ 10^9. The 25 numbered cases vary the bounds on ΣN, ΣQ, |Xi| and Y, with extra properties on some: A — in that case, distinguishing zero from non-zero earns full marks even if `+` and `−` are swapped; B — all queries start at station 1; C — the queries are (i, i+1) along a path.

## Answer

[solution.py](solution.py) — The satisfaction of a query is a sum of terms Xi · 2^{Yi + j + 1}, one per path edge, with astronomically large exponents, so it is never materialised. The solution walks the path (binary-lifting LCA), combines terms with equal exponents, and folds them from the largest exponent down with an exact big-integer accumulator, stopping early once the remaining tail — bounded by the total absolute coefficient sum (< 2^64) — cannot change the sign. The program reads `posneg.in` / writes `posneg.out` when the file is present and falls back to stdin/stdout otherwise. Verified on the sample and against direct big-integer evaluation on 120 random small trees (960 queries, including exact-zero cases and huge exponent gaps). The per-query path walk is linear in the path length, so this reference implementation is suited to the smaller and medium cases rather than the largest ones.

Note: this task's page was also observed serving a completely different problem under the same title (an array sign-equalisation task whose query definition could not be reconciled with its own samples). The version archived here is the one the page served consistently on repeated loads.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
