# M1221 Falling Gift Game

Source: [HKOI Online Judge — M1221](https://judge.hkoi.org/task/M1221) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

G gifts fall one per line: gift i falls on line i, lands at time t_i and is worth p_i. A cart starts on line 1 at time 0; one button press moves it one line to the right and takes 1 second; it cannot move backwards but may wait on a line. A gift is collected if the cart is on its line when it lands. Maximise the total price collected. (1 ≤ G ≤ 100,000; 1 ≤ t_i ≤ 10^9; 1 ≤ p_i ≤ 10^6, so the answer needs 64 bits.)

Sample input:

```
5
5 100
4 200
3 500
4 300
4 250
```

Sample output: `800` (the 500 gift on line 3 at time 3, then the 300 gift on line 4 at time 4).

## Answer

[solution.cpp](solution.cpp). A set of gifts i_1 < i_2 < … can all be collected iff t_{i_1} ≥ i_1 − 1 and t_{i_{k+1}} ≥ t_{i_k} + (i_{k+1} − i_k). Writing u_i = t_i − i, the travel condition becomes u_{i_k} ≤ u_{i_{k+1}} and the start condition is u_i ≥ −1. Hence dp[i] = p_i + max{dp[j] : j < i, u_j ≤ u_i}, computed by sweeping gifts in increasing u (ties by increasing line index) with a Fenwick tree for prefix maxima over line indices: O(G log G). Validated against brute force over all subsets on 300 random small instances (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
