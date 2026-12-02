# M1812 Rainbow Necklace

Source: [HKOI Online Judge — M1812](https://judge.hkoi.org/task/M1812) · Standard I/O, 1.000 s, 256 MB.

## Problem

N beads in a row have colours c_i (1 ≤ N, M, c_i ≤ 10^5). Choose a contiguous subsequence of at most M beads (possibly empty) maximising the number of different colours. Output that maximum.

## Samples

```
5 4 / 1 2 2 2 3       -> 2
8 4 / 1 1 2 2 3 3 4 4 -> 3
```

## Answer

[solution.cpp](solution.cpp) — Removing beads never adds a colour, so for each right end the best necklace of length at most M ending there is the longest allowed one. Slide a window of size up to M with colour frequencies and track its distinct count; the answer is the maximum over all windows. O(N). Verified against both samples and a brute-force check on 300 random arrays.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
