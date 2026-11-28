# B212 — Dijkstra

Source: https://judge.hkoi.org/task/B212 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a weighted graph of N nodes and M edges with positive weights, find the shortest path distance from node 1 to all nodes. The page calls the graph directed, but both samples are only consistent with the edges being traversable in both directions (see the Notes), and the archived program treats them as undirected.

## Input

The first line contains two integers N and M. Each of the next M lines contains three integers u_i, v_i, w_i: an edge between u_i and v_i with weight w_i (written as a directed edge on the page; see the Notes). The graph has no self loops or repeated edges.

## Output

Output a single line containing N integers d_i separated by a space: the shortest path distance from node 1 to node i, or -1 if node i is unreachable from node 1.

## Samples

Sample 1 input:
```
3 3
2 1 8
2 3 3
3 1 4
```
Sample 1 output:
```
0 7 4
```

Sample 2 input:
```
5 4
2 4 9
4 5 7
2 5 4
1 5 2
```
Sample 2 output:
```
0 6 -1 9 2
```

## Constraints

2 ≤ N ≤ 10^5; 1 ≤ M ≤ 2 × 10^5; 1 ≤ w_i ≤ 10^4.

## Notes

**The samples override the statement's "directed" wording.** In Sample 1 the only edges are 2 → 1, 2 → 3 and 3 → 1, so a directed search from node 1 reaches nothing and would output `0 -1 -1`; the expected `0 7 4` is exactly the undirected result (1–3 = 4, then 3–2 = 3 more). Sample 2 confirms it: directed from node 1 only node 5 (distance 2) is reachable, but the expected output has node 2 at 6 (= 2 + 4 via 5) and node 4 at 9 (= 2 + 7 via 5). The archived program therefore adds each edge in both directions. Two slips on the page: the Input line says "three integers N, M" but only two are given, and the Description's second example sentence says "node 2" where its own path (1 → 3, distance 4) is the path to node 3.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
