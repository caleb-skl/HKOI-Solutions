# M2531 Fuzzy Sorting

Source: [HKOI Online Judge — M2531](https://judge.hkoi.org/task/M2531) · Time limit: 2.000 s · Memory limit: 256 MB · C++20 only (function task)

## Problem

Fuzzy sort inserts the elements of A into a result array B one at a time, in order. For each A_i, find the smallest j with B_j ≥ A_i − D_i and insert A_i immediately before it; if there is no such element, append A_i at the end. (The result is not necessarily sorted; the tolerances D_i allow the flexibility.) Implement the procedure

```cpp
int[] fuzzysort(int N, int[] A, int[] D)
```

which is called exactly once per test case and returns the final array B. The sample grader reads N, then the A line, then the D line, and prints the returned array.

(The page also served a plain input/output variant of the same algorithm — same samples, N ≤ 2×10^5 — on its first loads; it is not archived separately since the procedure and answers are identical.)

## Samples

Grader input:
```
4
4 5 2 7
0 1 0 0
```
Output:
```
2 5 4 7
```
(Insert 4 → [4]; 5 − 1 = 4, first element ≥ 4 is 4 → [5, 4]; 2 − 0 = 2, first ≥ 2 is 5 → [2, 5, 4]; 7: nothing ≥ 7 → [2, 5, 4, 7].)

Grader input:
```
3
3 2 1
0 0 0
```
Output:
```
1 2 3
```

Grader input:
```
10
3 1 4 1 5 9 2 6 5 3
0 0 2 3 4 1 2 3 4 1
```
Output:
```
3 5 2 6 5 1 1 4 3 9
```

## Constraints

1 ≤ N ≤ 5×10^5; 0 ≤ A_i, D_i ≤ 10^9. Subtasks: (1) 9 pts, all D_i = 0; (2) 15 pts, N ≤ 3000; (3) 29 pts, N ≤ 1.5×10^5; (4) 28 pts, A_i distinct, A_i + 1 and A_i + 2 never both present, D_i ≤ 1; (5) 19 pts, no additional constraints.

## Answer

[solution.cpp](solution.cpp) — B is maintained in an implicit treap (keyed by position, storing subtree maxima): the first position whose value reaches the threshold A_i − D_i is found by walking the tree, and the insertion is a split/merge — O(log N) per element. A `#ifdef LOCAL_TEST` main reproduces the sample grader. Verified on all samples from both page variants and against a direct simulation of the printed pseudo-code on random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
