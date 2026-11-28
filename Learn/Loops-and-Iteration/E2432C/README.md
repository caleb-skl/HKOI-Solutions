# E2432C — Subtract Until Negative (C++)

Source: https://judge.hkoi.org/task/E2432C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the program: read a value x, then repeatedly read a new integer and subtract it from x until x becomes negative. After the loop, print x.

## Input

At least two lines: the first line is the initial value x; the following lines are integers to subtract, one per line, until x becomes negative.

## Output

Output the final value of x.

## Constraints

- 0 ≤ x ≤ 100
- 1 ≤ each value to subtract ≤ 100
- The final value of x is at least −100

## Samples

### Sample 1

Input:
```
10
3
4
5
```

Output:
```
-2
```

### Sample 2

Input:
```
0
7
```

Output:
```
-7
```

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
