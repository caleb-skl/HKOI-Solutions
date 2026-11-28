# A301 — Tree DP

Source: https://judge.hkoi.org/task/A301 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a tree with N vertices rooted at vertex 1, vertex i having value V_i, choose a subset of vertices such that if a vertex is selected, none of its children can be selected. Determine the maximum possible total value of the chosen vertices.

## Input

The first line contains an integer N (2 ≤ N ≤ 2×10^5). The second line contains N integers V_1, ..., V_N (1 ≤ V_i ≤ 10^9). Each of the next N − 1 lines contains two integers u_i and v_i, an edge of the tree.

## Output

Output a single integer: the maximum total value.

## Samples

Sample 1 input:
```
5
3 2 1 10 1
1 2
1 3
2 4
2 5
```
Sample 1 output:
```
14
```

Sample 2 input:
```
4
2 1 1 2
1 3
2 3
4 2
```
Sample 2 output:
```
4
```

Sample 3 input:
```
7
5 20 30 1 1 100 100
1 2
1 3
2 4
2 5
3 6
3 7
```
Sample 3 output:
```
220
```

## Constraints

2 ≤ N ≤ 2×10^5; 1 ≤ V_i ≤ 10^9.

## Notes

A maximum-weight independent set on the tree, computed bottom-up: take[v] = V_v + Σ skip[child]; skip[v] = Σ max(take[child], skip[child]). The rule as stated (a selected vertex excludes its children) is equivalent to excluding its parent as well, since the condition is applied at every vertex.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
