# PL24B Big Mod

Source: La-Salle-Pui-Ching-PC group, PL24B. (The problem statement is © La Salle-Pui Ching Programming Challenge.)
Problem page: https://judge.hkoi.org/task/PL24B — standard I/O. Limits: 0.5 s, 256 MB.

## Problem

Given $N$ cards with values $A_i$ ($2 \le N \le 10^5$, $1 \le A_i \le 10^9$), print the maximum of $A_i \bmod A_j$ over pairs of distinct cards. (The description says the two indices need not be distinct while the output section says $i \ne j$; it makes no numerical difference, as shown below.)

Sample: `[3, 1, 4, 1, 5, 9]` → 5.

## Answer

The answer is simply the largest value that is strictly smaller than the maximum value (or 0 if all values are equal). Let $M$ be the maximum value and $L$ that runner-up value. $L$ is achieved by $L \bmod M = L$ using two distinct cards. No pair does better: if $A_i < A_j$ the remainder is $A_i \le L$; if $A_i \ge A_j$ the remainder is $< A_j \le M$, and if additionally the remainder exceeded $L$ then $A_j > L$ would force $A_j = M$, hence $A_i = M$ and remainder 0 — contradiction; the remaining case $A_i < M$ gives remainder $\le A_i \le L$. A single linear scan tracking the top two distinct values suffices.

Verification: the sample reproduces ($5 \bmod 9 = 5$). The closed form was checked against brute force over all pairs on 2,000 random arrays, 0 mismatches.
