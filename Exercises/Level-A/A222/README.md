# A222 — Heavy-light Decomposition

Source: https://judge.hkoi.org/task/A222 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a tree with N vertices, each edge initially has value 0. Process Q operations: type 1 (u, v, x) — add x to the values of all edges on the path from u to v; type 2 (u, v) — output the sum of the values of all edges on the path from u to v. The title names the intended technique (heavy-light decomposition).

## Input

The first line contains two integers N and Q (1 ≤ N, Q ≤ 2×10^5). The next N − 1 lines each contain two integers u_i, v_i, an edge of the tree. Each of the next Q lines starts with a type: `1 u v x` (−10^4 ≤ x ≤ 10^4) or `2 u v`, with u ≠ v.

## Output

For each type 2 operation, output the path sum on a separate line.

## Samples

Sample 1 input:
```
6 5
1 2
1 3
2 4
2 5
3 6
1 2 5 3
2 4 5
1 4 6 -2
2 4 5
2 1 6
```
Sample 1 output:
```
3
1
-4
```

Sample 2 input:
```
5 4
1 2
2 3
2 4
1 5
1 2 1 10
2 3 4
1 3 5 2
2 4 5
```
Sample 2 output:
```
0
14
```

## Constraints

1 ≤ N, Q ≤ 2×10^5; u_i ≠ v_i; −10^4 ≤ x_i ≤ 10^4 (an earlier page version allowed |x_i| up to 10^9).

## Notes

Heavy-light decomposition: each node's position in the base array stands for the edge to its parent, so a tree path becomes O(log N) contiguous segments (the LCA's own position is always excluded), maintained by a Fenwick pair supporting range add / range sum. The page's Sample 1 explanation mis-describes the first operation (it speaks of the path 2 → 1 → 3, while the operation `1 2 5 3` adds 3 to the single edge (2, 5)); the sample input and output themselves are fully consistent with the operations as specified — query 4–5 = 0 + 3 = 3, then −2 + 3 = 1, and 1–6 = −2 + −2 = −4.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
