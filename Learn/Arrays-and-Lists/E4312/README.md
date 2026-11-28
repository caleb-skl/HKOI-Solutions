# E4312 — Delete One Element Manually

Source: https://judge.hkoi.org/task/E4312 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied program: delete the element at 1-based position P by shifting the elements after it one place left to fill the gap, and decrease the logical length by one — without using a built-in deletion operation or creating another list. The TODO region shifts values[i] = values[i+1] for i from p−1 upward, then reduces n by 1; the provided loop then prints the first n values.

## Input

Line 1: N. Line 2: N space-separated integers. Line 3: P, the 1-based position to delete.

## Output

Output the resulting sequence on a single line, separated by single spaces (an empty line if it becomes empty).

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- 1 ≤ P ≤ N

## Samples

### Sample 1

Input:
```
5
5 2 8 4 9
3
```

Output:
```
5 2 4 9
```

### Sample 2

Input:
```
1
42
1
```

Output:
```
(empty line)
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
