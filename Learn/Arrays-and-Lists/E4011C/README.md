# E4011C — Store One-Line Input (C++)

Source: https://judge.hkoi.org/task/E4011C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied C++ program to store a sequence of N integers in a fixed-capacity array and print them. In the TODO region, declare a built-in array with capacity 100 named `values` and read the N integers into indices 0 through n−1; the provided printing loop then outputs the stored values.

## Input

Line 1: N (1 to 100). Line 2: N space-separated integers.

## Output

Output the first N stored integers in their original order on a single line, separated by single spaces.

## Constraints

- 1 ≤ N ≤ 100
- Each integer is between -1,000,000 and 1,000,000

## Samples

### Sample 1

Input:
```
4
-8 0 15 6
```

Output:
```
-8 0 15 6
```

### Sample 2

Input:
```
1
42
```

Output:
```
42
```

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
