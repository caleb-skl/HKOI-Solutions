# PC2211 Jordon and Weapons

Source: CityU-HKSC group, PC2211. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2211 — standard I/O. Limits: 1 s, 256 MB.

## Problem

Weapons are indexed 1, 2, 3, … and must be bought in order. A weapon is flawless if its index contains the digit 7. Given $N$ ($1 \le N \le 10^9$), count the flawless weapons among indices $1..N$.

Sample: $N = 20$ → 2 (only 7 and 17).

## Answer

Digit DP over the decimal digits of $N$ with (tight, started, has-seven) state — $O(\text{digits} \times 10)$.

Verification: the sample reproduces; 60 random $N \le 3000$ match direct counting.
