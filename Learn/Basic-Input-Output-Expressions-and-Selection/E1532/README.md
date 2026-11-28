# E1532 — Minutes into Hours

Source: https://judge.hkoi.org/task/E1532 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given the total number of minutes `M`. Convert it into hours and minutes. For example, 145 minutes is 2 hours and 25 minutes.

## Input

The input consists of a single line containing one integer `M`.

## Output

Output two integers, each on a separate line: the whole number of hours (`M // 60`), then the remaining minutes (`M % 60`).

## Constraints

- 0 ≤ M ≤ 599

## Samples

### Sample 1

Input:
```
145
```

Output:
```
2
25
```

### Sample 2

Input:
```
60
```

Output:
```
1
0
```

> **Note:** On the judge page, the Output section's second bullet is displayed as "the remaining minutes (M)" with the % 60 missing; the samples and the page's Tutorial confirm the intended formula is M % 60.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
