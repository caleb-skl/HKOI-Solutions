# E3781 — Exactly One At Sign

Source: https://judge.hkoi.org/task/E3781 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a string S, determine whether both rules hold: (1) S contains exactly one at sign ('@'); (2) there is at least one character before the '@' and at least one character after it. No other character restrictions apply.

## Input

A single line containing the string S.

## Output

Valid if S satisfies both rules, Invalid otherwise.

## Constraints

- 1 ≤ length of S ≤ 50
- Printable ASCII characters, no whitespace

## Samples

### Sample 1

Input:
```
alice@example.com
```

Output:
```
Valid
```

### Sample 2

Input:
```
user@@host
```

Output:
```
Invalid
```

### Sample 3

Input:
```
@domain
```

Output:
```
Invalid
```

### Sample 4

Input:
```
username
```

Output:
```
Invalid
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
