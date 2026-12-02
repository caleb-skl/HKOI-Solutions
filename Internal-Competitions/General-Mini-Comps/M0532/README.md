# M0532 Program Loader

Source: [HKOI Online Judge — M0532](https://judge.hkoi.org/task/M0532) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Main memory holds at most K programs (1 ≤ K ≤ 100). A request sequence p₁…p_N (N ≤ 50,000, programs labelled 1..M) is known in advance; requesting a loaded program is free, otherwise it must be loaded, evicting another program if memory is full. Print the minimum possible number of loadings.

Samples: K=2, sequence `1 2 3 1 3 1 3` → `3`; K=3, sequence `1 2 1 3 4 1 4 2 3 2` → `5`.

## Answer

[solution.cpp](solution.cpp). Belady's optimal offline rule: on a miss with full memory, evict the loaded program whose next use is furthest away (never used again counts as infinitely far). Next uses are precomputed in one reverse pass; with K ≤ 100 a linear scan finds each victim. Verified against a brute-force DP over cache states on 50 random small instances; both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
