# E3811C — Read One Operation (C++)

Source: https://judge.hkoi.org/task/E3811C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied C++ program: a single line contains an integer operand A, an operator character op and an integer operand B, separated by single spaces. Read A, op and B into the declared variables a, op and b (the TODO region is `cin >> a >> op >> b;`), then the program outputs the three stored values on separate lines in that order.

## Input

One line containing an integer A, an operator character op and an integer B, separated by single spaces.

## Output

Three lines: A, then op, then B.

## Constraints

- -100 ≤ A, B ≤ 100
- op is exactly one of '+', '-', '*'

## Samples

### Sample 1

Input:
```
3 + 5
```

Output:
```
3
+
5
```

### Sample 2

Input:
```
-12 * 4
```

Output:
```
-12
*
4
```

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
