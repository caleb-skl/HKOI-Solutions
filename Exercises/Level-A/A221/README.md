# A221 — Centroid Decomposition

Source: https://judge.hkoi.org/task/A221 · Time limit: 2.000 s · Memory limit: 256 MB

## Problem

Given a tree with N vertices and weighted edges (each edge has a positive weight w_i), and an integer K, find the number of paths in the tree whose length (the sum of the weights of the edges on the path) is exactly K. A path is a sequence of distinct vertices; paths are counted once, not once per direction, and single-vertex paths (length 0) do not count since K ≥ 1. The title names the intended technique (centroid decomposition).

## Input

The first line contains two integers N and K (2 ≤ N ≤ 2×10^5, 1 ≤ K ≤ 10^9). Each of the next N − 1 lines contains three integers u_i, v_i, w_i: an edge between u_i and v_i of weight w_i (1 ≤ w_i ≤ 10^4). The input is a valid tree.

## Output

Output a single integer: the number of paths whose length is exactly K.

## Samples

Sample 1 input:
```
6 5
1 2 5
1 3 5
2 4 2
2 5 3
3 6 4
```
Sample 1 output:
```
3
```

Sample 2 input:
```
4 6
1 2 1
1 3 2
1 4 3
```
Sample 2 output:
```
0
```

## Constraints

2 ≤ N ≤ 2×10^5; 1 ≤ K ≤ 10^9; 1 ≤ w_i ≤ 10^4.

## Notes

Centroid decomposition: for each centroid, the paths of length K passing through it join two distances d_1 + d_2 = K from different child subtrees (or the centroid itself, distance 0); a frequency table over the distances of the subtrees processed so far counts them in linear time per centroid. The Sample 1 explanation says "paths with a sum of 10" although K = 5 — a typo on the page; the listed paths all have length 5, matching the sample output. The time limit was 1.000 s on some loads and 2.000 s on the last consecutive identical loads (this README header uses 2.000 s).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
