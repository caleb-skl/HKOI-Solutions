# M2003 Corona and Masks

Source: [HKOI Online Judge — M2003](https://judge.hkoi.org/task/M2003) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · Mini Competition 0.

## Problem

Pharmacies at sorted positions X_i ≠ 0 hold A_i masks, draining 1 per second on a global clock. From home (0), moving 1 unit/second, make up to two round trips (each out-and-back in one direction); a pharmacy first visited at time t yields max(0, A_i − t). Maximise the total bought. N ≤ 10⁵.

Samples: (−2:10, −1:5, 5:20, 15:8) → 23 (left trip to −2, then right to 5); (−100:1, 100:1) → 0.

## Answer

[solution.cpp](solution.cpp). Two trips to the same side are dominated by one trip to the farther reach, so the trips go to opposite sides; the second trip should clean its whole side. With G_side(t) = the side's total remaining stock at time t (from the sorted values A_i − dist_i, by binary search), the answer is the max over first-trip reaches k of Y(k, 0) + G_other(2·reach_k), in both orders. Verified against exhaustive trip enumeration, including same-direction pairs.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
