# PC2413 Card Battle

Source: CityU-HKSC group, PC2413. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2413 — standard I/O. Limits: 1 s, 256 MB.

## Problem

Alice (cards $A_1..A_N$) and Bob ($B_1..B_M$) battle for $N \times M$ rounds; in each round Alice shows her next card cyclically and Bob his, the larger strength wins the round (equal strengths draw). Output the numbers of Alice wins, Bob wins and draws. $N, M \le 10^5$, so the round count reaches $10^{10}$.

Samples: $A = [1,2,3]$, $B = [2,2,3,1]$ → 4 / 4 / 4; $A = [3,1,4,1]$, $B = [5,9,2,6,5,3]$ → 4 / 20 / 0.

## Answer

In round $t$ (0-based) the pair is $(A_{t \bmod N}, B_{t \bmod M})$. With $g = \gcd(N, M)$, the pair $(i, j)$ occurs iff $i \equiv j \pmod g$, and then exactly $g$ times over the $NM$ rounds. Group both decks by index residue mod $g$; within each class count pairs $a > b$, $a < b$, $a = b$ by sorting one side and binary-searching for each element of the other; multiply the totals by $g$.

Verification: both samples reproduce; 50 random small decks match direct simulation of all $NM$ rounds.
