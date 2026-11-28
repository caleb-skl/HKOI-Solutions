# E3512 — Dictionary Order

Source: https://judge.hkoi.org/task/E3512 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Two strings are given (stored in the variables `first` and `second` on the page). Compare them in dictionary order using ASCII codes as the ordering key ('A' < 'Z' < 'a' < 'b'). At the first position where they differ, the string with the smaller character is smaller; if one is a prefix of the other, the shorter is smaller; if all characters and lengths match, they are equal. On the judge page the inputs are described as fixed values stored in variables; the archived program reads them from standard input in the order shown in the samples.

## Input

Two lines: the first string, then the second string.

## Output

Print `first` if first is smaller, `second` if second is smaller, `equal` if they are equal.

## Constraints

- Each string has length at most 1000
- Printable ASCII characters (codes 32 to 126) only

## Samples

### Sample 1

Input:
```
apple
banana
```

Output:
```
first
```

### Sample 2

Input:
```
Banana
apple
```

Output:
```
first
```

### Sample 3

Input:
```
hello
hello
```

Output:
```
equal
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
