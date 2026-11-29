# M2452 Someday in the Rain

Source: [HKOI Online Judge — M2452](https://judge.hkoi.org/task/M2452) · Function task (C++20 only): implement `rainy_day(N, R)`, returning `std::optional<std::vector<bool>>` — a consistent weather condition, or `std::nullopt` if none exists. Time limit 1.000 s, memory 256 MB.

## Problem

N towns stand in a cycle, with a directed road from town i to town (i+1) mod N; road i is the road leaving town i. Each road is rainy or sunny. A bicyclist starting at town i carries an initially empty measuring cylinder once clockwise around the whole cycle: on a rainy road the water level rises by 1; on a sunny road it falls by 1 if positive, and otherwise stays 0. R_i is the final level reported by the bicyclist starting at town i; R_i = −1 means no report from town i. Given N and R, find any weather condition consistent with all reports, or report that none exists.

Constraints: 2 ≤ N ≤ 10⁶, −1 ≤ R_i ≤ N. If several weather conditions are consistent, any one is accepted.

## Sample

```
rainy_day(5, [1, -1, -1, 1, 2]) = [true, false, true, true, false]   (one valid answer)
rainy_day(5, [1, -1, -1, 1, 2]) = [true, true, false, true, false]   (another valid answer)
rainy_day(2, [0, 2])            = std::nullopt
```

## Answer

[solution.cpp](solution.cpp) — Write s_j = +1 (rainy) / −1 (sunny), let P be the prefix sums of s on the doubled array and T = P[N] the total drift. The reflected walk gives R_i = P[i+N] − min P over [i, i+N]. For the difference walk d_i = R_{i+1} − R_i (and D its prefix walk), one can show (verified exhaustively for N ≤ 8, and the construction below is validated against brute force):

- |d_i| ≤ 1, and d_i ≠ 0 forces d_i = s_i;
- d_i = 0 (a tie) forces s_i = sign(T); there are exactly |T| ties, and min R = max(T, 0);
- every tie step of D is a flat step at the global minimum level of D.

So instead of searching over s, build D. Rotate the array so that position 0 holds a smallest known report rmin; D is then pinned to R_i − rmin at every known position. Between consecutive known positions (a "gap" of length ℓ with spare ℓ − |Δ|), route D monotonically with (+1, −1) bump pairs burning spare steps; a gap that must contain a flat step (odd spare, or one chosen to attain the bottom level) instead descends to the bottom level B, places its flat steps there, and climbs back. Two cases:

- T ≤ 0 (σ = −1): B = −rmin and the number of flat steps is free, but B must be attained — automatic if rmin = 0 or some odd gap dips; otherwise one even gap with enough spare must dip.
- T > 0 (σ = +1): the number z of flat steps equals T, so B = z − rmin with z ≤ rmin, z ≡ total spare (mod 2), and z large enough that every odd gap can reach B; feasibility of the zero budget is monotone in z, so the largest admissible z is tried and the per-gap capacities (spare − 2·dip depth) are checked against it.

Then s is read off from d (flat steps take the value σ) and rotated back. Runs in O(N) time and memory.

Testing: the two samples; exhaustive agreement for all weather conditions with N ≤ 7 (full and randomly masked reports); 3,000 + 3,000 randomised trials against brute-force existence for N ≤ 10, plus N = 11–12 spot checks — no misses and no false positives; a satisfiable N = 10⁶ instance with 30% reports known solves in ~80 ms on a throttled VM.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
