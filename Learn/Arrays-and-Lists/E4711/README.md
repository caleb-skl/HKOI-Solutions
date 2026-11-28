# E4711 — Weighted Total

Source: https://judge.hkoi.org/task/E4711 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given N items; item i has a quantity and a price. Compute the weighted total: the sum over all items of quantity[i] × price[i] (0-based indices).

## Input

Line 1: N. Line 2: N integers, the quantities. Line 3: N integers, the prices.

## Output

Print a single integer: the weighted total.

## Constraints

- 1 ≤ N ≤ 100
- 0 ≤ quantity[i] ≤ 1,000
- 0 ≤ price[i] ≤ 1,000

## Samples

### Sample 1

Input:
```
3
5 2 10
100 500 50
```

Output:
```
2000
```

### Sample 2

Input:
```
4
0 3 2 5
100 20 0 4
```

Output:
```
80
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
