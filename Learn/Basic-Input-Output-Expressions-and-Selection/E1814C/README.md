# E1814C — Truncation and Floor (C++)

Source: https://judge.hkoi.org/task/E1814C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read a negative decimal number X that is not an integer. Output its truncation toward zero (in C++, int(X)) and its floor (floor(X) from <cmath>) on separate lines. For negative non-integers they differ: truncating −2.6 gives −2, while floor gives −3.

## Input

The input contains one negative decimal number X on one line.

## Output

Output two integer results on separate lines: the truncation of X toward zero, then the floor of X.

## Constraints

- -1,000,000.0 < X < 0.0
- X has at most 3 digits after the decimal point
- X is not a whole number

## Samples

### Sample 1

Input:
```
-3.7
```

Output:
```
-3
-4
```

### Sample 2

Input:
```
-0.4
```

Output:
```
0
-1
```

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
