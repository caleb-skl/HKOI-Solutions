# D706 — Cyclic queue

Source: https://judge.hkoi.org/task/D706 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A cyclic queue gives First-In-First-Out access with the same operations as D701 — PUSH x, FRONT, POP and SIZE — but must store the integers efficiently in a circular buffer: the statement limits memory to 3 MB (the page header still shows 256 MB). The queue starts empty; process the operations one by one. The archived program uses a fixed-size circular array.

## Input

Line 1: N, the number of operations. Each of the next N lines is one operation: PUSH x, FRONT, POP or SIZE.

## Output

For each FRONT, output the front element, or "Empty" if the queue is empty. For POP on an empty queue, output "Cannot pop". For each SIZE, output the number of integers currently in the queue.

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
FRONT
POP
FRONT
SIZE
```

Output:
```
2
3
6
1
```

### Sample 2

Input:
```
5
POP
SIZE
FRONT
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
