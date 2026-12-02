# PC2324 Good Pair

Source: CityU-HKSC group, PC2324. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2324 — standard I/O. Limits: 1 s, 256 MB.

## Problem

A good pair in a permutation is an adjacent pair of positions with $a_{i+1} - a_i = 1$. Count the permutations of $[1, \dots, N]$ ($N \le 10^6$) with exactly $K$ good pairs, modulo a given prime $P$ ($10^8 \le P \le 10^9 + 7$).

Samples: $N = 3, K = 1$ → 2; $N = 4, K = 0$ → 11.

## Answer

Inclusion–exclusion over the $N - 1$ bonds between consecutive values: forcing a chosen set of $j$ bonds to all appear merges the values into $N - j$ blocks, contributing $\binom{N-1}{j} (N-j)!$ incidences, and the exactly-$K$ count is
$\sum_{j=K}^{N-1} (-1)^{j-K} \binom{j}{K} \binom{N-1}{j} (N-j)!$.
Since $P > N$ and $P$ is prime, factorials up to $N$ are computed modulo $P$ with a single Fermat inverse and a downward pass for the inverse factorials; the sum is $O(N)$.

Verification: both samples reproduce; all $N \le 8$ and all $K$ match permutation enumeration under two different primes.
