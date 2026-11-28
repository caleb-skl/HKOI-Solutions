# D702 — Stack

Source: https://judge.hkoi.org/task/D702 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A stack gives Last-In-First-Out access and supports: PUSH x (insert x at the top), TOP (the element at the top), POP (remove the element at the top) and SIZE (the number of integers in the stack). The stack starts empty; process the operations one by one.

## Input

Line 1: N, the number of operations. Each of the next N lines is one operation: PUSH x, TOP, POP or SIZE.

## Output

For each TOP, output the top element, or "Empty" if the stack is empty. For POP on an empty stack, output "Cannot pop". For each SIZE, output the number of integers currently in the stack.

## Constraints

- 1 ≤ N ≤ 1000
- 1 ≤ x ≤ 10^9

## Samples

### Sample 1

Input:
```
7
PUSH 3
PUSH 6
SIZE
TOP
POP
TOP
SIZE
```

Output:
```
2
6
3
1
```

### Sample 2

Input:
```
5
POP
SIZE
TOP
PUSH 12
SIZE
```

Output:
```
Cannot pop
0
Empty
1
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
