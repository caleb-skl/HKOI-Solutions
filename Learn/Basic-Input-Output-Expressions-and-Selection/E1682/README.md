# E1682 — Special Case for the Last Two Digits

Source: https://judge.hkoi.org/task/E1682 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Classify the positive integer `N` using these rules, in this priority order: (1) output `Special` when the last two decimal digits are 11, 12 or 13; (2) otherwise, output `One` when the final decimal digit is 1; (3) otherwise, output `Other`. Rule 1 has priority: 11 ends in 1, but its last two digits are 11, so it is `Special`.

## Input

The input consists of a single line containing one positive integer `N`.

## Output

Output exactly one word: `Special`, `One`, or `Other`.

## Constraints

- 1 ≤ N ≤ 9,999

## Samples

### Sample 1

Input:
```
111
```

Output:
```
Special
```

### Sample 2

Input:
```
21
```

Output:
```
One
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
