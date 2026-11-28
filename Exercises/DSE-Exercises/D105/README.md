# D105 — Date comparison

Source: https://judge.hkoi.org/task/D105 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given two dates y1-m1-d1 and y2-m2-d2, determine which date is earlier.

## Input

Two lines: the first line contains y1 m1 d1, the second line contains y2 m2 d2. Both dates are guaranteed valid.

## Output

If the first date is earlier, output 'Before'. If it is later, output 'After'. If the two dates are the same, output 'Same'.

## Constraints

- 1000 ≤ y1, y2 ≤ 9999

## Samples

### Sample 1

Input:
```
2015 3 1
2015 7 5
```

Output:
```
Before
```

### Sample 2

Input:
```
2014 6 20
2012 11 2
```

Output:
```
After
```

### Sample 3

Input:
```
2046 5 13
2046 5 13
```

Output:
```
Same
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
