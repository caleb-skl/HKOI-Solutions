# E2113 — From A to B

Source: https://judge.hkoi.org/task/E2113 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Run-the-program task: the judge gives the program below and asks for its output on the test inputs. The program reads A and B and prints each integer from A through B, one per line (nothing when A > B):

```python
a, b = map(int, input().split())
for x in range(a, b + 1):
    print(x)
```

## Input

The input contains two integers A and B, separated by a space.

## Output

Each integer from A through B, one per line; empty output if A > B.

## Constraints

- 0 ≤ A, B ≤ 100

## Samples

### Sample 1

Input:
```
5 8
```

Output:
```
5
6
7
8
```

### Sample 2

Input:
```
5 2
```

Output:
```
(empty)
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
