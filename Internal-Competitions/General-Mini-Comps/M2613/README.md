
# M2613 Hidden Grid

Source: [HKOI Online Judge — M2613](https://judge.hkoi.org/task/M2613) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A hidden N×M integer grid A is given indirectly through B, where Bij is the sum of all entries of A that lie in neither row i nor column j: Bij = Σ over x≠i, y≠j of Axy. Recover A; a unique solution is guaranteed.

## Input

The first line contains N and M. Each of the next N lines contains M integers Bij.

## Output

N lines, each with M integers: the recovered grid A.

## Samples

Input:
```
2 3
11 10 9
5 4 3
```
Output:
```
1 2 3
4 5 6
```

Input:
```
3 5
9 -19 -2 0 -8
28 12 25 35 24
11 -7 7 3 10
```
Output:
```
6 9 4 2 0
-11 4 -5 1 -4
-3 10 2 -6 7
```

## Constraints

N, M ≥ 2; N×M ≤ 10^6; −10^9 ≤ Bij ≤ 10^9.

Subtasks: (1) 8 pts, N = M = 2; (2) 14 pts, N = 2, M = 3; (3) 24 pts, N = 2, M ≤ 100; (4) 11 pts, N = 2; (5) 15 pts, N = 3; (6) 28 pts, no additional constraints.

## Answer

[solution.py](solution.py) — Writing T for the total of A, Ri for row sums and Cj for column sums, Bij = T − Ri − Cj + Aij. Summing all of B gives T = (Σ Bij) / ((N−1)(M−1)); summing row i of B gives Ri = T − (row sum)/(M−1), and symmetrically for Cj; then Aij = Bij − T + Ri + Cj. All divisions are exact. Verified on both samples and on 200 random grids (recovering A from a computed B).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
