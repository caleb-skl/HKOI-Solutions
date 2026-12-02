# J113 Factor Factory

Source: HKOI judge, Local Competitions — HKOI Junior (judge.hkoi.org/task/J113). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

For every integer m from 2 to N (N up to 10^18), factorise m and rearrange its prime factors (with multiplicity) to form the largest possible integer. Output the largest integer obtainable over all m.

## Answer

A factorisation's digit count is bounded by ⌊log2 N⌋: each prime p contributes digits(p) digits at multiplicative cost p, and digits(p) ≤ log2 p with equality only for p = 2. Reaching L = ⌊log2 N⌋ digits requires the total waste Σ(log2 p − digits(p)) to fit in the slack log2 N − L < 1; since waste(3) ≈ 0.585 and every other prime but 2 wastes more than 1, the only maximal multisets are all 2s, or a single 3 with L − 1 twos — the latter exactly when 3·2^(L−1) ≤ N. The answer is therefore "3" followed by L − 1 twos, or L twos. (For N < 2 the solution prints 0; the statement's range makes the set of factorisations empty there.)

Validation: both samples reproduce (12 → 322, 20 → 2222), and the formula agrees with a brute force that factorises every m and builds its largest arrangement, for all N up to 200 and random N up to 2000. Nothing was submitted to the judge; solutions are written and tested locally only.
