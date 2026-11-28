# E1418 — Temperature Band

Source: https://judge.hkoi.org/task/E1418 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Write a complete program that reads one integer temperature T in degrees Celsius and prints the temperature band: Cold if T is below 20, Warm if T is from 20 through 29 inclusive, and Hot if T is 30 or above. For example, 18 is Cold, 22 is Warm, and 30 is Hot.

## Input

Read one integer temperature T on one line.

## Output

Output exactly one of Cold, Warm, or Hot on one line.

## Constraints

- -50 ≤ T ≤ 50

## Samples

### Sample 1

Input:
```
18
```

Output:
```
Cold
```

### Sample 2

Input:
```
29
```

Output:
```
Hot (as shown on the judge; see note)
```

> **Note:** On the judge page, Sample 2 shows 29 → Hot, but by the stated rule 29 is in the Warm band (20–29 inclusive) and Hot starts at 30. The archived answer follows the stated rule.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
