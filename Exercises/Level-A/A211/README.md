# A211 — Articulation Point

Source: https://judge.hkoi.org/task/A211 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a connected undirected graph with N vertices and M edges, a vertex is called an articulation point if removing it (and all edges incident to it) increases the number of connected components in the graph. Find all articulation points in the graph.

## Input

The first line contains two integers N and M (2 ≤ N ≤ 2×10^5, 1 ≤ M ≤ 2×10^5). Each of the next M lines contains two integers u_i and v_i, an undirected edge between u_i and v_i (u_i ≠ v_i). The graph is connected.

## Output

Output the total number of articulation points on the first line. If there are articulation points, output them in ascending order on the second line, separated by spaces. If there are none, output only the first line (no extra empty line).

## Samples

Sample 1 input:
```
5 5
1 2
1 3
2 3
2 4
2 5
```
Sample 1 output:
```
1
2
```

Sample 2 input:
```
12 16
1 3
1 5
1 6
1 9
2 4
2 6
2 8
3 5
3 6
3 7
3 8
4 10
5 7
9 11
9 12
11 12
```
Sample 2 output:
```
4
1 2 4 9
```

## Constraints

2 ≤ N ≤ 2×10^5; 1 ≤ M ≤ 2×10^5; 1 ≤ u_i, v_i ≤ N, u_i ≠ v_i; the graph is connected.

## Notes

Standard lowlink criteria: a DFS root is an articulation point iff it has more than one DFS child; any other vertex v is one iff it has a child c with low[c] ≥ disc[v]. Computed with an iterative DFS. On some page loads the no-articulation-point rule instead asked for an empty second line; the version archived here (no second line when the count is 0) is the one from the last two consecutive identical loads.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
