# A103 — Persistent Segment Tree: Range K-th Min Query

Source: https://judge.hkoi.org/task/A103 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an array a_1, ..., a_N, answer Q queries: each query (l, r, k) asks for the k-th smallest element of the subarray a_l, ..., a_r.

## Input

The first line contains two integers N and Q. The next line contains N integers a_1, ..., a_N. Each of the following Q lines contains three integers l, r, k (1 ≤ l ≤ r ≤ N, 1 ≤ k ≤ r − l + 1).

## Output

For each query, output the answer on a separate line.

## Samples

Sample 1 input:
```
6 3
1 4 5 2 6 3
1 4 3
2 4 1
4 5 1
```
Sample 1 output:
```
4
2
2
```

Sample 2 input:
```
6 6
3 3 4 1 5 2
1 2 1
3 5 2
2 3 1
1 3 1
2 6 2
3 4 1
```
Sample 2 output:
```
3
4
3
3
2
1
```

## Constraints

1 ≤ N, Q ≤ 10^5; 1 ≤ a_i ≤ 10^9.

## Subtasks

Subtask 1 (20 points): N, Q ≤ 10^2. Subtask 2 (20 points): N, Q ≤ 10^3. Subtask 3 (60 points): N, Q ≤ 10^5.

## Notes

One persistent segment tree version per prefix: version i counts the values of a_1..a_i by rank, so the multiset of a_l..a_r is version r minus version l−1, and a simultaneous walk down both versions finds the k-th smallest in O(log N). (The Input section says "the following N lines" for the queries — there are Q of them. The title says "K-th Min"; the query is the k-th smallest.)

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
