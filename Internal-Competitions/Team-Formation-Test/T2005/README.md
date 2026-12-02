# T2005 Find the Sample Input

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T2005). Standard stdin/stdout task with a special judge (any valid sequence is accepted). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Given N, W, B and the N − W + 1 window sums S_i, find a sequence A′_1…A′_N with 0 ≤ A′_i ≤ B whose every length-W window sums to S_i (S_i = A′_i + … + A′_{i+W−1}), or output "No". N ≤ 10^5 and B·W ≤ 10^9.

Note: the judge page rotates. An earlier variant (seen on the first loads only, not re-verified) instead used adjacent-pair sums with extra parameters K, W in the input; the samples were identical. The variant above was seen last and is the one solved here.

## Answer

Subtracting consecutive window sums gives A′_{i+W} − A′_i = S_{i+1} − S_i, so the sequence splits into W residue classes modulo W, and within each class every value is the class's first element plus a known offset. The bound 0 ≤ A′ ≤ B therefore confines each class's first element x_r to an interval [lo_r, hi_r] (from the class's minimum and maximum offsets); an empty interval means "No". The first window then requires x_1 + … + x_W = S_1, feasible iff Σ lo_r ≤ S_1 ≤ Σ hi_r, and a greedy fill constructs the x_r. O(N) time.

Validation: both official samples behave as required (the produced sequence for sample 1 differs from the sample's but satisfies all windows and bounds); 600 randomised small cases (N ≤ 7) match a brute-force enumeration — verdicts agree and every produced sequence checks out. Nothing was submitted to the judge; solutions are written and tested locally only.
