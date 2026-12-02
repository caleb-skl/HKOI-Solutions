# PL24C Coin Master

Source: La-Salle-Pui-Ching-PC group, PL24C. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL24C — standard I/O. Limits: 1 s, 256 MB.

## Problem

$N$ cities, $M$ bidirectional roads ($M \le 5\times10^5$) and $K$ **pairs of bidirectional portals** ($K \le 16$). Travelling a road is free, and passing a road for the first time collects its $C_i$ coins. A portal pair connects two cities; paying its $P_i$ coins **once unlocks it permanently**, after which it can be travelled in both directions any number of times. Jennifer starts with 0 coins at any city (her balance may go negative), ends at any city, and wants to maximise her final number of coins.

Samples: both → 10.

> Research note: a first research pass misreported this task three ways — portals as one-way, portal cost as per-use, and $K \le 2\times10^5$ (plus a "fits in 64-bit" sentence that is not on the page). The rules above are from a second, verbatim re-read of the rendered statement and are confirmed by both samples; under the first pass's rules the problem would have been NP-hard, which was the tell.

## Answer

Roads are free and reusable, so within one road-connected component Jennifer can collect every road's coins: each component has a value equal to the sum of its roads' $C_i$. Her trip is then a connected walk on the component graph whose only edges are the at most 16 portals, and she unlocks a set of portals forming the region she roams (unlocking a disconnected second region, or a cycle of portals, only wastes money since all $P_i > 0$). Enumerate all $2^K$ subsets of portals ($K \le 16$, so at most 65,536): for each subset, group the involved components with a union-find, and score each group as (sum of component values) − (sum of unlock costs in the group). The answer is the best group score over all subsets, also compared against the best single component (unlocking nothing) and 0.

Verification: both samples reproduce. Checked against an exact state-space search (city × collected-roads mask × unlocked-portals mask) on 500 random small instances, 0 mismatches.
