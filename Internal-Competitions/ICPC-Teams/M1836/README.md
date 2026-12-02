# M1836 Play with Lines

Source: [HKOI Online Judge — M1836](https://judge.hkoi.org/task/M1836) · Standard I/O · Time limit 4.000 s · Memory limit 256 MB · ICPC Mode (Teams). Original problem: NWERC 2014 (also on Kattis as "playwithlines"); the statement says it may have been modified.

## Problem

Given n distinct points, decide whether some straight line contains at least ⌈n × p/100⌉ of them, and output "possible" or "impossible". Per the (re-read) statement: n and p are given on separate lines, 1 ≤ n ≤ 10⁵, 20 ≤ p ≤ 100, coordinates 0 ≤ x, y ≤ 10⁹, and no two points coincide. (The solution reads tokens, so it is insensitive to the line layout, and it remains correct for wider ranges.)

Samples: points (0,0), (10,10), (10,0), (0,10), (3,3) with p = 55 → possible (the line y = x holds 3 = ⌈2.75⌉ points); the same first four points with fifth point (3,4) and p = 45 → impossible.

## Answer

[solution.cpp](solution.cpp). For n ≤ 700 the check is exact (direction counting from every point). For larger n it is randomised: if a heavy line exists, a uniformly random point lies on it with probability at least k/n ≥ p/100 ≥ 0.2, and from such a point the line appears as the largest group of equal reduced direction vectors to the other points; the trial count is set from k/n so the failure probability is below ~10⁻⁷. False positives are impossible, since a reported line is counted exactly. Verified on both samples and 200 random small instances (including planted collinear runs) against exact direction counting.

Research note: the first research pass mistranscribed sample 1's fifth point as (3,4) and reported different constraints; a focused re-read established the samples and constraints above — see `research/2026-11-30-M1834-M1837.md`.

---
*Statement summarised from the task page. Copyright NWERC 2014, licensed under a Creative Commons Attribution 3.0 Unported license; HKOI task statement licensed under CC BY-SA 4.0.*
