# M2552 The Last Puzzle

Source: [HKOI Online Judge — M2552](https://judge.hkoi.org/task/M2552) · Time limit: 1.000 s · Memory limit: 256 MB · C++20 only (function task; file taiji.cpp, header taiji.h, template zip provided; edited from the game "Taiji")

## Problem

An M×M board is a staircase if whenever a cell is lit (1), the cells to its right and below it (if any) are also lit; such a board is uniquely described by the array m of row lengths (m_i = number of 1s in row i, so 0 ≤ m_0 ≤ … ≤ m_{M−1} ≤ M, the 1s being right-aligned). You are given a grand artifact A (N×N) once, then Q queries, each with a small artifact B (K×K, K < N). For each query, decide whether B appears as a submatrix of A: whether there are strictly increasing rows r_0 < … < r_{K−1} and columns c_0 < … < c_{K−1} with A[r_i][c_j] = B[i][j] for all i, j. Interface:

```cpp
void init(int N, int[] A);          // called once; A_i = row length of row i
bool query(int K, int[] B);         // called Q times
void report_answer(int[] r, int[] c); // grader-provided callback
```

If B appears, query must call report_answer exactly once with valid sequences and return true; otherwise it returns false without calling it. Multiple correct answers may exist.

Worked examples: init(9, [1, 1, 3, 4, 4, 5, 7, 7, 8]); query(3, [0, 1, 2]) is a submatrix (one answer r = [1, 3, 5], c = [2, 4, 6]); query(3, [2, 2, 3]) is also a submatrix (one answer r = [3, 5, 7], c = [3, 5, 8]). With init(9, [0, 8, 8, 8, 8, 8, 8, 8, 8]), query(3, [0, 1, 2]) is not.

## Sample grader

Input: N; the A line; Q; then per query a line with K followed by the B entries. Output per query: the 2K reported integers r_0 … r_{K−1} c_0 … c_{K−1}, or −1.

Sample input:
```
9
1 1 3 4 4 5 7 7 8
2
3 0 1 2
3 2 2 3
```
Sample output:
```
1 3 5 2 4 6
3 5 7 3 5 8
```

Sample input:
```
9
0 8 8 8 8 8 8 8 8
1
3 0 1 2
```
Sample output:
```
-1
```

## Constraints

3 ≤ N ≤ 10^6; 1 ≤ Q ≤ 5×10^5; 2 ≤ K < N; ΣK ≤ 10^6 over all queries; A and B are non-decreasing with entries in range. Subtasks: (1) 5 pts, K = 2; (2) 5 pts, N = 3; (3) 10 pts, N ≤ 7, Q ≤ 1000; (4) 7 pts, all A_i equal; (5) 8 pts, A_i = i; (6) 20 pts, N ≤ 100, ΣK ≤ 100, Q ≤ 100; (7) 15 pts, N ≤ 1000, ΣK ≤ 1000, Q ≤ 1000; (8) 30 pts, no additional constraints.

## Answer

[solution.cpp](solution.cpp) — Group B's rows by equal length β_g with group sizes len_g and jumps Δ_g = β_g − β_{g−1}. An embedding exists iff rows can be chosen group by group — greedily taking the earliest possible rows — so that group g's first row has A-value at least Δ_g more than the previous group's last row, and finally N − (last chosen A-value) ≥ K − β_last; the columns are then forced into intervals by the chosen rows and filled greedily from the left. Each query costs O(K log N). A `#ifdef LOCAL_TEST` mock grader validates reported embeddings cell by cell; both samples pass (with different, equally valid embeddings than the page's examples) and random small boards match exhaustive search.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
