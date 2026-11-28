# E3832 — Convert 12-Hour Time

Source: https://judge.hkoi.org/task/E3832 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied program: convert a time in 12-hour format (h:mm:ss AM or h:mm:ss PM) to 24-hour format. 12 AM becomes 0; other AM hours are unchanged; 12 PM remains 12; other PM hours gain 12. Output the hour, minute and second as integers, each on its own line.

## Input

One line: a time in the form h:mm:ss AM or h:mm:ss PM (the hour may be one or two digits; AM/PM uppercase, separated by a space).

## Output

Three lines: the 24-hour hour, the minute and the second, each as an integer.

## Constraints

- 1 ≤ hour ≤ 12
- 0 ≤ minute, second ≤ 59

## Samples

### Sample 1

Input:
```
07:45:09 AM
```

Output:
```
7
45
9
```

### Sample 2

Input:
```
12:00:00 PM
```

Output:
```
12
0
0
```

### Sample 3

Input:
```
12:00:00 AM
```

Output:
```
0
0
0
```

### Sample 4

Input:
```
11:59:59 PM
```

Output:
```
23
59
59
```

### Sample 5

Input:
```
2:34:56 PM
```

Output:
```
14
34
56
```

### Sample 6

Input:
```
9:05:07 AM
```

Output:
```
9
5
7
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
