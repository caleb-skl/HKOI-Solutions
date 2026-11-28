# A201 — Binary Lifting

Source: https://judge.hkoi.org/task/A201 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a tree of N nodes rooted at node 1, answer Q queries (u, k): find the k-th ancestor of node u (its 1-st ancestor is its parent, its 2-nd ancestor its parent's parent, and so on). If u has no k-th ancestor, output −1.

## Input

The first line contains two integers N and Q. The following N − 1 lines each contain two integers u_i, v_i, an edge of the tree. Each of the following Q lines contains two integers u, k (1 ≤ u ≤ N, 1 ≤ k ≤ N). The graph is a valid tree.

## Output

For each query, output the k-th ancestor of u on a separate line, or −1 if it does not exist.

## Samples

Sample 1 input:
```
6 4
1 2
2 3
1 4
3 5
3 6
5 1
5 2
4 2
3 2
```
Sample 1 output:
```
3
2
-1
1
```

Sample 2 input:
```
8 4
1 2
2 3
2 4
4 5
4 6
3 7
7 8
8 4
3 3
6 2
5 1
```
Sample 2 output:
```
1
-1
2
4
```

## Constraints

1 ≤ N, Q ≤ 10^5.

## Subtasks

Subtask 1 (20 points): N ≤ 10^2. Subtask 2 (20 points): N ≤ 10^3. Subtask 3 (60 points): N, Q ≤ 10^5.

## Notes

Binary lifting: up[j][v] is the 2^j-th ancestor of v, built from the BFS parent table; each query lifts u by the set bits of k. (The Sample 1 explanation says node 4 has no 3-rd ancestor for the query (4, 2) — its 2-nd ancestor does not exist either, since depth(4) = 1; the output −1 is correct regardless.)

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
