# M1332 Just Sum It

Source: [HKOI Online Judge — M1332](https://judge.hkoi.org/task/M1332) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

The input is one line of nine integers P_1 … P_9 (0 ≤ P_i ≤ 9): P_i copies of digit i are available. Form every distinct number that uses each digit i at most P_i times (any non-empty length; repeated digits give one distinct number — two 2s give a single "22"). Output the sum of all these numbers, modulo 1,000,000,007. (Digits are 1–9 only, so there is no leading-zero case. The statement prints only a 50% subtask — total digits ≤ 10 — but P_i ≤ 9 already bounds the total by 81.)

Samples:

```
0 0 1 0 1 0 0 0 0   ->   96
0 2 0 1 0 1 0 0 0   ->   51622
1 1 1 1 1 1 1 1 1   ->   454976431
```

The second sample is the statement's worked example: from two 2s, one 4 and one 6 exactly 32 distinct numbers can be built, summing to 51622.

## Answer

[solution.cpp](solution.cpp). A knapsack DP over the digits maintains, for each length k, dp[k] = the number of distinct strings (Σ k! / Π c_d! over count vectors) and w[k] = the sum of the digit sums of those strings. Extending by c copies of digit d interleaves them into each existing string in C(k+c, c) ways, scaling both quantities by C(k+c, c), with w additionally gaining d·c per new string. By symmetry between positions, the values of all length-L strings sum to repunit(L) · w[L] / L (each position carries an equal share of the total digit sum); the division uses a modular inverse, valid since L ≤ 81 < 1,000,000,007. Validated against brute-force enumeration of all distinct numbers on 120 random small count vectors (0 mismatches); all three samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
