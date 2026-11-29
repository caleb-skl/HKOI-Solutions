
# M2621 Fan-Out Tree

Source: [HKOI Online Judge — M2621](https://judge.hkoi.org/task/M2621) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A Fan-Out Tree with N layers is determined by C1, …, C(N−1): there is a single root at layer 1, and every node at layer i has exactly Ci children. A node is named by the sequence of child numbers on the path from the root: the root is [1], and the i-th child of [S1, …, Sk] is [S1, …, Sk, i]. K extra undirected edges between existing nodes are then added. Given two nodes X and Y, find the shortest-path distance (fewest edges) between them in the modified tree. The tree itself is far too large to build; only the nodes appearing in the input are named.

## Input

The first line contains N and K. The second line contains C1, …, C(N−1) (empty when N = 1). Each of the next K lines gives one added edge by its two endpoint descriptions. The last line gives X and Y. A node description is an integer l followed by l integers S1, …, Sl; every named node satisfies 1 ≤ l ≤ N, S1 = 1 and 1 ≤ Sj ≤ C(j−1).

## Output

One integer: the minimum distance between X and Y.

## Samples

Input:
```
3 0
3 2
3 1 1 2 2 1 3
```
Output:
```
3
```

Input:
```
3 1
3 2
3 1 1 2 3 1 3 1
3 1 1 2 2 1 3
```
Output:
```
2
```

## Constraints

1 ≤ N ≤ 10^5; 0 ≤ K ≤ 10^5; 1 ≤ Ci ≤ 10^5; the sum of the index lengths of all nodes appearing in the input is at most 2×10^5.

Subtasks: (1) 23 pts, K = 0 and the whole tree has total index length at most 1000; (2) 18 pts, every Ci = 1 and the whole tree has total index length at most 2×10^5; (3) 33 pts, the input nodes have total index length at most 1000; (4) 26 pts, no additional constraints.

## Answer

[solution.py](solution.py) — Only prefixes of the named nodes can lie on a shortest path: a tree segment between two named nodes passes through their lowest common ancestor, which is a prefix of both. Building the trie of all prefixes of all named nodes (at most 2×10^5 nodes), adding the K extra edges, and running BFS from X gives the exact distance. Verified on both samples and against BFS on the explicitly built tree for 120 random small instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
