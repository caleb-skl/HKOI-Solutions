# M2513 Lucky Draw

Source: [HKOI Online Judge — M2513](https://judge.hkoi.org/task/M2513) · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The Lucky Draw has N players; player i starts with draw-number string S_i and balance 0. Q events follow in order:
- Type 1: a new player joins with the given string. Being the i-th event, the new player is numbered N + i (the event index, not a join counter).
- Type 2: a raffle with string X and prize V: every player already in the draw whose string has X as a prefix gains V.
- Type 3: output the current balance of player P.

A player never gains prizes from raffles before they joined.

## Input

First line: N; then N lines with the initial strings; then Q; then Q event lines: `1 S`, `2 X V`, or `3 P`.

## Output

One line per type-3 event: that player's balance.

## Samples

Input:
```
3
abc
zzzzz
a
7
2 ab 5
2 xyzxyz 3
2 a 42
2 zzz 10000
3 1
3 2
3 3
```
Output:
```
47
10000
42
```

Input:
```
2
apple
pineapple
6
2 pine 5
1 pinetree
3 2
3 4
2 apple 4
3 1
```
Output:
```
5
0
4
```

## Constraints

1 ≤ N, Q ≤ 10^5; 1 ≤ V_i ≤ 10^9; total length of all S_i and of all X_i each ≤ 10^6; lowercase letters; all S_i distinct. Subtasks (points): 11, 14, 18, 19, 7, 23, 8 — restricted by N = 1, small sizes, no joins, raffles before queries, a no-cross-prefix condition, and total length ≤ 3×10^5. A hidden subtask with no additional constraints and no marks must also be passed for Accepted.

## Answer

[solution.py](solution.py) — Sort all player strings once: the players whose string has prefix X are exactly a contiguous range [X, X + '{') of the sorted order. A raffle is a range add of V over that range (Fenwick tree, point queries). When a player joins, record as their base the current point value at their string — the total of all raffles they missed — so their balance is always (point value − base). Verified on both samples and against a direct simulation on 300 random cases.

---
*Statement summarised from the task page. Copyright Hong Kong Olympiad in Informatics Organizing Committee. This task statement (excluding test cases) is available under a Creative Commons Attribution-ShareAlike 4.0 International licence.*
