# A411 — Maximum Flow: Disjoint Paths

Source: https://judge.hkoi.org/task/A411 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A directed graph has N junctions and M directed roads; there is no direct road from junction 1 to junction N. Find (1) the maximum number of pairwise edge-disjoint directed paths from junction 1 to junction N, and (2) the maximum number of pairwise vertex-disjoint such paths (junctions 1 and N may be shared).

## Input

The first line contains two integers N and M (2 ≤ N ≤ 200, 1 ≤ M ≤ 5000). Each of the next M lines contains U_i, V_i: a directed road from U_i to V_i ((U_i, V_i) ≠ (1, N)). Multiple roads between the same pair are permitted.

## Output

Output two integers on one line: the maximum number of edge-disjoint paths, then the maximum number of vertex-disjoint paths, from 1 to N.

## Samples

Sample 1 input:
```
6 9
1 2
1 3
2 4
3 4
4 5
4 6
2 5
3 6
5 6
```
Sample 1 output:
```
2 2
```

Sample 2 input:
```
7 8
1 2
1 3
2 4
3 4
4 5
4 6
5 7
6 7
```
Sample 2 output:
```
2 1
```

Sample 3 input:
```
4 4
1 2
3 1
1 3
2 3
```
Sample 3 output:
```
0 0
```

## Constraints

2 ≤ N ≤ 200; 1 ≤ M ≤ 5000; (U_i, V_i) ≠ (1, N); multiple edges permitted.

## Notes

Both questions are max-flow computations (Menger's theorem): unit capacities on the roads for edge-disjoint paths; for vertex-disjoint paths each intermediate junction is split into an in/out pair joined by a capacity-1 edge, with junctions 1 and N left unsplittable (infinite capacity).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
