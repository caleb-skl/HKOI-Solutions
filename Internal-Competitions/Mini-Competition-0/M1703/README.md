# M1703 Photo Collage

Source: [HKOI Online Judge — M1703](https://judge.hkoi.org/task/M1703) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

N ≤ 9600 photos, each containing a subset of the six members (Sowon, Yerin, Eunha, Yuju, SinB, Umji). Count the sets of photos (distinct by index) that are pairwise disjoint and cover all six members exactly.

Samples: 2, 0, 5.

## Answer

[solution.cpp](solution.cpp). DP over the 64 member masks, one 0/1 pass per photo. Counts can exceed 64 bits — 1600 copies of each singleton already give 1600⁶ ≈ 1.7×10¹⁹ covers — so the DP runs in unsigned __int128 and prints digit by digit. Verified against combination enumeration on random photo sets.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
