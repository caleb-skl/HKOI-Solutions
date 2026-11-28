# E4014C — Traverse Stored Values (C++)

Source: https://judge.hkoi.org/task/E4014C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Write a complete C++ program to store a sequence of N integers and traverse it, outputting each zero-based index and its stored value, separated by a single space on its own line. Declare `int values[100]`, read the N integers into indices 0 to n−1, then traverse from index 0 to n−1.

## Input

Line 1: N. Line 2: N space-separated integers.

## Output

Output N lines: the zero-based index i and values[i], separated by a single space.

## Constraints

- 1 ≤ N ≤ 100
- Each integer is between -1,000,000 and 1,000,000

## Samples

### Sample 1

Input:
```
4
6 -1 8 0
```

Output:
```
0 6
1 -1
2 8
3 0
```

### Sample 2

Input:
```
1
42
```

Output:
```
0 42
```

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
