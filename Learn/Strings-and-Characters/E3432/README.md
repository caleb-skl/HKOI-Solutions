# E3432 — Characters at Even Positions

Source: https://judge.hkoi.org/task/E3432 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read a word W of length at least 2. Construct and output a new string formed by taking the characters at 1-based even positions in W in order (positions 2, 4, 6, …), without separators.

## Input

One line with a word W of length 2 to 50.

## Output

Output the constructed string on one line.

## Constraints

- The word has 2 to 50 characters
- Lowercase English letters (a-z) only

## Samples

### Sample 1

Input:
```
abcdef
```

Output:
```
bdf
```

### Sample 2

Input:
```
abcde
```

Output:
```
bd
```

### Sample 3

Input:
```
ab
```

Output:
```
b
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
