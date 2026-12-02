# M1811 Almost Constant

Source: [HKOI Online Judge — M1811](https://judge.hkoi.org/task/M1811) · Standard I/O, 1.000 s, 256 MB.

## Problem

For a continuous subsequence, its value is the maximum element minus the minimum element in it. A subsequence is *almost constant* if its value is at most K. Count the almost constant continuous subsequences of A (1 ≤ N ≤ 10^6, 0 ≤ K ≤ 10^9, −10^9 ≤ a_i ≤ 10^9).

Note: the statement's formula was transcribed from the page as a maximum over adjacent differences |a_i − a_{i+1}|, but Sample 2 refutes that reading — there every adjacent difference is at most K = 3, which would make all 66 subsequences count, while the expected answer is 29, exactly the range-based count below. Samples 1 and 3 agree with both readings. The samples are treated as authoritative.

## Samples

```
3 3 / 1 2 3            -> 6
11 3 / 1 3 5 7 8 9 8 7 5 3 1 -> 29
10 1 / 0 0 -1 -1 1 1 -1 -1 0 0 -> 23
```

## Answer

[solution.cpp](solution.cpp) — Two pointers: maintain a window whose (max − min) ≤ K with monotonic deques for the sliding minimum and maximum; for each right end, every start in the window gives a valid subsequence, adding (r − left + 1). O(N). Verified against all three samples and a brute-force counter on 300 random arrays.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
