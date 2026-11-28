# E4013C — Add a Value (C++)

Source: https://judge.hkoi.org/task/E4013C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied C++ program to append a new integer to an existing logical sequence in a fixed-capacity array: in the TODO region, store `extra` at index n of `values` and increase the logical length n by 1. The program then prints the updated sequence.

## Input

Line 1: N (1 to 99). Line 2: N space-separated integers. Line 3: one extra integer.

## Output

Output the N+1 integers of the updated array separated by single spaces on a single line.

## Constraints

- 1 ≤ N ≤ 99
- Each integer is between -1,000,000 and 1,000,000

## Samples

### Sample 1

Input:
```
3
10 20 30
40
```

Output:
```
10 20 30 40
```

### Sample 2

Input:
```
1
5
-8
```

Output:
```
5 -8
```

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
