# E2112 — From 0 to N - 1

Source: https://judge.hkoi.org/task/E2112 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Run-the-program task: the judge gives the program below and asks for its output on the test inputs. The program reads n and prints each integer from 0 through n − 1, one per line (nothing when n = 0):

```python
n = int(input())
for x in range(n):
    print(x)
```

## Input

The input contains one integer n.

## Output

Each integer from 0 through n − 1, one per line; empty output if n = 0.

## Constraints

- 0 ≤ n ≤ 100

## Samples

### Sample 1

Input:
```
3
```

Output:
```
0
1
2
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
