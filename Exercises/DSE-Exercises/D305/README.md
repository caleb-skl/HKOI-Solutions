# D305 — Check digit calculation

Source: https://judge.hkoi.org/task/D305 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Calculate the check digit of a Hong Kong identity card number from its first 7 characters (a letter followed by six digits; two-letter prefixes also occur, as in Sample 2). The standard HKID algorithm is used: letters are valued A = 10, …, Z = 35, and a single letter is preceded by a space valued 36, giving 8 characters weighted 9, 8, 7, 6, 5, 4, 3, 2. Let s be the weighted sum mod 11 and c = 11 − s; if c = 10 the check digit is 'A', if c = 11 it is 0, otherwise it is c. (Note: the page's worked example for "A987654" claims a weighted sum of 481, but the terms it lists add up to 328, and Sample 1's expected output 3 does not match the standard algorithm, which gives 8; Samples 2 and 3 do match the standard algorithm, which is what the archived program implements.)

## Input

One line: the first 7 characters of an HKID number (or 8 characters for a two-letter prefix).

## Output

Output the check digit: 'A', or the digit.

## Constraints

- No constraints are stated on the page

## Samples

### Sample 1

Input:
```
A987654
```

Output:
```
3 (as shown on the page; the standard HKID algorithm gives 8 — see the note above)
```

### Sample 2

Input:
```
XY987654
```

Output:
```
8
```

### Sample 3

Input:
```
G123456
```

Output:
```
A
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
