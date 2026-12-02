# M0723 Frog

Source: [HKOI Online Judge — M0723](https://judge.hkoi.org/task/M0723) · Standard I/O · Time limit 1.000 s · Memory limit 256 MB.

## Problem

Two frogs sit on a ring of length N (positions 0 … N − 1 clockwise), starting at a and b. Every second the first frog jumps c units clockwise and the second jumps d units. Print two integers T ≥ 0 and D: the earliest time at which the frogs are closest, and their distance at that time. All inputs are between 0 and 2³¹ − 1; N ≥ 1.

Sample: `8 3 6 2 4` → `2 1`.

## Answer

[solution.cpp](solution.cpp). The statement never defines "distance" on the ring; it is read here as the shorter arc, min(r, N − r) — the sample rules out the clockwise a-to-b reading and is consistent with this one (and with plain |a − b|, which is not a ring distance; the ambiguity is inherent to the statement). Only the relative offset matters: r(t) = (D + E·t) mod N with D = (a − b) mod N, E = (c − d) mod N. The reachable offsets are the residues ≡ D (mod g), g = gcd(E, N); with δ = D mod g the minimum arc distance is min(δ, g − δ) (0 if δ = 0), and the earliest time comes from the linear congruence E·t ≡ target − D (mod N), solved with the inverse of E/g modulo N/g. Verified against direct simulation on 300 random instances under this reading (0 mismatches); the sample reproduces.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
