# NP1402 比例簡化 (Ratio Simplification)

Source: CSP-JS-and-NOIP group, NP1402. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1402 — file I/O: `ratio.in` / `ratio.out`. Limits: 1 s, 128 MB.

## Problem

Given positive integers $A, B \le 10^6$ and $L \le 100$ with $A/B \le L$, find coprime positive integers $A', B' \le L$ with $A'/B' \ge A/B$ that minimise $A'/B' - A/B$, and output $A'$ and $B'$.

Sample: $A = 1498$, $B = 902$, $L = 10$ gives `5 3` (since $1498/902 \approx 1.6608$ and $5/3 \approx 1.6667$ is the closest coprime ratio from above with both parts at most 10).

## Answer

Enumerate all $L^2 \le 10^4$ pairs, keep those with $\gcd(A', B') = 1$ and $A' B \ge A B'$, and compare differences exactly by cross-multiplication in 128-bit integer arithmetic (no floating point anywhere). The minimiser is unique: two coprime pairs with equal differences would have equal ratios, hence would be the same pair, so no tie-break rule is needed.

Verification: the sample reproduces; 60 random instances matched an exact rational (fractions) brute force.
