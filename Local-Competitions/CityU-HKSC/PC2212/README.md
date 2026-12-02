# PC2212 Jordon and Upgrade

Source: CityU-HKSC group, PC2212. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2212 — standard I/O. Limits: 1 s, 256 MB.

## Problem

Each of $N$ weapons ($N \le 10^5$) is a lowercase string of length at most 20. Two weapons are the same type iff their strings are anagrams of each other. Jordon upgrades exactly one pair of same-type weapons; count the unordered pairs he could choose.

Sample: loop / polo / pool (one anagram class of 3 → 3 pairs), coronavirus / carnivorous (1 pair), easy (alone) → 4.

## Answer

Group the strings by their sorted-letter key in a hash map and sum $\binom{cnt}{2}$ over the classes (64-bit).

Note: the page's subtask table lists only 10 + 25 + 25 = 60 points; no fourth subtask is rendered. This does not affect the solution.

Verification: the sample reproduces; 30 random small cases match pairwise brute force.
