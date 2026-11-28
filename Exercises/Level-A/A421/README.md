# A421 — Min. Vertex Cover & Max. Independent Set

Source: https://judge.hkoi.org/task/A421 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a bipartite graph G with vertex set L ∪ R, where L = {1, ..., N} and R = {N + 1, ..., N + M} (numbered jointly), find a minimum vertex cover C of G and a maximum independent set S of G. Any valid pair is accepted.

## Input

The first line contains three integers N, M, K (1 ≤ N, M ≤ 5000, 1 ≤ K ≤ 300000). Each of the next K lines contains u and v: an edge between u ∈ L (1 ≤ u ≤ N) and v ∈ R (N + 1 ≤ v ≤ N + M). Duplicate edges may occur.

## Output

The first line contains |C|; the second line lists the vertices of C. The third line contains |S|; the fourth line lists the vertices of S (lines are empty when the size is 0).

## Samples

Sample 1 input:
```
4 2 5
1 5
2 5
2 6
3 6
1 5
```
Sample 1 output:
```
2
5 6
4
1 2 3 4
```

Sample 2 input:
```
3 3 3
1 5
2 5
3 6
```
Sample 2 output:
```
2
3 5
4
1 2 4 6
```

## Constraints

1 ≤ N, M ≤ 5000; 1 ≤ K ≤ 300000.

## Notes

By König's theorem the minimum vertex cover has the same size as a maximum matching; the cover is recovered from the alternating-path reachable set Z from the unmatched left vertices: C = (L ∖ Z) ∪ (R ∩ Z). The complement of any minimum vertex cover is a maximum independent set, and |C| + |S| = N + M (the page does not state this relationship, but both samples satisfy it). The archived cover need not match the sample's — any valid pair is accepted.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
