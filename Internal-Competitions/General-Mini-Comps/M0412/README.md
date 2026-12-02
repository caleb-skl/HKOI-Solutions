# M0412 Tomato

Source: [HKOI Online Judge — M0412](https://judge.hkoi.org/task/M0412) · Standard I/O · Time limit 2.000 s · Memory limit 256 MB.

## Problem

N tomatoes in a row (N < 2³¹); M of them (M ≤ 8,192) are bad at time 0. Each unit of time, every good tomato next to a bad one turns bad. Print the number of bad tomatoes at each of times 1..T (T ≤ 8,192), one per line.

Sample: N=10, T=2, initially bad {2, 3, 10} → `6`, `8`.

## Answer

[solution.cpp](solution.cpp). At time t the bad set is the union of the intervals [x−t, x+t] clipped to [1, N] over the initially bad positions; with at most M intervals per time step, merging them and summing lengths gives each count in O(M log M). N itself is far too large for any array, and none is needed. Verified against direct simulation on 30 random small cases; the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
