# A210 — Bridge

Source: https://judge.hkoi.org/task/A210 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a connected undirected graph with N vertices and M edges, an edge is called a bridge if removing it increases the number of connected components in the graph. Find all bridges in the graph.

## Input

The first line contains two integers N and M (2 ≤ N ≤ 2×10^5, 1 ≤ M ≤ 2×10^5). Each of the next M lines contains two integers u_i and v_i, an undirected edge between u_i and v_i (u_i ≠ v_i). The graph is connected. Edges are indexed from 1 in input order.

## Output

Output the total number of bridges on the first line. If there are bridges, output their indices in ascending order on the second line, separated by spaces. If there are no bridges, output only the first line (no extra empty line).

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
2
4 5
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
3
4 5 12
```

## Constraints

2 ≤ N ≤ 2×10^5; 1 ≤ M ≤ 2×10^5; 1 ≤ u_i, v_i ≤ N, u_i ≠ v_i; the graph is connected.

## Notes

Tarjan's lowlink criterion, computed with an iterative DFS (N, M up to 2×10^5 make recursion unsafe). Edges are tracked by id, so parallel edges are handled correctly (a parallel edge is a back edge, not a bridge). On some page loads the no-bridge rule instead asked for an empty second line; the version archived here (no second line when the count is 0) is the one from the last two consecutive identical loads.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
