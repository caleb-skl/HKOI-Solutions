# M1822 Power Tower

Source: [HKOI Online Judge — M1822](https://judge.hkoi.org/task/M1822) · Standard I/O, 1.000 s, 256 MB.

## Problem

Given a_1, …, a_n, compute the power tower a_1^(a_2^(…^(a_n))) modulo m. (1 ≤ n ≤ 10^5, 1 ≤ m ≤ 10^9, 1 ≤ a_i ≤ 10^9.)

## Samples

```
2 5 / 3 7 -> 2
10 1000000000 / 2 3 5 7 11 13 17 19 23 29 -> 65694208
```

## Answer

[solution.cpp](solution.cpp) — Build the Euler totient chain from m (at most ~31 steps for m ≤ 10^9) and, bottom-up, each suffix tower capped at a large bound. A recursive evaluation then works down the chain: if the true exponent is < 30 it is used exactly (the cap array knows it); otherwise the exponent is taken modulo φ(mod), adding φ(mod) when gcd(a_i, mod) ≠ 1 — valid because a true exponent ≥ 30 is at least every prime exponent in mod ≤ 10^9. Recursion depth is bounded by the chain length, not by n. Verified against both samples (the second is a height-10 tower) and against exact big-integer towers on 200 random small instances.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
