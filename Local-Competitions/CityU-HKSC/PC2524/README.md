# PC2524 Perfect Subarray

Source: CityU-HKSC group, PC2524. (The problem statement is © Hong Kong Olympiad in Informatics Organizing Committee, CC BY-SA 4.0.)
Problem page: https://judge.hkoi.org/task/PC2524 — standard I/O. Limits: 2 s, 256 MB.

## Problem

Given an array $A$ of length $N$ with values in $[1, M]$ ($N, M \le 10^6$), count the non-empty subarrays in which, for every value $m$, the frequency of $m$ within the subarray is divisible by $m$ (frequency 0 is divisible).

Sample: $A = [1, 2, 2, 1]$, $M = 2$ has 6 perfect subarrays.

## Answer

Write $P_m(i)$ for the number of occurrences of $m$ in $A[1..i]$. A subarray $[l..r]$ is perfect iff $P_m(l-1) \equiv P_m(r) \pmod m$ for **every** $m$ — i.e. iff the residue vectors at prefixes $l-1$ and $r$ are identical. Hash the vector: $H(p) = \sum_m R(m, P_m(p) \bmod m)$, where $R$ is a splitmix64 hash of the pair $(m, \text{residue})$, computed with two independent seeds for a 128-bit fingerprint. Stepping $p$ forward changes only the coordinate of $A[p]$, so $H$ updates in $O(1)$; the answer is the number of equal-fingerprint prefix pairs, counted with a hash map in $O(N)$ overall.

Verification: the sample reproduces; 60 random small arrays match direct frequency counting over all subarrays.
