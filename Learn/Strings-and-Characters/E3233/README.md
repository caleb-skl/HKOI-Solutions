# E3233 — Words with Flexible Spacing

Source: https://judge.hkoi.org/task/E3233 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a line of text S consisting of letters and spaces, count the number of non-empty words in S. A word is a maximal contiguous sequence of non-space characters; the line may contain leading spaces, trailing spaces and multiple consecutive spaces between words. (Note: Sample 1 on the judge page shows "Hello" followed by several spaces then "world"; the exact number of spaces is not stated on the page.)

## Input

A single line containing the string S.

## Output

Output the number of words in S.

## Constraints

- The line has 1 to 100 characters
- Letters and space characters only

## Samples

### Sample 1

Input:
```
Hello     world (several spaces between the words — exact count not stated on the page)
```

Output:
```
2
```

### Sample 2

Input:
```
(a line of spaces only)
```

Output:
```
0
```

### Sample 3

Input:
```
Programming
```

Output:
```
1
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
