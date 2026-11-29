# M2514 Gerrymandering II

Source: [HKOI Online Judge — M2514](https://judge.hkoi.org/task/M2514) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

N houses form a tree. House i supports Alice if A_i = 1, else opposes her. Partition the houses into districts — non-empty connected sets covering every house — where Alice wins a district of x houses if at least ⌈x/2⌉ of them support her. The score of a partition is the total number of houses that lie in districts Alice wins. Output the maximum possible score and a partition achieving it.

Note: the page's prose summary of the goal is easy to misread as maximising the number of winning districts; the samples pin the objective down as the number of houses in winning districts. In sample 1 the displayed partition wins only 2 districts but covers 4 houses, matching the first output line 4; in sample 3 the displayed partition likewise wins 2 districts covering 8 houses, matching 8 (a partition into singletons would win 4 districts but cover only 4 houses).

## Input

First line: N. Second line: A_1 … A_N. Then N − 1 lines U_i V_i.

## Output

First line: the maximum score. Second line: the number of districts D. Then D lines: the district's size followed by its house numbers.

## Samples

Input:
```
5
1 0 0 1 0
1 2
1 3
3 4
3 5
```
Output:
```
4
3
2 1 2
2 3 4
1 5
```

Input:
```
4
1 1 0 1
1 2
2 3
3 4
```
Output:
```
4
1
4 1 2 3 4
```

Input:
```
10
0 1 0 1 1 0 0 0 1 0
1 2
1 3
1 4
2 5
2 6
2 7
3 8
3 9
3 10
```
Output:
```
8
4
4 1 3 4 9
4 2 5 6 7
1 8
1 10
```

## Constraints

1 ≤ N ≤ 10^5; A_i ∈ {0, 1}. Subtasks: (1) 11 pts, N ≤ 5000, star at house 1; (2) 23 pts, every house within distance 2 of house 1; (3) 17 pts, the tree is a chain; (4) 27 pts, N ≤ 5000; (5) 22 pts, no additional constraints.

## Answer

[solution.py](solution.py) — Root the tree and DP over the balance b = (#supporters − #opponents) of the one district that contains u and may still grow upward. For each balance keep two values: G[b] = best (houses covered by finished winning districts in the subtree + size of the open district), and H[b] = best houses covered by finished winning districts alone. A child is either cut (its district closes: it contributes G or H of its best balance depending on sign) or merged (balances add). Closing the root's district with the better of G[b] (b ≥ 0) and H[b] (b < 0) gives the optimum; the partition is reconstructed from the stored tables. The DP is quadratic in the worst case, so this reference implementation suits the small and medium subtasks. Verified on all three samples and against exhaustive edge-cut enumeration on 150 random trees (optimum and partition validity checked).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
