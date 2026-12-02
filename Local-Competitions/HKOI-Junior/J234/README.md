# J234 Rotating Needle

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J234). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N unit needles are chained end to end, initially pointing straight up. Needle i rotates clockwise about its tail at S_i/10 degrees per second, its tail being carried by the previous needle. For each of Q query times T, output the position of the last needle's head (error tolerance 10⁻⁴). N, Q ≤ 250000.

## Answer

Because each needle rotates relative to the previous one, needle i's absolute angle after t seconds is (S_1 + … + S_i)·t/10 degrees, and the head is the sum of the unit vectors (sin θ_i, cos θ_i). Angles are periodic with period 3600 tenths of a degree, and (a·t) mod 3600 depends only on t mod 3600. So the needles are grouped by a = (prefix sum of S) mod 3600 into counts, the answer is precomputed for all 3600 time residues (3600² table work), and each query is answered in O(1).

Validation: all three samples reproduce to six decimals, and 60 random small cases agree with direct per-needle simulation. Nothing was submitted to the judge; solutions are written and tested locally only.
