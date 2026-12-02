# T012 Stamp

Source: HKOI judge, Team Formation Test (judge.hkoi.org/task/T012). (The problem statement is © HKOI, CC BY-SA 4.0.)

## Problem

Stamp denominations are $1, $2, $3, $4, $8, $10, $13, $20, $25, $31, $40, $50, $100, $200, $240, $480, $500. An envelope already carries N ≤ 30 old stamps and must end up showing stamps totalling exactly M ≤ 20,000 in the "normal" way: the visible stamps must form a minimum-count representation of M. Old stamps may be kept or covered by new stamps (and new stamps may be added); minimise the number of new stamps. A solution always exists.

Sample: M = 15, old stamps $1 and $2 → 1 (keep the $2, cover the $1 with a $13).

## Answer

Let f[x] be the minimum number of stamps summing to x (unbounded coin DP) and K = f[M]. A subset S of old stamps can be the kept set of some minimum representation iff f[M − sum(S)] + |S| = K: the remainder must make up the rest with exactly f of its own value, because the total coin count is forced to be minimal on both sides. A subset-sum DP over the old stamps tracks, for each achievable sum, the bitmask of achievable subset sizes (the exact size matters, not just the maximum — keeping only the largest subset per sum gives wrong answers, e.g. M = 50 with old stamps {10, 500, 40, 50, 31}, where the size-1 subset {50} works but the size-2 subset {10, 40} with the same sum does not). The answer is K − (largest keepable |S|).

Validation: the sample reproduces, and 150 random small cases match direct enumeration of all minimum-count representations and their overlaps with the old stamps. Nothing was submitted to the judge; solutions are written and tested locally only.
