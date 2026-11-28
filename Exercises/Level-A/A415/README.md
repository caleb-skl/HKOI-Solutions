# A415 — Minimum Cut: Project Selection

Source: https://judge.hkoi.org/task/A415 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Bob has n projects and m machines. Doing project i earns revenue R_i > 0 but requires buying every machine in its dependency set S_i; machine j costs C_j > 0. Machines may also be bought without doing any project. Choose the projects to do (and hence the machines to buy) to maximise profit = (revenues of projects done) − (costs of machines bought). Output any optimal choice.

## Input

The first line contains two integers n and m (1 ≤ n, m ≤ 2000). Each of the next n lines contains R_i, k_i, then the k_i distinct machine indices project i depends on (1 ≤ R_i ≤ 10^6, 0 ≤ k_i ≤ m). Each of the next m lines contains one integer C_j (1 ≤ C_j ≤ 10^6).

## Output

The first line contains the maximum profit. The second line contains p and q: the number of projects done and machines bought. The third line lists the projects done, the fourth the machines bought (any order; lines are empty when the count is 0). Any valid optimal solution is accepted.

## Samples

Sample 1 input:
```
3 4
10 2 1 2
20 3 2 3 4
3 2 3 4
5
15
4
7
```
Sample 1 output:
```
6
2 3
1 2
1 2 3
```

Sample 2 input:
```
3 4
10 2 1 2
20 3 2 3 4
3 2 3 4
5
100
4
7
```
Sample 2 output:
```
0
0 0


```

## Constraints

1 ≤ n, m ≤ 2000; 1 ≤ R_i, C_j ≤ 10^6; 0 ≤ k_i ≤ m.

## Notes

Project selection is a maximum weight closure problem (see A414): projects are positive-weight vertices, machines negative-weight vertices, and each dependency is an infinite-capacity arc. The optimal set of projects and machines is read off the source side of the minimum cut; buying a machine that no chosen project needs never helps, so the closure's machine set is exactly the union of the chosen projects' dependencies.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
