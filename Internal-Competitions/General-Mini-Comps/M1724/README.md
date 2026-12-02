# M1724 Guess the Number

Source: [HKOI Online Judge — M1724](https://judge.hkoi.org/task/M1724) · Standard I/O, 0.2 s, 256 MB. (Task from the 16th POI, used under fair use per the page footer.)

## Problem

An unknown X lies in [1, N]. A guess guess(K) asks whether X > K: answer 0 (X ≤ K) costs A coins, answer 1 costs B coins. Once X is known exactly the game ends. Given N ≤ 10^18 and 1 ≤ A, B ≤ 10^4, output the minimum worst-case total cost. (Despite the story, this is not an interactive task: the program reads "N A B" and prints the optimal worst-case cost.)

## Samples

```
5 1 3 -> 6        13 1 1 -> 4
1234 567 890 -> 7852        12345677890 8709 1135 -> 127950
```

## Answer

[solution.cpp](solution.cpp) — Let G(c) be the largest interval size that can be resolved with worst-case budget c. One guess splits an interval into a part handled with budget c − A and a part with budget c − B, so G(0) = 1 and G(c) = max(1, G(c − A) + G(c − B)) for c ≥ 1 (negative budgets contribute 0). The answer is the smallest c with G(c) ≥ N. G grows at least Fibonacci-like, so at most ~6×10^5 iterations are needed (the slowest case is A, B ≈ 10^4); values are capped above 10^18 to avoid overflow. Sanity checks: A = B = 1 gives ⌈log₂ N⌉. Verified against all four samples and against the direct DP F(n) = min over splits of max(A + F(k), B + F(n − k)) on 200 random small cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
