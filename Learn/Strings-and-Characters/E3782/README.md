# E3782 — Safe Dot Placement

Source: https://judge.hkoi.org/task/E3782 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a non-empty string S, determine whether all dots '.' in S are placed safely: a dot must not be the first character, must not be the last character, and no two dots may be consecutive (the substring ".." must not occur). A string with no dots is Valid.

## Input

A single line containing the string S.

## Output

Valid if all three rules hold, Invalid otherwise.

## Constraints

- 1 ≤ length of S ≤ 50
- Printable ASCII characters, no whitespace

## Samples

### Sample 1

Input:
```
john.doe.mail
```

Output:
```
Valid
```

### Sample 2

Input:
```
.hidden
```

Output:
```
Invalid
```

### Sample 3

Input:
```
archive.
```

Output:
```
Invalid
```

### Sample 4

Input:
```
file..name
```

Output:
```
Invalid
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
