# E1116C — Large Integer Input (C++)

Source: https://judge.hkoi.org/task/E1116C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Write a C++ program that reads a single large integer from the input and outputs that integer plus one. The integer may be too large to fit in an ordinary 32-bit `int`. Use a 64-bit integer type.

## Input

The input consists of a single line containing one integer n.

## Output

Output the value of n + 1, followed by a single line break.

## Constraints

- -10^18 ≤ n ≤ 10^18
- Submit a C++ program for this task.
- Use a 64-bit integer type (long long) to store the input.

## Samples

### Sample 1

Input:
```
123456789012345
```

Output:
```
123456789012346
```

### Sample 2

Input:
```
-987654321098765
```

Output:
```
-987654321098764
```

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
