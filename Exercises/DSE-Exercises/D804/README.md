# D804 — Selection Sort

Source: https://judge.hkoi.org/task/D804 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Selection sort divides the list into a sorted part (built from the left) and an unsorted part. Each iteration finds the smallest element in the unsorted part, swaps it with the leftmost unsorted element (swapping an element with itself if it is already in place), and moves the boundary one step right. For [5, 1, 3, 2, 4] the iterations give [1, 5, 3, 2, 4], [1, 2, 3, 5, 4], [1, 2, 3, 5, 4], [1, 2, 3, 4, 5]. Output the whole array after each iteration.

## Input

Line 1: N. Line 2: N integers.

## Output

Output N − 1 lines, each containing the full array after that iteration of selection sort, elements separated by spaces.

## Constraints

- 1 ≤ N ≤ 100
- -10^9 ≤ A_i ≤ 10^9

## Samples

### Sample 1

Input:
```
4
5 2 7 3
```

Output:
```
2 5 7 3
2 3 7 5
2 3 5 7
```

### Sample 2

Input:
```
5
5 1 3 2 4
```

Output:
```
1 5 3 2 4
1 2 3 5 4
1 2 3 5 4
1 2 3 4 5
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
