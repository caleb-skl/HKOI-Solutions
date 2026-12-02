# M1533 Bridge Routing

Source: [HKOI Online Judge — M1533](https://judge.hkoi.org/task/M1533) · Standard I/O.

## Problem

N cars must be distributed over M bridges. If x cars use bridge i, each of them takes t_i + (x − 1) c_i time. Minimise the total travelling time over all cars. (N, M ≤ 200,000; t_i, c_i ≤ 10,000; the answer exceeds 32 bits.)

## Answer

[solution.cpp](solution.cpp). Bridge i with x cars contributes x·t_i + x(x−1)·c_i, so the marginal cost of adding one more car is t_i + 2x·c_i — increasing in x. Assigning cars one at a time to the bridge with the currently cheapest marginal cost (a min-heap over bridges) is therefore optimal. O((N + M) log M), 64-bit arithmetic.

Validated against brute-force enumeration of allocations on 300 random small instances (0 mismatches). Samples: → 17 and → 21.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
