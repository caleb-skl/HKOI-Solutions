# B110 — Sparse Table

Source: https://judge.hkoi.org/task/B110 · Time limit: 0.750 s · Memory limit: 256 MB

## Problem

Given an array of N integers, answer Q range-maximum queries. Only the first query (l_1, r_1) is given; the rest are generated online: l_i = min((l_{i-1} ⊕ ans_{i-1}) mod N, (r_{i-1} ⊕ ans_{i-1}) mod N) + 1 and r_i = max((l_{i-1} ⊕ ans_{i-1}) mod N, (r_{i-1} ⊕ ans_{i-1}) mod N) + 1, where ⊕ is bitwise XOR and ans_i is the answer to the i-th query (all indices 1-based).

## Input

The first line contains two integers N and Q. The second line contains N integers a_1, ..., a_N. The third line contains two integers l_1, r_1, the range of the first query.

## Output

Output Q lines, each containing the answer to one query.

## Samples

Sample 1 input:
```
5 3
3 1 4 2 5
2 4
```
Sample 1 output:
```
4
3
4
```

Sample 2 input:
```
7 5
8 11 24 18 4 9 6
5 7
```
Sample 2 output:
```
9
24
24
24
18
```

## Constraints

1 ≤ N ≤ 10^5; 1 ≤ Q ≤ 3 × 10^6; 1 ≤ a_i ≤ 10^6.

## Notes

The worked example on the page confirms the generation uses the previous query's 1-based l and r. An earlier sample version shown on some loads did not follow the stated generation rule (its third answers were wrong under the rule); the samples archived here are the version that repeated on consecutive loads and checks out by hand. A sparse table answers each maximum in O(1) after O(N log N) preprocessing, which the online generation forces (queries cannot be rearranged).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
