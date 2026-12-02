# M1323 Fibonacci Sequence

Source: [HKOI Online Judge — M1323](https://judge.hkoi.org/task/M1323) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

A Fibonacci sequence is an infinite integer sequence, indexed by all integers, with F_{k+2} = F_{k+1} + F_k for every integer k. The input gives five integers i, F_i, j, F_j, n (with i ≠ j and −1000 ≤ i, j, n ≤ 1000, and every F_k between the extreme indices bounded by 2·10^9 in absolute value). Output F_n.

Sample input:

```
3 5 -1 4 5
```

Sample output:

```
12
```

## Answer

[solution.cpp](solution.cpp). Writing f for the standard Fibonacci numbers (f_0 = 0, f_1 = 1, extended to negative indices by f_{−t} = (−1)^{t+1} f_t), every such sequence satisfies F_k = f_{k−1} F_0 + f_k F_1 for all integers k (both sides obey the same recurrence in k and agree at k = 0, 1). Cramer's rule on the system given by k = i and k = j then gives F_n = (P·F_i + Q·F_j) / D with P = f_{n−1} f_j − f_n f_{j−1}, Q = f_{i−1} f_n − f_i f_{n−1} and D = f_{i−1} f_j − f_i f_{j−1} = ±f_{j−i} ≠ 0. Since |k| ≤ 1001, the f values have up to ~209 digits, so they are computed with an exact hand-rolled big integer (base 10^9, addition only for the f table; big×big multiplication for P, Q, D). The final division is exact and its quotient is small (|F_n| ≤ 2·10^9), so it is recovered by binary search on the quotient using big-by-small multiplication. Validated against direct iteration of the recurrence in Python on 500 random instances (0 mismatches). Sample: F_0 = −1, F_1 = 3, so F_5 = 12.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
