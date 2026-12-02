# M1903 Zero and Love Locks

Source: [HKOI Online Judge — M1903](https://judge.hkoi.org/task/M1903) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

N locks form a rooted tree (lock i+1 hangs on L_{i+1} ≤ i), each with a 3-digit password. Q rounds: in a round naming password U, every still-present lock with password U falls together with its whole subtree. Report the number removed in each round. N, Q ≤ 10⁶.

Samples: a 5-chain answered 3, 1, 0; a 7-lock tree answered 3, 0, 0, 2, 2.

## Answer

[solution.cpp](solution.cpp). Only 1000 passwords exist, and after the first round naming U no U-lock remains, so each password is processed at most once: an Euler tour plus a DSU "next alive position" scan removes every lock exactly once overall, giving O((N + Q) α(N)). Verified against naive subtree simulation on random trees.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
