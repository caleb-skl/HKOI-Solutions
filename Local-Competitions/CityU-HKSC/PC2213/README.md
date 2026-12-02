# PC2213 Jordon and Door Guard

Source: CityU-HKSC group, PC2213. (The problem statement is © CityU Hong Kong Secondary School Coding Challenge. Hosted with permission.)
Problem page: https://judge.hkoi.org/task/PC2213 — standard I/O. Limits: 1 s, 256 MB.

## Problem

Given $N$ ($10 \le N \le 10^{18}$), use its decimal digits to form two integers and minimise their sum. The statement never says so outright, but the sample forces every digit to be used exactly once (otherwise 9408 could give $4 + 0 = 4$). A number may consist entirely of zeros — the statement's own example turns 1000 into $1 + 000 = 1$ — otherwise it may not have a leading zero.

Sample: $9408 \to 49 + 80 = 129$.

## Answer

Two cases. (i) One number is all zeros (possible iff $N$ has a zero digit): the other number then holds all the non-zero digits — extra zeros would only lengthen it — arranged ascending, and that number is the sum. (ii) Both numbers have a non-zero leading digit: for each split of the digit count into two lengths, the two leading places are the only constrained places, so every feasible ordered pair of leading digits is tried and the remaining digits are paired largest-digit with smallest-place (rearrangement inequality), which is optimal for the unconstrained remainder. The minimum over all splits and pairs wins. Intermediate values use `__int128`.

Verification: the sample and the statement's 1000 example reproduce; 36 cases (including 5050, 1002, 7000 and random numbers of up to 7 digits) match brute force over all digit permutations and split points.
