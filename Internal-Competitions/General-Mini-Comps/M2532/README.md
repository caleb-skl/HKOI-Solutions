# M2532 Coprime Cycle

Source: [HKOI Online Judge — M2532](https://judge.hkoi.org/task/M2532) · Output-only task

## Problem

You are given N integers A_0 … A_{N−1} arranged in a cycle. The cycle is elegant if gcd(A_i, A_j) = 1 for every pair of distinct indices at cyclic distance at most K (the shorter way round). You may only increase entries: produce A′ with A_i ≤ A′_i ≤ 2×10^18 that is elegant, using as few operations T = Σ (A′_i − A_i) as possible. This is an output-only task: ten fixed test cases are downloaded from the judge and one output file per case is submitted (coprime1.out … coprime10.out, or a zip of them, at most 2^24 bytes).

Scoring per case (each worth 10 points): 0% if the format is wrong, any bound is violated, or A′ is not elegant. Otherwise 100% if T ≤ T_10 (a per-case target the page guarantees is achievable), else (10 + 60F³ + 30F²⁰)% with F = T_10 / T.

(The page also served a variant with different rules on its first loads — entries may move up or down toward given targets E_i, adjacent entries coprime and equal primes at circular distance at least K, scored 100/(1 + Σ|A_i − E_i|) per case with weights 5, 5, 10, 10, 10, 10, 10, 10, 15, 15; it is not archived beyond this note. The ten cases' N, K, value bounds and targets are the same in both variants.)

## Test cases

| Case | N | K | Values ≤ | T_10 |
|---|---|---|---|---|
| 1 | 100000 | 1 | 10^4 | 50000 |
| 2 | 1000 | 1 | 10^18 | 283 |
| 3 | 10000 | 1 | 10^9 | 11835 |
| 4 | 100000 | 1 | 10^18 | 134020 |
| 5 | 1000 | 5 | 10^18 | 1050 |
| 6 | 100000 | 5 | 10^9 | 270000 |
| 7 | 100000 | 5 | 10^18 | 305300 |
| 8 | 100000 | 10 | 10^18 | 594200 |
| 9 | 100000 | 10 | 10^18 | 46000 |
| 10 | 100000 | 10 | 10^18 | 25000 |

General bounds: 1 ≤ N ≤ 10^5, 1 ≤ K ≤ 10^5, 1 ≤ A_i ≤ 10^18.

## Samples

Input:
```
5 1
6 10 15 12 20
```
Output:
```
7 11 15 13 20
```
(3 operations; adjacent gcds are all 1.)

Input (as printed; the second line shows fifteen 2's although N = 12):
```
12 5
2 2 2 2 2 2 2 2 2 2 2 2
```
One possible output:
```
2 3 5 7 11 13 4 9 25 49 121 169
```
(402 operations; the same prime only reappears every 6 positions.)

Input:
```
4 1
1 2 3 4
```
The array is already elegant, so 0 operations suffice (the page's sample output deliberately wastes operations on huge primes instead).

## Answer

[solution.py](solution.py) — A solver program: it reads one case (N K, then the array) and prints an elegant A′. Greedy left to right, each entry is raised to the smallest value coprime to all already-fixed entries within distance K — only gcd tests are needed, never factoring — and a repair pass fixes wrap-around conflicts the same way; a raised entry is coprime to all its current neighbours and later raises avoid it in turn, so the repair terminates quickly. On the samples it uses 3 operations for sample 1 (matching the page) and 58 for sample 2 (the page's example uses 402). It is a heuristic: it always produces a valid elegant array, but not a proven minimum T.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
