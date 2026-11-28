# A313 — DP Optimization: Divide and Conquer

Source: https://judge.hkoi.org/task/A313 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N people in a queue. They must be split, in order, into K non-empty contiguous groups. For every pair of people i, j there is an unfamiliarity value u_{ij} = u_{ji} (u_{ii} = 0); a group's unfamiliarity is the sum of u_{ij} over all unordered pairs inside it. Minimise the total unfamiliarity over all ways of forming the K groups.

## Input

The first line contains two integers N and K (1 ≤ N ≤ 1000, 1 ≤ K ≤ min(N, 800)). Each of the following N lines contains N integers: the matrix u (0 ≤ u_{ij} ≤ 9, symmetric, zero diagonal).

## Output

Output an integer, the minimal possible total unfamiliarity.

## Samples

Sample 1 input:
```
5 2
0 0 1 1 1
0 0 1 1 1
1 1 0 0 0
1 1 0 0 0
1 1 0 0 0
```
Sample 1 output:
```
0
```

Sample 2 input:
```
8 3
0 1 1 1 1 1 1 1
1 0 1 1 1 1 1 1
1 1 0 1 1 1 1 1
1 1 1 0 1 1 1 1
1 1 1 1 0 1 1 1
1 1 1 1 1 0 1 1
1 1 1 1 1 1 0 1
1 1 1 1 1 1 1 1
```
Sample 2 output:
```
7
```

Sample 3 input:
```
3 2
0 2 0
2 0 3
0 3 0
```
Sample 3 output:
```
2
```

## Constraints

1 ≤ N ≤ 1000; 1 ≤ K ≤ min(N, 800); 0 ≤ u_{ij} ≤ 9.

## Notes

Divide-and-conquer DP optimisation: the interval cost satisfies the quadrangle inequality, so the optimal last cut point is monotone in the right end, and each DP layer costs O(N log N) (effectively O(N) cut evaluations). The interval costs are precomputed for all O(N²) intervals in O(N²) total. (The solution was cross-checked against the plain O(K·N²) DP on random instances.) Edge case K = 1 is handled by the initial layer; K = N gives 0 since every group is a singleton.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
