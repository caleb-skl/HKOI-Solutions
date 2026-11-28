# E3431 — Keep Only Digits

Source: https://judge.hkoi.org/task/E3431 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

DEBUG task: the program should read a non-empty string S and output a new string containing only the digit characters ('0' to '9') from S in their original order (an empty line if there are none). The supplied code has exactly two faults inside the DEBUG region: `result = ""` inside the loop resets the accumulator every iteration, and the else branch appends non-digit characters too. The corrected program below removes both faults.

## Input

One line containing a non-empty string S of visible ASCII characters without whitespace.

## Output

Output all digit characters from S in their original order, or an empty line if there are none.

## Constraints

- The string has 1 to 50 characters
- Visible ASCII characters, no whitespace

## Samples

### Sample 1

Input:
```
a7b02
```

Output:
```
702
```

### Sample 2

Input:
```
abc!
```

Output:
```
(empty line)
```

### Sample 3

Input:
```
908
```

Output:
```
908
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
