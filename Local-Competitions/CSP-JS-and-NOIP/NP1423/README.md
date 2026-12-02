# NP1423 解方程 (Solving an Equation)

Source: CSP-JS-and-NOIP group, NP1423. (The problem statement is © China Computer Federation.)
Problem page: https://judge.hkoi.org/task/NP1423 — file I/O: `equation.in` / `equation.out`. Limits: 1 s, 128 MB.

## Problem

Find all integer roots in $[1, m]$ of $a_0 + a_1 x + \dots + a_n x^n = 0$, where $n \le 100$, $m \le 10^6$, and the coefficients are given as decimal integers with $|a_i|$ up to $10^{10000}$ (up to 10001 digits). Output the count, then the roots in increasing order.

Samples: $x^2 - 2x + 1$ has the single root 1; $x^2 - 3x + 2$ has roots 1, 2; $2x^2 + 3x + 1$ has none in $[1, 10]$.

## Answer

Two stages. First filter modulo the prime $p = 999999937$: reduce each coefficient mod $p$ directly from its decimal string and Horner-evaluate at every $x \in [1, m]$ ($10^8$ modular multiplications in 64-bit). Every true root survives; a non-root survives with probability about $n/p \approx 10^{-7}$. Then verify each survivor *exactly* with hand-rolled signed big integers (base-$10^9$ limbs): parse the coefficient strings once, and Horner-evaluate with multiply-by-small ($x \le 10^6$) and signed addition — a candidate is a root iff the exact value is zero.

Verification: all samples reproduce; 30 random instances — small coefficients, polynomials built from known roots times a $10^{30}$-scale factor, and 60-digit random coefficients — matched exact evaluation with Python's native big integers.
