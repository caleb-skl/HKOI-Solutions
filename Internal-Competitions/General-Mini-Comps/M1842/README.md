# M1842 Another RMQ

Source: [HKOI Online Judge — M1842](https://judge.hkoi.org/task/M1842) · Standard I/O, 1.000 s, 256 MB.

## Problem

Given an array A of N integers and Q queries [l, r], output the median of A[l..r], where the median of a k-element multiset is its ⌊(k+1)/2⌋-th smallest element. (N, Q ≤ 2×10^5, A_i ≤ 10^9.)

## Sample

```
7 4
1 10 666 5 4 3 2
1 7 / 4 7 / 2 4 / 3 3
-> 4 / 3 / 10 / 666
```

## Answer

[solution.cpp](solution.cpp) — Persistent segment tree (chairman tree) over coordinate-compressed values: root[i] holds the multiset A[1..i], and the k-th smallest in the difference of two roots answers each query in O(log N) with k = ⌊(len+1)/2⌋. Verified against the sample and a naive sorting reference on 200 random instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
