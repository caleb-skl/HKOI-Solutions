# M1431 Comparing Game

Source: [HKOI Online Judge — M1431](https://judge.hkoi.org/task/M1431) · Interactive (standard input/output).

## Problem

n cards with distinct integers are placed in positions 1..n, hidden. A query `Q a b` asks whether the card at position a is larger than the card at position b; the judge replies 1 (yes) or 0 (no). Using at most ⌊1.5n⌋ queries, finish with `A x y`, where x is the position of the maximum card and y the position of the minimum card. (1 ≤ n ≤ 100.)

## Answer

[solution.cpp](solution.cpp). The classic pairing tournament: compare the pairs (1, 2), (3, 4), … — ⌊n/2⌋ queries. Each pair's winner is the only one of the two that can be the maximum, and each pair's loser the only one that can be the minimum (an unpaired card is a candidate for both). Then scan the ⌈n/2⌉ winners for the maximum and the ⌈n/2⌉ losers for the minimum. Total queries: ⌊n/2⌋ + 2(⌈n/2⌉ − 1) ≤ ⌊1.5n⌋.

Validated against a mock judge on 300 random permutations with n ≤ 100: always correct and never over the query limit.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test data) is licensed under the Creative Commons Attribution-ShareAlike 4.0 International licence.*
