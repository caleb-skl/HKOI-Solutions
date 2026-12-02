# M1831 Watching Videos

Source: [HKOI Online Judge — M1831](https://judge.hkoi.org/task/M1831) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

N ≤ 500 videos with value f_i and length l_i, total time budget H ≤ 500, and directed recommendation lists (Σ r_i ≤ 500). Starting from any video, the next video must come from the current video's list; a video's value is gained only by watching it to the end, and only the first time. Switching to a recommended video and immediately switching away costs nothing (the sample explanation does exactly this), so movement along recommendation edges is free and only finishing videos costs time. Maximise the total value.

Samples: a 4-video instance → 7; a 3-video chain → 9. (The printed explanation of sample 1 takes an illegal step — from video 1 it jumps to video 4, which is not in video 1's list — but the answer 7 is achievable legally via 1 → 2 → 4.)

## Answer

[solution.cpp](solution.cpp). Within a strongly connected component any subset of videos can be finished in some order, so each SCC becomes a 0/1 knapsack over its videos; the condensation DAG is then DP'd over paths with max-plus convolutions of the knapsacks (O(H²) per edge). Verified on both samples and 120 random small instances against a (current video, finished set) min-time brute force.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
