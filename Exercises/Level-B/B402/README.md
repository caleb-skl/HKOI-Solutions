# B402 — Inclusion Exclusion

Source: https://judge.hkoi.org/task/B402 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given two integers N and M, count the integers i with 1 ≤ i ≤ N that are not divisible by any prime factor of M. (For example, N = 20, M = 6 gives 7: 1, 5, 7, 11, 13, 17, 19.)

## Input

The input consists of one line containing two integers N and M.

## Output

Output one integer, the count.

## Samples

Sample 1 input:
```
20 6
```
Sample 1 output:
```
7
```

Sample 2 input:
```
20 9
```
Sample 2 output:
```
14
```

Sample 3 input:
```
1000000000000000000 1000000000
```
Sample 3 output:
```
400000000000000000
```

## Constraints

1 ≤ N, M ≤ 10^18.

## Notes

Only the DISTINCT prime factors of M matter. Factoring up to 10^18: trial division by all primes up to 10^6 leaves a remainder that is 1, prime, a prime square, or a product of two primes; a deterministic Miller–Rabin test and Pollard's rho resolve the remainder. M ≤ 10^18 has at most 15 distinct prime factors, so inclusion–exclusion runs over at most 2^15 subsets, each contributing ±⌊N / (product of the subset)⌋.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
