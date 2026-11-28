# E4017 — Change One Element

Source: https://judge.hkoi.org/task/E4017 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Update the element at a specified 1-based position P to a new value V, then print all N elements of the updated array on a single line separated by single spaces.

## Input

Line 1: N. Line 2: N space-separated integers. Line 3: two integers P (1-based position) and V (the new value).

## Output

Output the N integers of the updated array on a single line, separated by single spaces.

## Constraints

- 1 ≤ N ≤ 100
- Each integer is between -1,000,000 and 1,000,000
- 1 ≤ P ≤ N

## Samples

### Sample 1

Input:
```
4
10 20 30 40
2 99
```

Output:
```
10 99 30 40
```

### Sample 2

Input:
```
3
5 6 7
1 100
```

Output:
```
100 6 7
```

### Sample 3

Input:
```
3
5 6 7
3 -1
```

Output:
```
5 6 -1
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
