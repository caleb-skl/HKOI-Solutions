# A413 — Minimum Cut

Source: https://judge.hkoi.org/task/A413 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a network G = (V, E) with a capacity c(e) for each edge, a source s and a sink t, find a minimum cut of G: a set of edges of minimum total capacity whose removal disconnects s from t. Output the minimum cut capacity and the edges of one minimum cut (any valid minimum cut is accepted).

## Input

The first line contains four integers N, M, s, t (1 ≤ N ≤ 2000, 1 ≤ M ≤ 100000, s ≠ t). Each of the next M lines contains u, v, c: an edge from u to v with capacity c (1 ≤ c ≤ 10^9).

## Output

The first line contains the minimum cut capacity. The second line contains k, the number of edges in the minimum cut. Each of the next k lines contains u, v, c: an edge in the minimum cut (any order).

## Samples

Sample 1 input:
```
4 5 4 3
4 2 30
4 3 20
2 3 20
2 1 30
1 3 30
```
Sample 1 output:
```
50
2
4 2 30
4 3 20
```

Sample 2 input:
```
3 4 1 2
3 1 50
3 2 24
3 2 28
1 3 89
```
Sample 2 output:
```
52
2
3 2 24
3 2 28
```

## Constraints

1 ≤ N ≤ 2000; 1 ≤ M ≤ 100000; 1 ≤ c ≤ 10^9.

## Notes

By the max-flow min-cut theorem, the minimum cut capacity equals the maximum flow. After computing a max flow, the vertices still reachable from s in the residual graph form the source side of a minimum cut, and the cut edges are exactly the original edges leading from that side to the other side (each is saturated). The statement does not say explicitly whether edges are directed; the archived solution treats them as directed, matching the sample outputs, which preserve the input orientation (Sample 2's cut consists of the two parallel 3 → 2 edges).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
