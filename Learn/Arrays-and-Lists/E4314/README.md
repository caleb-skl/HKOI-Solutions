# E4314 — Multiple Point Updates

Source: https://judge.hkoi.org/task/E4314 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers and Q updates, each giving a 1-based position P and a new value X, set the element at position P to X for each update in order (a later update to the same position overwrites an earlier one). After all updates, output the final sequence.

## Input

Line 1: N. Line 2: N space-separated integers A1..AN. Line 3: Q. Then Q lines, each with P and X.

## Output

Output the final sequence on a single line, separated by single spaces.

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- 1 ≤ Q ≤ 100
- 1 ≤ P ≤ N and -1,000,000 ≤ X ≤ 1,000,000 for each update

## Samples

### Sample 1

Input:
```
5
5 10 15 20 25
2
2 20
4 0
```

Output:
```
5 20 15 0 25
```

### Sample 2

Input:
```
1
7
1
1 100
```

Output:
```
100
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
