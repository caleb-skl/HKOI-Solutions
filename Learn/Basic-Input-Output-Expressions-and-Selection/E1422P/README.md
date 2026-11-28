# E1422P — Nested Admission Check (Python)

Source: https://judge.hkoi.org/task/E1422P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied Python program to check whether a visitor can be admitted. The program reads an integer age and an integer has_id (1 if the visitor has identification, 0 otherwise) on separate lines. If the visitor is under 18, the program outputs Too young. Otherwise: Admit if age ≥ 18 and has_id is 1; Need ID if age ≥ 18 and has_id is 0. (Note: this Python version's outputs differ from the C++ version's Yes/No.)

## Input

Read one integer age and one integer has_id (0 or 1) on separate lines.

## Output

Output exactly one of Admit, Need ID, or Too young on one line.

## Constraints

- 0 ≤ age ≤ 120
- has_id is 0 or 1

## Samples

### Sample 1

Input:
```
18
1
```

Output:
```
Admit
```

### Sample 2

Input:
```
20
0
```

Output:
```
Need ID
```

### Sample 3

Input:
```
16
1
```

Output:
```
Too young
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
