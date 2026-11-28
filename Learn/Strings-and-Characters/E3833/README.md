# E3833 — Format 24-Hour Time

Source: https://judge.hkoi.org/task/E3833 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Convert a time from the 24-hour clock to the text form used by a 12-hour clock: print h:mm:ss AM or h:mm:ss PM, where the hour h has no leading zero and the minute and second are two digits with a leading zero if needed. H = 0 becomes 12 AM; H = 12 becomes 12 PM; H in 1–11 is unchanged (AM); H in 13–23 becomes H − 12 (PM). Midnight is 12:00:00 AM and noon is 12:00:00 PM. (Note: on one page load this URL instead showed a different formatting task — printing H M S zero-padded as HH:MM:SS, e.g. 9 5 7 → 09:05:07; on four subsequent loads it showed the conversion task archived here.)

## Input

Three integers on a single line, H M S, separated by spaces.

## Output

Print the time in 12-hour format: h:mm:ss AM or h:mm:ss PM, hour without a leading zero, minute and second two digits.

## Constraints

- 0 ≤ H ≤ 23
- 0 ≤ M, S ≤ 59

## Samples

### Sample 1

Input:
```
13 2 3
```

Output:
```
1:02:03 PM
```

### Sample 2

Input:
```
9 5 7
```

Output:
```
9:05:07 AM
```

### Sample 3

Input:
```
0 0 0
```

Output:
```
12:00:00 AM
```

### Sample 4

Input:
```
12 0 0
```

Output:
```
12:00:00 PM
```

### Sample 5

Input:
```
23 59 59
```

Output:
```
11:59:59 PM
```

### Sample 6

Input:
```
1 2 3
```

Output:
```
1:02:03 AM
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
