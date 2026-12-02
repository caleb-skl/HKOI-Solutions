# NP2303 — 一元二次方程 (uqe)

Source: CSP-J/S & NOIP, Local Competitions (https://judge.hkoi.org/task/NP2303). Time limit 1.000 s, memory 256 MB. File I/O: read from uqe.in, write to uqe.out. (The problem statement is © China Computer Federation.)

## Problem

For each of M ≤ 1000 equations ax² + bx + c = 0 (|a|, |b|, |c| ≤ 1000, a ≠ 0), output the larger real root, or NO if there is no real root. A rational root is printed as a single reduced fraction (denominator omitted if 1). An irrational root is printed in the form p/q + r/s·sqrt(t) with q, s > 0, both fractions reduced and t squarefree, omitting the p/q term when p = 0 and omitting /q or /s when it is 1; the surd term is written sqrt(t), sqrt(t)/s, r*sqrt(t) or r*sqrt(t)/s according to whether r and s equal 1.

Sample: equations (1,-1,0), (-1,-1,-1), (1,-2,1), (1,5,4), (4,4,1), (1,0,-432), (1,-3,1), (2,-4,1), (1,7,1) → 1, NO, 1, -1, -1/2, 12*sqrt(3), 3/2+sqrt(5)/2, 1+sqrt(2)/2, -7/2+3*sqrt(5)/2.

## Answer

`solution.cpp` (C++17). With D = b² − 4ac < 0 there is no real root. Otherwise write √D = u√t with t squarefree (trial division; D ≤ 5·10⁶). The larger root is (−b + sign(a)·u√t)/(2a). If t = 1 the root is rational and is printed as one reduced fraction. Otherwise the rational part −b/(2a) and the surd coefficient sign(a)·u/(2a) are reduced separately with denominators normalised positive — the surd coefficient then always comes out ≥ 0, so the two parts join with a plain "+".

## Verification

Sample reproduces exactly (including the D = 0 cases, which need u = 0, t = 1). 300 random equations with |a|, |b|, |c| ≤ 20 checked against sympy's exact roots: values match symbolically in every case.
