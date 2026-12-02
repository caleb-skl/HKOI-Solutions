# J263 Spot-Check Debugging

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J263). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

A codebase of L ≤ 10¹⁸ lines has N ≤ 10⁵ disjoint buggy intervals. Each day, Bob inspects lines t, t + S, t + 2S, … where t is the day's offset from a cyclic schedule of P offsets, stops at the first currently-buggy line X, and fixes X, X − 1, X − 2, … backwards until a bug-free line. Fixed lines stay fixed. Answer Q ≤ 10⁵ queries: how many lines are fixed on each given day (days up to 10¹⁸)?

## Answer

Within each interval the remaining buggy set is always a suffix [ℓ_i, V_i]: a hit at X fixes [ℓ_i, X] and sets ℓ_i = X + 1. A day with offset t hits the first interval containing a line x ≡ t (mod S) with x ≥ ℓ_i; the count is x − ℓ_i + 1. The simulation is driven by hit days only: per-residue interval pointers advance monotonically, dead schedule positions are skipped with a set over the cycle, and days with no hit are never materialised. While the earliest live interval is "long" (V_i − ℓ_i ≥ S − 1) every day hits it and, after the first day, the counts follow the fixed pattern ((T_j − T_{j−1} − 1) mod S) + 1 with a constant per-period advance, so whole periods are fast-forwarded and stored as periodic segments. Queries are answered from the explicit hit-day records and the segments; all other days fixed 0 lines. (A safety cap of 3 × 10⁷ explicitly simulated days bounds pathological interleavings; the periodic bulk is always fast-forwarded.)

Validation: all four samples reproduce, and 180 random cases — small maps, one long interval, and several long intervals, exercising the fast-forward — match a naive day-by-day simulator. Nothing was submitted to the judge; solutions are written and tested locally only.
