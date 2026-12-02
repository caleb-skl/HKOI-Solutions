# M1944 Prime Scrabble

Source: [HKOI Online Judge — M1944](https://judge.hkoi.org/task/M1944) · **Output-only task** (no time/memory limits shown on the page).

## Problem

You are given digit tiles: A₀ tiles showing 0, A₁ showing 1, …, A₉ showing 9. Form prime numbers from the tiles — each tile used at most once, every prime between 2 and 999,999,937 inclusive, no leading zeros (primes need not be distinct). If t tiles remain unused and p primes are formed, the score value is s = 2t + p; the lower the better. A case scores full points iff s ≤ s_target, and no points if any formed number is not prime, if the tiles do not suffice, or if s > s_base = 2(A₀ + A₁ + A₄ + A₆ + A₈ + A₉) + A₂ + A₃ + A₅ + A₇ (the value obtained by using only the 1-digit primes 2, 3, 5, 7).

This is an **output-only** task: the judge distributes 10 input files (tiles1.txt … tiles10.txt, each holding A₀..A₉ and s_target on 11 lines) and you upload one output file per case (primes1.txt … primes10.txt: the number p, then the p primes, one per line). The input files were downloaded from the judge on 2026-11-30 and are kept in [inputs/](inputs/); the outputs archived here are [primes1.txt](primes1.txt) … [primes10.txt](primes10.txt).

## Sample

Input (A₀..A₉ = 1, 2, 1, 0, 0, 0, 0, 0, 0, 1; s_target = 1):
```
1
29101
```
All five tiles form a single prime, so s = 1, which is optimal. (The solver below finds the equally optimal 12109 for this input.)

## Results

Every case meets its target exactly, using **every tile** with the minimum feasible number of primes:

| Case | Tiles | s_target | s_base | Primes | Achieved s | Lengths used |
|---|---|---|---|---|---|---|
| 1 | 7 | 1 | 11 | 1 | 1 | 7 |
| 2 | 9 | 1 | 15 | 1 | 1 | 9 |
| 3 | 8 | 2 | 13 | 2 | 2 | 4 + 4 |
| 4 | 12 | 2 | 20 | 2 | 2 | 6 + 6 |
| 5 | 37 | 5 | 70 | 5 | 5 | 1 + 9×4 |
| 6 | 86 | 10 | 147 | 10 | 10 | 8×4 + 9×6 |
| 7 | 269 | 30 | 439 | 30 | 30 | 8 + 9×29 |
| 8 | 450 | 50 | 790 | 50 | 50 | 9×50 |
| 9 | 900 | 100 | 1440 | 100 | 100 | 9×100 |
| 10 | 898 | 100 | 898 | 100 | 100 | 8×2 + 9×98 |

## Answer

[solution.cpp](solution.cpp) — a solver program: `solution <input-file> <output-file> [time-budget-seconds] [seed]`.

Since using one more tile lowers s by 2 while an extra prime raises it by only 1, and a prime has at most 9 digits, the optimum uses every tile with as few primes as possible; in all ten cases s_target is exactly that optimum, so the solver plans for it:

- **Length plan.** p = s_target primes whose lengths sum to the tile total, as equal as possible (each ≤ 9). Two adjustments matter. A prime of length ≥ 2 must end in 1, 3, 7 or 9, so if those digits are scarcer than p, some primes must be 1-digit (2, 3, 5 or 7): case 5 has only four ending digits {1, 3, 7, 7} for five primes, hence its plan 1 + 9×4 with the single prime 2. And a prime > 3 cannot have digit sum divisible by 3, which is why case 3 (total digit sum 24) needs two primes rather than one 8-digit prime.
- **Construction.** A randomised search per plan. For each planned length (longest first) it samples a last digit from {1, 3, 7, 9}, a non-zero first digit (avoiding ending digits when they are scarce), and middle digits from the remaining pool (zeros boosted, as they fit only in middles). A sample is accepted only if the leftover pool can still fill the remaining slots — enough ending digits, enough non-zero digits for the remaining first/last slots, zeros fitting the remaining middles, and the final prime's digit sum not divisible by 3 — and its own digit sum is not divisible by 3. The middle digits are then shuffled and each arrangement tested with deterministic Miller–Rabin (bases {2, 7, 61}, exact below 2³²) until a prime appears. Failed primes are resampled, failed constructions restart, and further candidate plans (fewer primes, other 1-digit counts) are tried in order.

Testing: all ten outputs were verified with an independent checker (trial division by every prime up to 31623): every number is prime and within [2, 999,999,937], no leading zeros, digit usage never exceeds the tile counts, and the achieved s equals s_target in all ten cases. On the sample input the solver produces a single 5-digit prime (s = 1, optimal). Each case solves in well under a second (worst observed ≈ 0.02 s over several seeds on this throttled VM).

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
