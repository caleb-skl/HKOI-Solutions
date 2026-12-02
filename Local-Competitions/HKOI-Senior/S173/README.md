# S173 — Monster GO

Source: HKOI Senior, Local Competitions (https://judge.hkoi.org/task/S173). Time limit 2.000 s, memory 256 MB. (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

N caves hold one monster each; radar i reports the set of monsters living in a given set of caves. The radars are sufficient if exactly one placement permutation is consistent with all possible scanning results. Given the M radars' cave sets (Σ L_i ≤ 2×10^5), output the minimum prefix K that is already sufficient, or `Impossible`.

## Answer

`solution.cpp` (C++20). A radar result tells each monster whether its cave is in the set, so a cave is identified exactly by its membership vector over the radars used: the radars are sufficient iff all N membership vectors are distinct. The solver maintains the partition of caves by their membership vector over the prefix processed so far; each radar splits every class into members inside and outside its set (only the listed caves need handling). The first prefix leaving only singleton classes is the answer; if caves remain grouped after all M radars, `Impossible`. (For N = 1 the answer is 0.)

## Verification

All 3 judge samples reproduced. 200 random instances match direct membership-vector computation.
