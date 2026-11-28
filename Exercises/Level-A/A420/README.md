# A420 — Maximum Bipartite Matching

Source: https://judge.hkoi.org/task/A420 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a bipartite graph G with vertex set L ∪ R, where L = {1, ..., N} and R = {1, ..., M} are numbered separately, and edge set E, find the size of a maximum matching of G.

## Input

The first line contains three integers N, M, K (1 ≤ N, M ≤ 5000, 1 ≤ K ≤ 300000): the number of vertices in L, the number in R, and the number of edges. Each of the next K lines contains u and v: an edge between u ∈ L and v ∈ R. (Duplicate edges may occur, as Sample 2 shows; they do not affect the answer.)

## Output

Output a single integer, the size of a maximum matching.

## Samples

Sample 1 input:
```
4 4 6
1 1
1 2
2 1
2 3
3 2
4 4
```
Sample 1 output:
```
4
```

Sample 2 input:
```
4 2 7
3 1
1 2
3 2
1 1
4 2
4 1
1 1
```
Sample 2 output:
```
2
```

## Constraints

1 ≤ N, M ≤ 5000; 1 ≤ K ≤ 300000.

## Notes

Hopcroft–Karp: repeated phases of BFS layering plus DFS augmentations give O(E·√V). Duplicate edges (Sample 2 lists 1 1 twice) are harmless.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
