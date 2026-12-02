# PL17I — Inverted Signs

Source: La Salle-Pui Ching P.C., Local Competitions (https://judge.hkoi.org/task/PL17I). Time limit 1.000 s, memory 256 MB. Standard input/output. (The problem statement is © La Salle-Pui Ching Programming Challenge.)

## Problem

N houses have heights H_i (possibly non-positive), N ≤ 10⁶, |H_i| ≤ 10⁹. The chaos index is Σ_{i=1}^{N−1} |H_{i+1} − H_i|. Choose exactly one contiguous interval [L, R] and negate every H_i in it. Find the lowest possible chaos index afterwards.

Samples: (1, −2, −3, 4) → 3 (flip houses 2–3, giving 1, 2, 3, 4); (−3, −2, 0, −5, 3) → 10.

## Answer

`solution.cpp` (C++17). Negating [L, R] leaves every interior edge unchanged, since |(−H_{i+1}) − (−H_i)| = |H_{i+1} − H_i|; only the boundary edges (L−1, L) and (R, R+1) change, from |a − b| to |a + b|. So with f(L) = |H_{L−1} + H_L| − |H_{L−1} − H_L| (0 when L = 1) and g(R) = |H_R + H_{R+1}| − |H_R − H_{R+1}| (0 when R = N), the answer is the original index plus min over L ≤ R of f(L) + g(R), computed in O(N) with suffix minima of g. (Equivalently, an edge only improves when its endpoints have opposite signs, by 2·min(|a|, |b|).) 64-bit arithmetic throughout.

## Verification

Both samples reproduce (3, 10). 300 random arrays (N ≤ 9, values in [−5, 5]) against brute force over all intervals: 0 mismatches. N = 10⁶ runs in ~0.16 s on a shared VM.
