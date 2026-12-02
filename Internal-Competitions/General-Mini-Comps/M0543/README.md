# M0543 Infinite Race

Source: [HKOI Online Judge — M0543](https://judge.hkoi.org/task/M0543) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Two racers start at opposite ends of a trail of length L and run at speeds u and v, turning instantly at each end. Given L, u, v, t (each up to 2³¹−1, u + v ≠ 0), count their meetings within t time units — meetings include crossing, overtaking, and meeting at an end.

Samples: `10 5 5 8` → `4` (meetings at times 1, 3, 5, 7); `10 2 8 2` → `2` (times 1 and 5/3).

## Answer

[solution.cpp](solution.cpp). Unfolding the reflections, meetings are the times x > 0 with (u+v)x an odd multiple of L, plus those with |u−v|x an odd multiple of L; a meeting at an end satisfies both and is counted once by subtracting the times that are multiples of L / gcd(u, v) with (ux + vx)/L odd. Meetings at exactly time t are counted (the statement does not test the boundary; "within t time units" is read inclusively). All arithmetic is exact (128-bit products). Verified against an exact rational interval analysis (Fraction arithmetic, solving the piecewise-linear position equality on every interval between end-events) on 60 random cases — the test caught a real bug in the first version, whose end-meeting correction used the wrong period and double-counted whenever one speed was 0. Both samples reproduce.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
