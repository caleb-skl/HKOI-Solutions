# E3414 — Mask Vowels

Source: https://judge.hkoi.org/task/E3414 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read a lowercase word W. Replace every lowercase vowel (a, e, i, o, u) by an asterisk ('*'); copy every other character unchanged, preserving the order.

## Input

One line with a non-empty word W.

## Output

Output the transformed string on one line, with the same number of characters as W.

## Constraints

- The word has 1 to 50 characters
- Lowercase English letters (a-z) only

## Samples

### Sample 1

Input:
```
education
```

Output:
```
*d*c*t**n
```

### Sample 2

Input:
```
aeiou
```

Output:
```
*****
```

### Sample 3

Input:
```
rhythms
```

Output:
```
rhythms
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
