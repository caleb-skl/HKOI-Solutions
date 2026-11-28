# B102 — Disjoint Set Union

Source: https://judge.hkoi.org/task/B102 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A disjoint set union (DSU) stores a collection of disjoint sets, initially one set per person. Operations: UNION x y — merge the sets containing x and y; ASK x y — report whether x and y are in the same set.

## Input

The first line contains two integers N and Q, the number of people and the number of operations. Each of the following Q lines contains one operation, with 1 ≤ x, y ≤ N.

## Output

For each ASK operation, print YES if x and y are in the same set, otherwise print NO.

## Samples

Sample 1 input:
```
5 5
UNION 1 2
UNION 2 3
ASK 1 3
ASK 1 4
UNION 4 5
```
Sample 1 output:
```
YES
NO
```

Sample 2 input:
```
10 7
UNION 1 2
UNION 3 4
UNION 2 3
ASK 1 4
UNION 5 6
ASK 5 1
ASK 6 5
```
Sample 2 output:
```
YES
NO
YES
```

## Constraints

1 ≤ N ≤ 10^5; 1 ≤ Q ≤ 10^5.

## Notes

Union by size plus path halving gives near-constant amortised operations.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
