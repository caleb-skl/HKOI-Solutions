# E3783 — Valid Username Component

Source: https://judge.hkoi.org/task/E3783 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a string S representing a username component, determine whether it is valid: every character must be an uppercase or lowercase letter, a decimal digit, a dot '.' or a plus sign '+'; and dots must be placed safely — not first, not last, and never consecutive. Plus signs have no positional restrictions.

## Input

A single line containing the string S.

## Output

Valid if S satisfies all the rules, Invalid otherwise.

## Constraints

- 1 ≤ length of S ≤ 50
- Printable ASCII characters, no whitespace

## Samples

### Sample 1

Input:
```
alex.smith+newsletter
```

Output:
```
Valid
```

### Sample 2

Input:
```
user@name
```

Output:
```
Invalid
```

### Sample 3

Input:
```
.john+work
```

Output:
```
Invalid
```

### Sample 4

Input:
```
dev..test+tag
```

Output:
```
Invalid
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
