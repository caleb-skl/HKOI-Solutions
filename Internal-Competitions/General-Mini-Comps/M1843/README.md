# M1843 Team Contest

Source: [HKOI Online Judge — M1843](https://judge.hkoi.org/task/M1843) · Standard I/O, 1.000 s, 256 MB.

## Problem

N programmers with skills s_i; M rounds with limits t_i. Assign exactly one programmer per round; a round scores 0 if s ≤ t_i, else (s − t_i)·t_i. A programmer who works round i rests for rounds i+1..i+3. Maximise the total score and output an optimal assignment. (ΣN ≤ 10^5, ΣM ≤ 5×10^5 over all test cases; s_i, t_i ≤ 10^5.)

## Samples

```
5 6 / 1 3 6 10 15 / 10 1 1 1 1 13 -> 92, assignment 5 1 2 3 4 5 (any optimal one is accepted)
4 2 / 100000 1 1 1 / 50001 50000 -> 2500000000, assignment 2 1
```

Sample 2 shows the strongest programmer must sometimes be saved: using skill 100000 in round 1 scores 2,499,949,999 and blocks round 2, while sacrificing round 1 to the weakest programmer yields 2,500,000,000.

## Answer

[solution.cpp](solution.cpp) — DP over rounds whose state is the last three chosen programmers. The key restriction: some optimal assignment always exists in which every round uses one of the **four** highest-skill available programmers — intuitively, at most three programmers can usefully be "saved" for the three rounds before the current choice returns from rest, so a fifth-best choice can be swapped with a saved stronger programmer. (The top-3 restriction is false; the top-4 restriction matched an unrestricted DP on 3,000 random instances with N ≤ 12, M ≤ 14 and exhaustive search on 324 small instances, with zero mismatches.) The four best available are always among the seven highest-skill programmers overall, so the state space is 8³ = 512 and each state has ≤ 4 transitions. The optimal assignment is recovered by checkpointed DP (value tables stored every 700 rounds, blocks re-run with parent pointers and walked backwards). Sample totals reproduce exactly, and on 229 random instances the totals match an exact unrestricted DP and the emitted assignments are legal and optimal.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
