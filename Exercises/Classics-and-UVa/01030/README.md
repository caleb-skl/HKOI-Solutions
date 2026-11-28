# 01030 — The Josephus Problem

Source: https://judge.hkoi.org/task/01030 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

N soldiers numbered 1 to N stand in a circle in clockwise order. Soldier 1 holds a sword. In each round, the soldier holding the sword kills the soldier on his left, who is removed from the circle, and then passes the sword to the soldier now standing on his left. This continues until one soldier — the survivor — remains. List the soldiers in the order they are executed, and the survivor.

## Input

The input consists of exactly one integer N (2 ≤ N ≤ 1000).

## Output

Two lines: the first contains the N − 1 executed soldiers in execution order, separated by spaces; the second contains the survivor's number.

## Samples

Sample 1 input:
```
5
```
Sample 1 output:
```
2 4 1 5
3
```

## Constraints

2 ≤ N ≤ 1000. (Credits: TSE Chi Yung, 2003-03-14.)

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
