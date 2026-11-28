# C303 — Gift Distribution II

Source: https://judge.hkoi.org/task/C303 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Bob has N candy bags; the i-th bag contains i candies, for 1 ≤ i ≤ N. He wants to gift some of the bags to Alice and all the others to Carlos, so that both receive the same total number of candies. A bag cannot be split. Decide which bags Alice gets; output any valid choice, or -1 if it is impossible.

## Input

The first and only line contains a single integer N, the number of candy bags.

## Output

If it is impossible, output -1. Otherwise, output an integer K on the first line (the number of bags gifted to Alice), then K integers on the second line: the indices of those bags, in any order.

## Samples

Sample 1 input:
```
4
```
Sample 1 output:
```
2
1 4
```

Sample 2 input:
```
2
```
Sample 2 output:
```
-1
```

## Constraints

1 ≤ N ≤ 10^5.

## Notes

The total 1 + 2 + ... + N = N(N+1)/2 must be even, which holds exactly when N ≡ 0 or 3 (mod 4). For N ≡ 0 (mod 4), pair i with N + 1 − i (each pair sums to N + 1); there are N/2 pairs, an even count, so half the pairs go to Alice. For N ≡ 3 (mod 4), first give bags 1 and 2 to Alice and bag 3 to Carlos (1 + 2 = 3), then pair up the remaining bags 4..N the same way.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
