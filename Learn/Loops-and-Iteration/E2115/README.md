# E2115 — Multiples of K

Source: https://judge.hkoi.org/task/E2115 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Run-the-program task: the judge gives the program below and asks for its output on the test inputs. The program reads N then K and prints each multiple of K from 1 through N, one per line:

```python
n = int(input())
k = int(input())
for x in range(1, n + 1):
    if x % k == 0:
        print(x)
```

## Input

The input contains two integers: N on the first line and K on the second line.

## Output

Each multiple of K from 1 through N, one per line; empty output if there are none.

## Constraints

- 1 ≤ N ≤ 100
- 1 ≤ K ≤ 100

## Samples

### Sample 1

Input:
```
5
3
```

Output:
```
3
```

### Sample 2

Input:
```
5
10
```

Output:
```
(empty)
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
