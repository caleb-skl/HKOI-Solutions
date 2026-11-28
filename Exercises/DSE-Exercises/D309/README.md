# D309 — Case-insensitive comparison

Source: https://judge.hkoi.org/task/D309 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Two strings are the same when ignoring cases if they are equal after converting all uppercase letters to lowercase. Given two strings, determine whether they are the same when ignoring cases. (Sample 1's first string is empty, so the archived program reads lines without discarding empty ones.)

## Input

Two lines, each containing a string (possibly empty).

## Output

Output "Same" if the two strings are the same when ignoring cases, or "Not same" if they are not.

## Constraints

- The length of each string is between 0 and 100 inclusive
- Each string contains uppercase or lowercase letters only

## Samples

### Sample 1

Input:
```

banana
```

Output:
```
Not same
```

### Sample 2

Input:
```
abc
ABC
```

Output:
```
Same
```

### Sample 3

Input:
```
abcd
abcde
```

Output:
```
Not same
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
