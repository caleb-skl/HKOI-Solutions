# E2411P — While Loop (Python)

Source: https://judge.hkoi.org/task/E2411P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

DEBUG task: the supplied program should print the integers from N down to 1, each on its own line, using a while loop — but the loop body never changes `value`, so it never terminates. The fix inside the DEBUG region is to decrement `value` each iteration.

## Input

The input consists of a single integer N.

## Output

Output N lines: the values N, N−1, ..., 1.

## Constraints

- 1 ≤ N ≤ 20

## Samples

### Sample 1

Input:
```
5
```

Output:
```
5
4
3
2
1
```

### Sample 2

Input:
```
1
```

Output:
```
1
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
