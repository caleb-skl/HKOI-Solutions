# E2417 — Handle the Terminating Zero

Source: https://judge.hkoi.org/task/E2417 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

DEBUG task: the supplied program should sum the data values before a terminating 0, but its DEBUG region uses the condition `value >= 0` (so it does not stop at 0) and reads a new value twice per iteration. The corrected loop is `while value != 0:` with a single read per iteration.

## Input

At most 101 lines: zero or more data integers, then a final line containing 0.

## Output

Output the sum of the data values before the terminating 0.

## Constraints

- 0 ≤ number of data values ≤ 100
- -1,000,000 ≤ each data value ≤ 1,000,000

## Samples

### Sample 1

Input:
```
5
3
0
```

Output:
```
8
```

### Sample 2

Input:
```
0
```

Output:
```
0
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
