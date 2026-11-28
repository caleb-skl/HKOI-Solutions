# I1513 — Teams

Source: https://judge.hkoi.org/task/I1513 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are N students. Student i has a minimum team size A_i and a maximum team size B_i: the student can be in a team of size s only if A_i ≤ s ≤ B_i. Answer Q queries. Each query gives M team sizes K_1 … K_M; decide whether the students can be partitioned into teams of exactly those sizes (each size used once, every student in exactly one team). If the sizes do not sum to N the answer is immediately 0.

## Input

The first line contains N. The next N lines each contain A_i and B_i for one student. The next line contains Q. Each of the next Q lines starts with M followed by the M team sizes K_1 … K_M.

## Output

For each query, output 1 if the partition is possible and 0 otherwise, each on its own line.

## Samples

Sample input:
```
4
2 4
1 2
2 3
2 3
2
2 1 3
2 1 1
```
Sample output:
```
1
0
```

## Constraints

(1) 14 pts: N ≤ 50, Q ≤ 50. (2) 13 pts: N ≤ 100, Q ≤ 100, sum of M over all queries ≤ 100,000. (3) 15 pts: as (2), and 1 ≤ A_i ≤ B_i ≤ 2. (4) 18 pts: N ≤ 500, Q ≤ 500, sum of M ≤ 500,000. (5) 20 pts: N ≤ 2,500, Q ≤ 2,500, sum of M ≤ 2,500,000. (6) 20 pts: N ≤ 100,000, Q ≤ 100,000, sum of M ≤ 100,000.

## Notes

The archived program answers each query greedily: sort the team sizes increasingly; sweep them while maintaining a pool (min-heap by B_i) of students whose A_i has been reached; if a pooled student has B_i < s when a team of size s is to be filled, the query is impossible; otherwise fill the team with the s pooled students of smallest B_i. This was verified against brute-force bipartite matching on random small instances. Two page quirks: subtask 1 phrases its limit in terms of "calls to can(M, K)", a function that does not exist in this stdin/stdout version (leftover from the original function-call version of the task), and the statement's worked example uses a different set of students (A = 1, 2, 2, 2; B = 2, 3, 3, 4) from the sample input, though both give the same answers. The page's footer: "Copyright © IOI 2015 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Copyright IOI 2015 organizer. Licensed under the Creative Commons Attribution 3.0 Unported licence (as stated on the judge).
