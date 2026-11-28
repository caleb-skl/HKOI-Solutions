# D705 — Linked list: deletion

Source: https://judge.hkoi.org/task/D705 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

(Requires D703.) After reading the linked list, delete the y-th element. Make minimal changes: change at most one existing element; the head pointer may also change. Multiple answers are possible — the samples come in pairs showing two accepted styles; the archived program uses the style of Samples 1, 3 and 5 (relink around the deleted node, or just move the head when deleting the first element). In the samples the list is 6, 4, 5 (nodes 1 → 3 → 2).

## Input

Lines 1–3 are as in D703 (the list is guaranteed non-empty). Line 4: y.

## Output

Line 1: the (possibly changed) head H. Line 2: either -1 (no existing element changed) or "index value next" for the changed element.

## Constraints

- 1 ≤ y ≤ size of the linked list
- H ≠ 0

## Samples

### Sample 1

Input:
```
4 1
6 5 4 3
3 0 2 0
1
```

Output:
```
3
-1
```

### Sample 2

Input:
```
4 1
6 5 4 3
3 0 2 0
1
```

Output:
```
1
1 4 2 (alternative accepted answer)
```

### Sample 3

Input:
```
4 1
6 5 4 3
3 0 2 0
2
```

Output:
```
1
1 6 2
```

### Sample 4

Input:
```
4 1
6 5 4 3
3 0 2 0
2
```

Output:
```
1
3 5 0 (alternative accepted answer)
```

### Sample 5

Input:
```
4 1
6 5 4 3
3 0 2 0
3
```

Output:
```
1
3 4 0
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
