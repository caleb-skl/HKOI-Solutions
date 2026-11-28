# I0912 - Hiring

Source: HKOI Judge — IOI 2009 "Hiring" (External Competitions / IOI). Time limit 1.000 s; memory limit 32 MB.

## Problem

There are N candidates; candidate i has a minimum salary S_i and a qualification Q_i. You have a budget W. Salaries must be proportional to qualification: if A and B are hired, A is paid exactly Q_A / Q_B times as much as B, and everyone must get at least their minimum. Hire as many workers as possible; among maximum-size hirings choose the cheapest; among those, the lexicographically smallest sorted list of indices.

Input: the first line gives N and W; each of the next N lines gives S_i and Q_i (1 <= N <= 500,000; 1 <= S_i, Q_i <= 20,000; 1 <= W <= 10^10). Output: the number hired, then their indices in increasing order.

## Samples

Input:

```
4 100
5 1000
10 100
8 10
20 1
```

Output:

```
2
2 3
```

(pay workers 2 and 3 a total of 88: rates must satisfy rho >= 10/100 and rho >= 8/10, so rho = 0.8 and the cost is 0.8 x (100 + 10).)

Input `3 4 / 1 2 / 1 3 / 1 3` gives output `3` and `1 2 3` (pay 1, 1.5, 1.5). Input `3 40 / 10 1 / 10 2 / 10 3` gives output `2` and `2 3` (cheapest pair: 25, against 30 and 40 for the other pairs).

## Answer

See `solution.py`. For a hired set A whose largest ratio S_i/Q_i is r, the cheapest legal pay is r x (sum of Q_i over A). A ratio-ordered sweep with a max-heap finds the maximum count K; a second sweep takes each candidate as the maximum-ratio member, combines it with the K-1 smallest Q values among cheaper candidates, and keeps the cheapest feasible set with the lexicographic tie-break. Verified on the samples and against brute force over subsets on hundreds of small cases (all three objective levels).

---
Statement summary based on the HKOI Judge task page. Copyright IOI organizer. Task used under fair use as a license was not specified.
