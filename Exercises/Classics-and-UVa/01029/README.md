# 01029 — N Collinear Planets

Source: https://judge.hkoi.org/task/01029 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

N planets orbit the Sun with periods P_1, …, P_N earth-years. Initially they are collinear, on the same side of the Sun. Find the first time t > 0 at which all the planets are again on a single line through the Sun (they may now be on different sides of the Sun).

## Input

The first line contains N (2 ≤ N ≤ 40000). The second line contains N positive integers P_i (1 ≤ P_i ≤ 40000), not all equal.

## Output

If t is an integer, output it alone. Otherwise output `M / N` — the fraction in lowest terms, with spaces around the `/`. It is guaranteed that the first meeting time does not exceed 40000 earth-years.

## Samples

Sample 1 input:
```
3
1 3 9
```
Sample 1 output:
```
9 / 4
```

Sample 2 input:
```
2
1 2
```
Sample 2 output:
```
1
```

## Constraints

2 ≤ N ≤ 40000; 1 ≤ P_i ≤ 40000; the P_i are not all equal; the first meeting time is at most 40000.

## Notes

Planet i is on the line through the Sun and planet 1 exactly when the relative angle is a multiple of π, i.e. when 2t(1/P_1 − 1/P_i) is an integer; the first such positive times for planet i are the multiples of P_1·P_i / (2|P_i − P_1|). All planets are on planet 1's line simultaneously at the least common multiple of these fractions, computed as (lcm of numerators) / (gcd of denominators) after reducing each fraction. Check on the samples: for (1, 3, 9) the two fractions are 3/4 and 9/16, whose lcm is 9/4; for (1, 2) the single fraction is 1. The Output section reuses the letter N for the fraction's denominator, although N already denotes the number of planets.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
