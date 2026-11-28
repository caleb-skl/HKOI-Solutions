# C302 — Secret Array II

Source: https://judge.hkoi.org/task/C302 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Construct a permutation A of length N such that no two consecutive elements sum to a prime number: A_i + A_{i+1} must not be prime for all 1 ≤ i ≤ N − 1. Output any such permutation, or -1 if it is impossible.

## Input

The first and only line contains a single integer N.

## Output

If it is impossible, output -1. Otherwise, output N integers on one line: the permutation.

## Samples

Sample 1 input:
```
6
```
Sample 1 output:
```
5 1 3 6 2 4
```

Sample 2 input:
```
3
```
Sample 2 output:
```
-1
```

## Constraints

2 ≤ N ≤ 10^5.

## Notes

Impossible for N ≤ 4 (for N = 4 the only non-prime adjacent pairs are 1–3 and 2–4, which cannot form a path through all four numbers; N = 2 and N = 3 are similar). For N ≥ 5: list the even numbers first, then the odd numbers. Even + even and odd + odd sums are even and at least 4, hence composite. The only mixed pair is the largest even E and the first odd o*: choosing o* ∈ {1, 3, 5} with E + o* divisible by 3 makes that sum composite as well.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
