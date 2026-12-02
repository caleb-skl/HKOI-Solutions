# M1321 Going from u to v or from v to u?

Source: [HKOI Online Judge — M1321](https://judge.hkoi.org/task/M1321) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB.

## Problem

A cave has N rooms and one-way corridors. It has the required property if for every pair of rooms x, y, one can travel from x to y or from y to x along the corridors. Given T test cases (each with N rooms and M corridors u → v), answer "Yes" or "No" per case. (N ≤ 10000, M ≤ 100000; no bound on T is stated.)

Sample input:

```
1
3 3
1 2
2 3
3 1
```

Sample output:

```
Yes
```

## Answer

[solution.cpp](solution.cpp). The property says exactly that reachability in the graph is a total preorder. Contracting strongly connected components gives a DAG, and reachability there is a total order iff the DAG has a unique topological ordering, which holds iff Kahn's algorithm always has exactly one zero-indegree component available. SCCs are found with iterative Kosaraju. Validated against Floyd–Warshall all-pairs reachability on 300 random small digraphs (0 mismatches). Sample: the 3-cycle is strongly connected → Yes.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
