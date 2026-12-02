# M1212 Reunion

Source: [HKOI Online Judge — M1212](https://judge.hkoi.org/task/M1212) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

There are K people, N towns and M one-way bus lines; a person may take zero or more, but not more than B, buses. Input order: the first line is **K N M B**; the second line lists the K towns where the people are; each of the next M lines A B is a one-way bus line from A to B. A town is a reunion town if every person can reach it within B buses. **Output all reunion towns in ascending order, separated by a space** (not a count). (N, M ≤ 100,000, K ≤ N.)

Sample input:

```
3 5 5 2
1 4 5
1 2
2 3
3 5
4 3
5 3
```

Sample output: `3`. From town 1 one can reach {1, 2, 3} within 2 buses, from town 4 {4, 3, 5}, from town 5 {5, 3}; the only common town is 3.

## Answer

[solution.cpp](solution.cpp). BFS from each distinct starting town on the directed graph, limited to depth B, using a per-source visited stamp; a town qualifies iff every source's BFS reached it. Validated against an independent set-based Python reference on 300 random small directed graphs (0 mismatches); the sample reproduces.

Note: an early research pass over this page misread the input order as N M K B and the output as a count of towns; a digit-by-digit re-read of the statement and sample established the version above, which is the one consistent with the sample.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
