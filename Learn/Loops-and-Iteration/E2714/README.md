# E2714 — Valid Guesses Before Success

Source: https://judge.hkoi.org/task/E2714 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied program: it reads a target, then reads guesses until the target is guessed. The missing piece: skip guesses outside the valid range 1–100 with `continue` (not counted), and `break` when the guess equals the target. Valid wrong guesses are counted and the count is printed.

## Input

Line 1: the target. Following lines: one guess per line until the target is guessed.

## Output

Output the number of valid wrong guesses before the target is guessed.

## Constraints

- 1 ≤ target ≤ 100
- Each guess is between −1,000,000 and 1,000,000
- The target will eventually be guessed

## Samples

### Sample 1

Input:
```
42
-5
10
101
40
42
```

Output:
```
2
```

### Sample 2

Input:
```
50
0
1
100
101
50
```

Output:
```
2
```

> **Note:** The judge page's sample values appear to vary between visits; the archived solution follows the stated rule, which the shown samples satisfy.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
