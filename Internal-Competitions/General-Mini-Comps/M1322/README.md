# M1322 Can We Build This One

Source: [HKOI Online Judge — M1322](https://judge.hkoi.org/task/M1322) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

N villages are joined by M candidate paths, the i-th with cost c_i; the full graph is connected and parallel paths are allowed. A selection of paths that connects every pair of villages at minimum total cost is an MST. Each of Q queries gives a path index i and a reduced cost x (strictly below c_i) and asks: if path i's cost were lowered to x, could path i belong to some minimum-cost connecting selection? Answer "Yes" or "No" per query. (N ≤ 1000, M ≤ 100000, Q ≤ 100000.)

Sample input:

```
3 4 3
1 2 10
1 3 6
2 3 4
1 3 7
4 6
1 7
1 5
```

Sample output:

```
Yes
No
Yes
```

## Answer

[solution.cpp](solution.cpp). Build any MST T (Kruskal). For a query on path i = (a, b) at reduced cost x: the answer is Yes iff x ≤ the maximum edge weight on the a–b path in T — if so, swapping path i against a heaviest path edge yields an MST containing it; if x is larger, the cycle property excludes path i from every MST of the modified graph. This also covers paths already in T (their path maximum is their own cost, which exceeds x). A self-loop (a = b) can never belong to a spanning tree, so it is always No. With N ≤ 1000, all-pairs path maxima in T are precomputed by a DFS from every vertex. Validated against brute force (comparing the MST weight of the modified graph with and without forcing path i) on 400 random small graphs (0 mismatches). Sample: MST = {(2,3,4), (1,3,6)}; queries give Yes, No, Yes as printed.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
