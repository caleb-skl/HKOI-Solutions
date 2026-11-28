# E4413 — Lowercase Letter Frequencies

Source: https://judge.hkoi.org/task/E4413 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given a string consisting of lowercase letters. Count how many times each letter 'a' through 'z' appears in the string. (Note: the program shown on the page also reads an unused first line n before the string, while the page's Input section and samples show only the string; the archived program accepts either form.)

## Input

The input contains a string s of lowercase English letters.

## Output

Print 26 space-separated integers: the frequency of 'a', then 'b', and so on up to 'z'.

## Constraints

- 1 ≤ |s| ≤ 100
- s contains only lowercase English letters

## Samples

### Sample 1

Input:
```
banana
```

Output:
```
3 1 0 0 0 0 0 0 0 0 0 0 0 2 0 0 0 0 0 0 0 0 0 0 0 0
```

### Sample 2

Input:
```
z
```

Output:
```
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 1
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
