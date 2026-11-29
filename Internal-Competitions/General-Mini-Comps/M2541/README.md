# M2541 Time Travelling

Source: [HKOI Online Judge — M2541](https://judge.hkoi.org/task/M2541) · Time limit: 2.000 s · Memory limit: 512 MB · File I/O: travel.in / travel.out

## Problem

There are N islands (nodes) numbered 1..N, initially with no roads. Q commands are executed in order; command i is `op_i t_i u_i v_i` and creates version i of the map as a fresh copy of version t_i's map, modified as follows:

- op 1: add the road (u_i, v_i) (guaranteed absent in version t_i);
- op 2: remove the road (u_i, v_i) (guaranteed present in version t_i);
- op 3: ask whether u_i and v_i are connected in version t_i's map (the copy is still created, unchanged).

For each type-3 command, in order, output 1 if connected, else 0.

(The page's first loads showed a 1.000 s / 256 MB variant with differently worded additional properties — A: type-1 commands have t_i = i−1, B: type-3 commands have t_i = i−1, C: type-1 commands have u_i = i, v_i = i+1 — and u_i ≠ v_i instead of u_i < v_i. The version above, seen on later loads, defines A: t_i = i−1 for all commands; B: there are no type-2 commands; C: a removed road is the most recently added road still present in version t_i. Samples are identical in both variants.)

## Input

First line: N Q. Then Q lines, each with op_i t_i u_i v_i.

## Output

One line per type-3 command: 1 or 0.

## Samples

Input:
```
5 9
1 0 1 2
1 1 2 3
1 1 1 4
3 2 1 3
3 3 1 3
2 2 1 2
3 6 1 3
1 3 4 5
3 8 1 5
```
Output:
```
1
0
0
1
```
(Command 4 asks on version 2, whose roads are {(1,2), (2,3)}: connected. Command 5 asks on version 3, whose roads are {(1,2), (1,4)}: not connected. Command 7 asks on version 6, whose only road is (2,3). Command 9 asks on version 8 with roads {(1,2), (1,4), (4,5)}: connected via 1—4—5.)

Input:
```
5 8
1 0 1 2
1 1 3 4
3 2 1 2
3 3 1 4
1 4 2 3
3 5 1 4
1 6 4 5
3 7 1 5
```
Output:
```
1
0
1
1
```

Input:
```
4 7
1 0 1 2
1 1 2 3
3 2 1 3
1 3 3 4
2 4 2 3
3 5 1 3
3 6 1 4
```
Output:
```
1
0
0
```

## Constraints

2 ≤ N ≤ 2×10^5; 1 ≤ Q ≤ 2×10^5; 1 ≤ op_i ≤ 3; 0 ≤ t_i < i; 1 ≤ u_i < v_i ≤ N. Subtask groups by additional properties: cases 1–2: N, Q ≤ 2000, none; 3–4: A and B; 5–7: A and C; 8–12: A; 13–16: B; 17–20: none.

## Answer

[solution.py](solution.py) — The versions form a tree (version i hangs under t_i). A road added at version a is present exactly in the part of a's subtree cut out by the subtrees of the versions that remove it, with re-additions starting fresh regions; each presence region is a subtree minus a few nested subtrees, which decomposes into O(depth) nodes of a segment tree over the version tree's Euler tour. A DFS over that segment tree with a rollback DSU applies each road precisely on its region, and queries are answered at the leaves. (The program reads travel.in/travel.out, falling back to stdin/stdout.) Verified on all three samples and against a naive per-version simulation on random command sequences.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
