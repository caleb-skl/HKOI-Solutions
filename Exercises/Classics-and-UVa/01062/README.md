# 01062 — Word Comparison

Source: https://judge.hkoi.org/task/01062 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given two strings A and B, write a program to compare these two strings. Although the "words" may contain English letters, digits, punctuation marks and spaces, only alphabetical letters are considered. Upper case letters and lower case letters are treated as the same. If one string is the prefix of the other, then the shorter string is considered "less" than the other string.

## Input

The first line of the input contains the string A and the second line contains the string B. Each string contains only English letters, digits and punctuation marks and spaces. Each string contains at most 255 characters.

## Output

Output 'A' if A is less than B, output 'B' if B is less than A and output '=' if A and B are equal.

## Samples

Sample 1 input:
```
zebra
apple
```
Sample 1 output:
```
B
```

Sample 2 input:
```
elephant
Zebra
```
Sample 2 output:
```
A
```

Sample 3 input:
```
Eland
elephant
```
Sample 3 output:
```
A
```

Sample 4 input:
```
**thiswillFOXthem!
ThiswillfoxTHEM.
```
Sample 4 output:
```
=
```

Sample 5 input:
```
1st
21st
```
Sample 5 output:
```
=
```

## Constraints

Each string contains at most 255 characters.

## Notes

Only the letters of each string, lowercased, take part in the comparison; digits, punctuation and spaces are ignored (Sample 5: both strings reduce to "st"). The page in fact shows six samples, the first two of which both render as "zebra" / "apple" → B — apparently a duplicated sample on the judge page; the distinct samples are the five listed above. The page's original name for the task is "Word Comparison (with two different strings)", although equal strings are possible and produce '='.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
