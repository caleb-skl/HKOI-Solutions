# M1723 Debug or Rewrite?

Source: [HKOI Online Judge — M1723](https://judge.hkoi.org/task/M1723) · Standard I/O, 1.0 s, 256 MB.

## Problem

Bob handles N problems in order, debugging or rewriting each. Debugging problem i costs A_i − f_A(k), where k is the number of solutions already debugged; rewriting costs B_i − f_B(p), where p is the number already rewritten. Minimise the total time. Constraints: 1 ≤ N ≤ 10^5, 1 ≤ A_i, B_i ≤ 10^9, −10^9 ≤ f_A(i), f_B(i) bounded by the respective minima.

## Samples

```
3 / (6,7) (6,7) (6,7) / f_A = 0 0 0 / f_B = 6 5 4 -> 6
3 / (2,1) (1,4) (1,3) / f_A = 1 0 -1 / f_B = 0 -1 -1 -> 2
```

## Answer

[solution.cpp](solution.cpp) — The discounts depend only on how many of each action have been taken, not on which problems they were spent on: if the debug set S has size t, the total f_A discount is FA(t) = f_A(0) + … + f_A(t−1) and the rewrite discount is FB(N − t), whatever S is. So total(t) = Σ B_i + (sum of the t smallest values of A_i − B_i) − FA(t) − FB(N − t), and the answer is the minimum over t = 0..N — one sort plus prefix sums, O(N log N). Verified against both samples and an O(N²) DP over (problems handled, number debugged) on 300 random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
