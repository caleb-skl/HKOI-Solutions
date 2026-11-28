# B400 — Modular Inverse

Source: https://judge.hkoi.org/task/B400 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an integer a with 1 ≤ a < 10^9 + 7, find the modular inverse of a modulo 10^9 + 7: an integer b with a × b ≡ 1 (mod 10^9 + 7). (The page lists a prerequisite task, "20374 - Big Mod".)

## Input

The input consists of one line containing an integer a.

## Output

Output the modular inverse of a modulo 10^9 + 7.

## Samples

Sample 1 input:
```
1
```
Sample 1 output:
```
1
```

Sample 2 input:
```
2
```
Sample 2 output:
```
500000004
```

Sample 3 input:
```
3
```
Sample 3 output:
```
333333336
```

Sample 4 input:
```
123456789
```
Sample 4 output:
```
18633540
```

## Constraints

1 ≤ a < 10^9 + 7.

## Notes

10^9 + 7 is prime and a is not a multiple of it, so Fermat's little theorem applies (equivalently, the extended Euclidean algorithm gives the same result).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
