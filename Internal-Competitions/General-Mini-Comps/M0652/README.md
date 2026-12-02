# M0652 Museum

Source: [HKOI Online Judge — M0652](https://judge.hkoi.org/task/M0652) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

N paintings in a row (1 ≤ N ≤ 1,000,000), painting i by artist Aᵢ (1 ≤ Aᵢ ≤ M ≤ 2,000; every artist appears at least once). A ticket for the interval X..Y costs Y − X + 1. Print any cheapest interval X Y that contains at least one painting by every artist — i.e. a shortest subarray covering all M artists.

Sample: N=12, M=5, artists `2 5 3 1 3 2 4 1 1 5 4 3` → `2 7`.

## Answer

[solution.cpp](solution.cpp). Sliding window: extend the right end while counting artists, shrink from the left whenever all M are present, keeping the shortest window seen. O(N) time, O(M) memory. Verified on 60 random instances against an O(N²) window search (the returned window always covers all artists and has minimum length). The sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
