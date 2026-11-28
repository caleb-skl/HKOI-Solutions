# E4831C — Array Capacity Check (C++)

Source: https://judge.hkoi.org/task/E4831C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

DEBUG task (C++): a fixed-capacity array int values[100] holds at most 100 integers (indices 0–99). The program reads the current logical length N, the N stored values and a new integer X. If the array is full (N = 100) it must output "Full" without writing X; otherwise it appends X at index N, increases the length to N+1, and outputs all values on one line. The bug is the capacity check `if (N <= 100)`, which writes values[100] out of bounds when N = 100; the fix inside the DEBUG region is `if (N < 100)`.

## Input

Line 1: N, the current logical length (0 ≤ N ≤ 100). Line 2: N space-separated integers (empty if N = 0). Line 3: X, the new value to append.

## Output

If N = 100, output "Full" on a single line. Otherwise output all N+1 integers of the enlarged array on a single line, separated by single spaces.

## Constraints

- 0 ≤ N ≤ 100
- -1,000,000 ≤ each stored value and X ≤ 1,000,000

## Samples

### Sample 1

Input:
```
2
7 -3
10
```

Output:
```
7 -3 10
```

### Sample 2

Input:
```
0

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
