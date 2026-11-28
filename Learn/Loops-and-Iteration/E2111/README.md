# E2111 — Count Up to N

Source: https://judge.hkoi.org/task/E2111 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Run-the-program task: the judge gives the program below and asks for its output on the test inputs. The program reads n and prints each integer from 1 through n, one per line (nothing when n = 0):

```python
n = int(input())
for x in range(1, n + 1):
    print(x)
```

## Input

The input contains one integer n.

## Output

Each integer from 1 through n, one per line; empty output if n = 0.

## Constraints

- 0 ≤ n ≤ 100

## Samples

### Sample 1

Input:
```
5
```

Output:
```
1
2
3
4
5
```

### Sample 2

Input:
```
0
```

Output:
```
(empty)
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
