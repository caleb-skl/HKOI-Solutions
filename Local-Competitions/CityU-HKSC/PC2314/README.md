# PC2314 Collatz conjecture

Source: CityU-HKSC group, PC2314. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2314 — standard I/O. Limits: 1 s, 256 MB.

## Problem

Let $f(n)$ be the number of Collatz steps ($n \to n/2$ if even, $n \to 3n + 1$ if odd) needed to reach 1. Output $f(1) + f(2) + \dots + f(N)$ for $N \le 10^9$. (The statement calls the output "positive", but $N = 1$ gives 0.)

Sample: $N = 3$ → $0 + 1 + 7 = 8$.

## Answer

Since $f(2^k m) = k + f(m)$ for odd $m$, only odd values need memoising. Process values in increasing order; for each odd $m$ with unknown $f$, walk Syracuse hops $v \to (3v + 1) / 2^{v_2(3v + 1)}$ — each hop accounts for $1 + v_2(3v + 1)$ ordinary steps — until reaching 1 or an odd value whose $f$ is known, then unwind the recorded path storing $f$ for the values $\le N$ (trajectory values above $N$ are walked through but not stored, and increasing order means walks quickly hit a known value). The memo holds one int per odd value ($\approx 2N$ bytes, so the 256 MB envelope covers $N$ up to about $1.2 \times 10^8$; the largest stopping time below $10^9$ is about 1132).

Verification: the sample reproduces; sums for $N \in \{1, 2, 3, 10, 50, 200, 1000\}$ match per-number simulation.
