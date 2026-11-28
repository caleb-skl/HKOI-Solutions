# E1883C — Four Ways to Round to an Integer (C++)

Source: https://judge.hkoi.org/task/E1883C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read a decimal number X whose fractional part is exactly .5. Compute four whole-number results using <cmath>, cast each to an integer, and output each on a separate line, in this order: round(X) (half away from zero), trunc(X), floor(X), ceil(X).

## Input

The input contains one decimal number X on one line, written with exactly one digit after the decimal point, and that digit is 5.

## Output

Output four integer lines in the order round, trunc, floor, ceil.

## Constraints

- -1,000,000.0 < X < 1,000,000.0
- X is exactly halfway between two consecutive integers

## Samples

### Sample 1

Input:
```
2.5
```

Output:
```
3
2
2
3
```

### Sample 2

Input:
```
-2.5
```

Output:
```
-3
-2
-3
-2
```

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
