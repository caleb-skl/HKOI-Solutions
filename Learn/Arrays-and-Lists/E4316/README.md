# E4316 — Move One Element to the Front

Source: https://judge.hkoi.org/task/E4316 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a sequence of N integers and a 1-based position K, move the element at position K to the front of the sequence, shifting the elements originally before position K one place right; elements after position K keep their positions. Output the resulting sequence.

## Input

Line 1: N. Line 2: N space-separated integers A1..AN. Line 3: K, the 1-based position of the element to move.

## Output

Output the resulting sequence on a single line, with elements separated by single spaces.

## Constraints

- 1 ≤ N ≤ 100
- -1,000,000 ≤ each Ai ≤ 1,000,000
- 1 ≤ K ≤ N

## Samples

### Sample 1

Input:
```
5
10 20 30 40 50
3
```

Output:
```
30 10 20 40 50
```

### Sample 2

Input:
```
3
5 6 7
1
```

Output:
```
5 6 7
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
