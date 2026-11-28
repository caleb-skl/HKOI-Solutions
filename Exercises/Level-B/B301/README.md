# B301 — Jumper

Source: https://judge.hkoi.org/task/B301 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are n buildings in a line, building i having height h_i. Starting at building 1 and finishing at building n, from building i you may jump to any building j with i < j ≤ i + k, at cost |h_i − h_j|. Find the minimum total cost to reach the last building.

## Input

The first line contains two integers n and k. The second line contains n integers h_1, ..., h_n.

## Output

Output one integer, the minimum total cost.

## Samples

Sample 1 input:
```
5 2
1 4 6 2 3
```
Sample 1 output:
```
6
```

Sample 2 input:
```
7 3
1 10 10 1 10 10 1
```
Sample 2 output:
```
0
```

## Constraints

1 ≤ n ≤ 10^5; 1 ≤ k ≤ n; 1 ≤ h_i ≤ 10^9.

## Notes

Splitting |h_i − h_j| by the order of the heights turns the transition into two range-minimum queries over height ranks: dp[j] = h_j + min(dp[i] − h[i]) over window buildings no taller than h_j, or −h_j + min(dp[i] + h[i]) over window buildings at least as tall. A segment tree over compressed heights with lazy multisets per rank maintains the sliding window in O(log n) per building; a naive O(nk) scan is too slow when k is large.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
