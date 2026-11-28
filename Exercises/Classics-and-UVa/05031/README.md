# 05031 — Waring's Problem

Source: https://judge.hkoi.org/task/05031 · Time limit: 4.000 s · Memory limit: 256 MB

## Problem

In 1770, a French mathematician Lagrange proved that every positive integer can be written as the sum of four squares of integers. For instance, 28 = 5^2 + 1^2 + 1^2 + 1^2 and 240 = 14^2 + 6^2 + 2^2 + 2^2. Another mathematician Waring then conjectured that similar result may hold not only for squares, but also for higher powers. However, a larger number of such powers may be required. For example, the number 78 may be decomposed into 5 cubes by the equation 78 = 3^3 + 3^3 + 2^3 + 2^3 + 2^3.

Now you are asked to write a program to determine whether a positive integer N can be decomposed into the sum of K non-negative integers raised to their M-th powers.

## Input

The input contains three positive integers N, K and M. You may assume that N is never greater than 100000, K is never greater than 10 and M is never greater than 15.

## Output

If N can be decomposed into the sum of K non-negative integers raised to their M-th powers, your output should contain a line of exactly K non-negative integers x1, x2, …, xK such that N = x1^M + x2^M + ⋯ + xK^M. Adjacent integers must be separated by a space in the output. If N cannot be decomposed into the sum of K non-negative integers raised to their M-th powers, you should output NO SOLUTION.

## Samples

Sample 1 input:
```
240 4 2
```
Sample 1 output:
```
14 6 2 2
```

Sample 2 input:
```
31 2 2
```
Sample 2 output:
```
NO SOLUTION
```

## Constraints

N ≤ 100000, K ≤ 10, M ≤ 15.

## Notes

The archived program precomputes, for each k ≤ K and each base bound b, the set of sums achievable with exactly k M-th powers using bases at most b (as bitsets), then reconstructs one decomposition greedily; the case M = 1 is trivial (N followed by zeros). The judge page also appeared in a variant with time limit 1.000 s and two extra samples whose printed K did not match the number of output terms (31 3 2 → "5 2 1 1" and 33 4 2 → "4 4 1" — the arithmetic fits only with the K values swapped); the version above is the one seen on the later, stable loads. The Output section's sentence "If there are more than one solution," is truncated on the page.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
