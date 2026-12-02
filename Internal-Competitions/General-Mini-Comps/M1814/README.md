# M1814 Polynomial Quest

Source: [HKOI Online Judge — M1814](https://judge.hkoi.org/task/M1814) · Standard I/O, special judge, 1.000 s, 256 MB.

## Problem

Given N (0 ≤ N ≤ 10^7), find a finite set A of distinct nonnegative integers, as small as the bound allows, such that every d = 0, 1, …, N is a sum a_1 + a_2 with a_1, a_2 ∈ A. Any valid set is accepted (special judge); if none exists, output `No solution`.

A note on the size bound: the statement as transcribed from the page says |A| ≤ √(N+1), but that cannot be the real bound — the description's own example for N = 4 uses the 4-element set {0, 1, 3, 4} (√5 ≈ 2.2) and Sample 2 for N = 12 outputs a 6-element set (√13 ≈ 3.6). A counting argument gives |A| ≳ √(2N) for any such set, and the samples are consistent with a bound of about 2√N. The solution below minimises |A| within its construction family and stays at or below 2√N for every N (worst ratio |A| / (2√N) ≈ 0.9998 over N ≤ 2000, and 6324 ≤ 6324.6 at N = 10^7), so it satisfies any bound the samples are consistent with. A covering set exists for every N, so `No solution` is never printed.

## Samples

```
5  -> 4 / 0 1 3 4 (one valid answer; this solution outputs 0 1 2 4)
12 -> 6 / 0 1 2 3 4 8 (this solution outputs 0 1 2 3 6 9, also size 6)
```

## Answer

[solution.cpp](solution.cpp) — For a block size m, take A = {0, 1, …, m} ∪ {km : 2 ≤ k ≤ t} with t = ⌈(N − m)/m⌉. Small + small covers [0, 2m]; each multiple plus a small element covers [km, km + m]; these intervals tile [0, (t+1)m] ⊇ [0, N], and every element is at most N. The program scans m and keeps the smallest resulting |A| (≈ 2√N). Verified for every N ≤ 2000 (distinct elements, all in [0, N], complete sum coverage) and at N = 10^7.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
