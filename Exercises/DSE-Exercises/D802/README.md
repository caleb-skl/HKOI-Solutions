# D802 — Bubble sort

Source: https://judge.hkoi.org/task/D802 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Bubble sort repeatedly steps through the list, compares adjacent elements and swaps them if they are in the wrong order, until the list is sorted (pseudocode: for i = 0 to N − 2, for j = 0 to N − i − 2, if A[j] > A[j + 1] swap them). Sort the array in ascending order if the flag A is 0, or descending order if A is 1, and output the number of swaps made. The swap count equals the number of inverted pairs, so the archived program counts pairs with a Fenwick tree instead of simulating the O(N²) sort. (The statement says the integers "may not be the same", yet Sample 2 contains repeated values; the pair-count handles duplicates correctly because equal elements are never swapped.)

## Input

Line 1: N and the order flag (0 = ascending, 1 = descending). Line 2: N integers.

## Output

Output the number of swaps made by the bubble sort algorithm.

## Constraints

- 1 ≤ N ≤ 100000
- -10^9 ≤ A_i ≤ 10^9

## Samples

### Sample 1

Input:
```
5 1
7 2 -3 0 1
```

Output:
```
3
```

### Sample 2

Input:
```
6 0
4 4 5 5 5 3
```

Output:
```
5
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
