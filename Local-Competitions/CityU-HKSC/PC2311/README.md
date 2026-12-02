# PC2311 Monodigit

Source: CityU-HKSC group, PC2311. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2311 — standard I/O. Limits: 1 s, 256 MB.

## Problem

Count the monodigit integers in $[1, N]$ — positive integers whose decimal digits are all the same (e.g. 3, 777777) — for $N \le 10^9$.

Sample: $N = 100$ → 18 (1–9 and 11, 22, …, 99).

## Answer

Generate every repdigit $d \cdot \underbrace{11\ldots1}_{L}$ for lengths $L = 1..10$ and digits $d = 1..9$, and count those not exceeding $N$.

Verification: the sample reproduces; random values up to 5000 match a direct digit check.
