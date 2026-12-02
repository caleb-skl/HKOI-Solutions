# M25DE Ping Pong Pinball II

Source: [HKOI Online Judge — M25DE](https://judge.hkoi.org/task/M25DE) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB · ICPC Mode (Teams).

## Problem

N balls (1 ≤ N ≤ 10⁹) fall one by one, each independently and uniformly into one of 5 vertical slots, stacking from the bottom. The player wins if there are five balls in a single row, horizontally or vertically. Output the win probability (error ≤ 10⁻⁶).

Samples: N=4 → 0; N=6 → 0.1232.

> The statement never spells out the stacking geometry; it is pinned down by the N=6 sample: a vertical line is a slot with ≥ 5 balls, and a horizontal line exists iff some height is filled in all 5 slots. The research recomputation (1800 all-slots-filled + 125 vertical outcomes out of 5⁶ = 1925/15625 = 0.1232 exactly) confirms both readings, including that a column of 6 counts.

## Answer

[solution.cpp](solution.cpp). A horizontal line at height h needs every slot to hold ≥ h balls, so one exists iff the minimum slot count is ≥ 1; a vertical line is a slot count ≥ 5. Losing therefore means every slot has ≤ 4 balls and some slot is empty — impossible for N ≥ 21 (pigeonhole forces a slot with ≥ 5), and winning is impossible for N ≤ 4. For 5 ≤ N ≤ 20 the solution enumerates the slot-count compositions (at most C(24,4) = 10,626) and weights them by multinomial coefficients. Verified against full enumeration of all 5^N outcomes for N ≤ 9 and an exact rational DP for N = 10…20.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
