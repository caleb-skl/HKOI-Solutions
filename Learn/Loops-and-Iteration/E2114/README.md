# E2114 — Count Down

Source: https://judge.hkoi.org/task/E2114 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Run-the-program task: the judge gives the program below and asks for its output on the test inputs. The program reads n and prints each integer from n down to 1, one per line (nothing when n = 0):

```python
n = int(input())
for x in range(n, 0, -1):
    print(x)
```

## Input

The input contains one integer n.

## Output

Each integer from n down to 1, one per line; empty output if n = 0.

## Constraints

- 0 ≤ n ≤ 100

## Samples

### Sample 1

Input:
```
4
```

Output:
```
4
3
2
1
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
