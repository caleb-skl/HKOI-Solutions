# M25DG Explosive Number

Source: [HKOI Online Judge — M25DG](https://judge.hkoi.org/task/M25DG) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

One explosion replaces every digit d of a number by d copies of d, simultaneously (0 becomes nothing and vanishes). Given a digit string S (total length ≤ 10⁶ over T ≤ 10⁵ cases), find the maximum number of explosions that could have produced S from some starting number, or print INF if arbitrarily many are possible.

Sample: `33333333312222` → 2; `111111222222333333` → 1; `1` → INF.

## Answer

[solution.cpp](solution.cpp). The explosion map is deterministic, and S has a preimage iff every maximal run of digit d ≥ 1 in S has length divisible by d — the preimage is then unique (each run of length ℓ becomes ℓ/d copies of d). Preimages with extra 0s inserted are dead ends (an image never contains the digit 0), so they never lengthen a chain; the answer is the number of times the unique reverse step can be applied. A string of all 1s is a fixed point, giving INF; it is the only infinite case, since arbitrarily long chains ending at S would force a cycle on an orbit reaching S, and the only cycles of the map are the all-1s fixed points (any digit ≥ 2 makes lengths grow once zeros are gone, and zeros vanish in one step). Every reverse step at least halves the total length of the non-1 runs, so at most about 20 steps ever occur. Verified against forward-orbit brute force from all short sources over {0,1,2,3} and on edge cases (any S containing 0, or with a run whose length is not divisible by its digit, has answer 0).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
