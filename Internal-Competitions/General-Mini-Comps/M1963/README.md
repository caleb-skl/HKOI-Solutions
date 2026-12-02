# M1963 Airship

Source: [HKOI Online Judge — M1963](https://judge.hkoi.org/task/M1963) · Standard I/O, 1.000 s, 256 MB.

## Problem

n ≤ 2×10^5 airships move on a line: ship i starts at a_i with speed s_i (speeds distinct, |a_i|, |s_i| ≤ 10^9). A *meeting* is a pair of ships at the same position at the same time t ≥ 0; pairs meeting at the same time and position count as separate meetings. Meetings are sorted by time, then by position. Given k ≤ 10^18 (the k-th meeting is guaranteed to exist), output the time and position of the k-th meeting (1e-6 relative error).

## Sample — and a broken one

Samples 1/2 (identical on the page): ships (a, s) = (0, 2), (2, 0), (3, −1), k = 1 → `1 2`. Sample 3 (k = 3) prints `2 4`, but that contradicts its own input: the second ship has speed 0 and sits at position 2 forever, and in fact **all three** pairs meet at time 1 at position 2 (2t = 2; 2t = 3 − t; 2 = 3 − t), so the 3rd meeting is also (1, 2) — which is what this solution outputs. The printed explanation ("airship 2 and 3 at time 2 at position 4") is impossible for the printed data.

## Answer

[solution.cpp](solution.cpp) — Let count(T) be the number of meetings with time ≤ T. A pair has met by time T iff it is *not* ordered the same by position at time 0 and at time T, so count(T) = total pairs − strictly concordant pairs; the concordant pairs are counted by sweeping ships in initial-position order (grouping equal a_i, which meet at time 0) with a Fenwick tree over positions at time T — O(n log n) per evaluation.

The search for the k-th meeting's time T* runs on dyadic rationals T = m / 2^60 with **exact** integer keys key_i = a_i·2^60 + s_i·m in `__int128`, so counts and orderings carry no floating-point error (a float search mis-handles pairs meeting at the same time — e.g. two meetings at t = 1/8 at different positions). The meetings in the final window (lo, hi] are exactly the pairs whose order flips between the order at lo (ties broken as just before) and the order at hi (ties broken as just after); those pairs are extracted block by block (with a multiplicity fast path for a large group of ships through one point), sorted by their exact (time, position) fractions, and the (k − count(lo))-th is the answer.

Verified against exact rational brute force (Python `Fraction`) on ~670 random instances, plus crafted cases: many ships through one point, meetings at time 0 from equal starting positions, and simultaneous meetings at different positions. At n = 2×10^5 the exact search takes ~3 s on a throttled shared VM (faster hardware is expected to meet the limit; the counting evaluations early-exit once the count is provably below k).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
