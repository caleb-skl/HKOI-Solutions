# E3213 — Positions of a Character

Source: https://judge.hkoi.org/task/E3213 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a string `word` and a target character `target`, find all positions (1-based) where `target` appears in `word`. If `target` does not appear, output `None`.

## Input

Two lines: the string `word`, then a single character `target`.

## Output

Each 1-based position on its own line, in increasing order; or `None` if the target never appears.

## Constraints

- The word has 1 to 100 characters
- Lowercase English letters (a-z) only
- `target` is a lowercase English letter

## Samples

### Sample 1

Input:
```
banana
a
```

Output:
```
2
4
6
```

### Sample 2

Input:
```
hello
l
```

Output:
```
3
4
```

### Sample 3

Input:
```
abc
z
```

Output:
```
None
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
