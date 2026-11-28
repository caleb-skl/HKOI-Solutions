# E1414P — Outside Either Bound (Python)

Source: https://judge.hkoi.org/task/E1414P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Write a complete Python program that reads three integers X, L and R and outputs Warning if X is outside either bound (X < L or X > R), Safe otherwise.

## Input

The input consists of three lines containing integers X, L and R, with L ≤ R.

## Output

Output exactly one of Warning or Safe on one line.

## Constraints

- -1,000,000 ≤ X, L, R ≤ 1,000,000
- L ≤ R

## Samples

### Sample 1

Input:
```
5
1
10
```

Output:
```
Safe (rule; judge page shows Warning — see note)
```

### Sample 2

Input:
```
0
1
10
```

Output:
```
Warning
```

### Sample 3

Input:
```
7
1
10
```

Output:
```
Safe
```

> **Note:** On the judge page, Sample 1 (X=5, L=1, R=10) is shown with output Warning, but 5 lies inside [1, 10], so the stated rule gives Safe. The sample appears inconsistent on the judge itself (Samples 2 and 3 match the rule); the archived answer follows the stated rule. The judge's starter program also prints a Boolean instead of Warning/Safe.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
