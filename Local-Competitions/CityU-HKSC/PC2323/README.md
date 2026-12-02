# PC2323 Hexguesser

Source: CityU-HKSC group, PC2323. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2323 — standard I/O. Limits: 1 s, 256 MB.

## Problem

Bob's secret is a multiset of 6 letters from `a`–`f`. $N$ guess–response pairs are given; $Q$ queries each ask, for the pairs in $[L_i, R_i]$ only, how many of Bob's letters can be deduced — or $-1$ if no secret is consistent with those pairs ($N, Q \le 10^5$).

The marking rule is not stated formally; the statement's worked example pins it down: for each letter $c$, the number of `o` marks on guessed $c$'s equals $\min(\text{count of } c \text{ guessed}, \text{count of } c \text{ in the secret})$. (Sample 2's printed explanation names a multiset `abcddf` that satisfies neither pair — the printed output $-1$ is correct.)

Samples: pairs (aabbcc, oxoxox) and (dddeee, ooxxxx) give 3 for $[1,1]$ and 6 for $[1,2]$.

## Answer

For one pair and letter $c$, with $g$ guessed and $o$ marked: if $o < g$ the secret contains exactly $o$ copies of $c$; if $o = g$ it contains at least $o$. Over an interval the letters are independent except for the total 6: lower bounds combine by maximum, exact values must all agree (else $-1$). With $\mathrm{lo}_c, \mathrm{hi}_c$ the combined bounds, the interval is feasible iff $\sum \mathrm{lo} \le 6 \le \sum \mathrm{hi}$, and the deduced count is $\sum_c \max(\mathrm{lo}_c, 6 - \sum_{c' \ne c} \mathrm{hi}_{c'})$. Range maxima/minima per letter are answered with sparse tables, $O(1)$ per letter per query.

Verification: both samples reproduce; 40 random pair sets with random intervals match brute force over all 462 possible secrets.
