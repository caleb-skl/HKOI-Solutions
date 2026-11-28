# E4231 — First and Last Matching Positions

Source: https://judge.hkoi.org/task/E4231 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

DEBUG task: find the first and last 1-based positions where the target T occurs in the sequence (−1 −1 if it never occurs). The supplied program has exactly two faults inside the DEBUG region: `if first != -1:` can never set first (it starts at −1; it must be `if first == -1:`), and the `break` stops the scan after the first match so last is never updated. The corrected program below fixes both.

## Input

Line 1: N. Line 2: N space-separated integers A1..AN. Line 3: the target T.

## Output

Output two space-separated integers: the first and last 1-based positions of T, or −1 −1 if it does not appear.

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- -1,000,000 ≤ T ≤ 1,000,000

## Samples

### Sample 1

Input:
```
8
5 2 5 9 2 5 4 5
5
```

Output:
```
1 8
```

### Sample 2

Input:
```
4
-1 0 1 2
7
```

Output:
```
-1 -1
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
