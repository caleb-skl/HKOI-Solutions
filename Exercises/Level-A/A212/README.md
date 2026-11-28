# A212 — Strongly Connected Component

Source: https://judge.hkoi.org/task/A212 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a directed graph with N vertices and M edges, find all strongly connected components (SCCs) of the graph. An SCC is a maximal set of vertices C such that for every pair u, v ∈ C there is a directed path from u to v and a directed path from v to u. This task uses a special judge: the order of the components in the output does not matter.

## Input

The first line contains two integers N and M (2 ≤ N ≤ 2×10^5, 1 ≤ M ≤ 2×10^5). Each of the next M lines contains two integers u_i and v_i, a directed edge from u_i to v_i (u_i ≠ v_i).

## Output

Output K, the number of SCCs, on the first line. For each of the next K lines, output S_i (the size of the component) followed by the S_i vertices of the component in ascending order.

## Samples

Sample 1 input:
```
6 7
1 2
3 1
2 3
2 4
2 5
5 6
6 5
```
Sample 1 output:
```
3
3 1 2 3
1 4
2 5 6
```

Sample 2 input:
```
8 14
1 2
2 3
2 5
2 6
3 4
3 7
4 3
4 8
5 1
5 6
6 7
7 6
8 4
8 7
```
Sample 2 output:
```
3
3 1 2 5
3 3 4 8
2 6 7
```

## Constraints

2 ≤ N ≤ 2×10^5; 1 ≤ M ≤ 2×10^5; 1 ≤ u_i, v_i ≤ N, u_i ≠ v_i.

## Notes

Kosaraju's algorithm with iterative DFS in both passes. Components are printed sorted by their smallest vertex (any order is accepted by the special judge). On some page loads an earlier sample set was shown whose printed components were not actually SCCs of its input graph; the samples above are from the last two consecutive identical loads and check out.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
