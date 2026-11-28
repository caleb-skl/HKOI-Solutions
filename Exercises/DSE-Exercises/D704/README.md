# D704 — Linked list: insertion

Source: https://judge.hkoi.org/task/D704 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

(Requires D703.) After reading the linked list, insert a new element with value x after the y-th element; y = 0 means insert before the head. Make minimal changes: create one new element (stored at array index N + 1) and change at most one existing element; the head pointer may also change. Multiple answers are possible — the samples come in pairs showing two accepted styles (changing the head/values, or relinking pointers); the archived program uses the pointer style of Samples 1, 3, 5 and 7. In the samples the list is 6, 4, 5 (nodes 1 → 3 → 2).

## Input

Lines 1–3 are as in D703. Line 4: x and y.

## Output

Line 1: the (possibly changed) head H. Line 2: the new element as "value next". Line 3: either -1 (no existing element changed) or "index value next" for the changed element.

## Constraints

- 1 ≤ x ≤ 10^9
- 0 ≤ y ≤ size of the linked list

## Samples

### Sample 1

Input:
```
4 1
6 5 4 3
3 0 2 0
10 0
```

Output:
```
5
10 1
-1
```

### Sample 2

Input:
```
4 1
6 5 4 3
3 0 2 0
10 0
```

Output:
```
1
6 3
1 10 5 (alternative accepted answer)
```

### Sample 3

Input:
```
4 1
6 5 4 3
3 0 2 0
10 1
```

Output:
```
1
10 3
1 6 5
```

### Sample 4

Input:
```
4 1
6 5 4 3
3 0 2 0
10 1
```

Output:
```
1
4 2
3 10 5 (alternative accepted answer)
```

### Sample 5

Input:
```
4 1
6 5 4 3
3 0 2 0
10 2
```

Output:
```
1
10 2
3 4 5
```

### Sample 6

Input:
```
4 1
6 5 4 3
3 0 2 0
10 2
```

Output:
```
1
5 0
2 10 5 (alternative accepted answer)
```

### Sample 7

Input:
```
4 1
6 5 4 3
3 0 2 0
10 3
```

Output:
```
1
10 0
2 5 5
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
