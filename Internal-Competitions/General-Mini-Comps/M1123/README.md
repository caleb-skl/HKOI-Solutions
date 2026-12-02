# M1123 Wall Explosion

Source: [HKOI Online Judge — M1123](https://judge.hkoi.org/task/M1123) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

A wall has N columns; column i is a stack of H_i bricks. One bomb destroys the current top brick of every column in a contiguous range of columns (each of which must still have bricks). Output the minimum number of bombs needed to destroy the whole wall. (1 ≤ N ≤ 100,000; 1 ≤ H_i ≤ 10^9.)

Sample: heights 1, 3, 2, 4 → `5`.

## Answer

[solution.cpp](solution.cpp). A set of bombs is exactly a multiset of ranges whose coverage count at column i equals H_i, and every such multiset can be carried out in some order. The minimum number of ranges with given coverage counts is the total upward variation of the histogram, Σ_i max(0, H_i − H_{i−1}) with H_0 = 0 — equivalently, summed over all levels, the number of contiguous column segments reaching that level. For the sample: 1 + 2 + 0 + 2 = 5. The answer can reach 10^14, so it is accumulated in 64-bit. Validated against BFS over small height vectors (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
