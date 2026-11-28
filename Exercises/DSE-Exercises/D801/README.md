# D801 — Binary search

Source: https://judge.hkoi.org/task/D801 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an array A of size N, sorted in ascending order, answer Q queries: does a given number exist in the array? Binary search compares the target with the middle element and eliminates the half in which the target cannot lie, giving O(log N) per query. The statement's pseudocode: mid = (left + right) / 2; if A[mid] == target return True; else if left == right return False; else if A[mid] < target search (mid + 1, right); else search (left, mid - 1).

## Input

Line 1: N and Q. Line 2: N integers, the sorted array. Line 3: Q integers, the queries.

## Output

For each query, output "Yes" if the number exists in the array, otherwise "No", each on a separate line.

## Constraints

- 1 ≤ N ≤ 100000
- 1 ≤ Q ≤ 100000
- -10^9 ≤ A_i, Q_i ≤ 10^9

## Samples

### Sample 1

Input:
```
5 6
1 3 5 7 9
3 2 8 9 12 1
```

Output:
```
Yes
No
No
Yes
No
Yes
```

### Sample 2

Input:
```
4 4
-12 -5 0 6
9 0 -12 7
```

Output:
```
No
Yes
Yes
No
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
