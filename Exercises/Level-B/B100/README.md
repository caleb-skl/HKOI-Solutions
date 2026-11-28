# B100 — Binary Heap

Source: https://judge.hkoi.org/task/B100 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Implement a max-heap supporting: PUSH x (insert x), POP (remove the largest element), TOP (print the largest element, or -1 if the heap is empty), SIZE (print the number of elements).

## Input

The first line contains an integer Q, the number of operations. Each of the following Q lines contains one operation.

## Output

For each TOP or SIZE operation, print the answer on a separate line.

## Samples

Sample 1 input:
```
9
PUSH 5
PUSH 6
PUSH 1
TOP
POP
TOP
PUSH 2
POP
SIZE
```
Sample 1 output:
```
6
5
2
```

Sample 2 input:
```
7
POP
TOP
PUSH 5
POP
POP
TOP
SIZE
```
Sample 2 output:
```
-1
-1
0
```

Sample 3 input:
```
5
PUSH 4
PUSH 5
POP
PUSH 6
TOP
```
Sample 3 output:
```
6
```

## Constraints

1 ≤ Q ≤ 10^5; for PUSH x, 1 ≤ x ≤ 10^9.

## Notes

The statement does not specify POP on an empty heap; Sample 2 shows it is a no-op. (The page also misspells "Output" as "Ouput" in the SIZE row.)

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
