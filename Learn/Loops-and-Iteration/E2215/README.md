# E2215 — Running Totals

Source: https://judge.hkoi.org/task/E2215 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the program so that it prints the running total after each value is entered: read a value, update the total, and print it, inside the loop. (The judge labels this task output-only; the completed program is the answer.)

## Input

The first line contains an integer N. The next N lines each contain one integer.

## Output

Print the running total after each value is entered, one per line.

## Constraints

- 0 ≤ N ≤ 100
- Each value is between -10^9 and 10^9 inclusive

## Samples

### Sample 1

Input:
```
4
3
-2
5
0
```

Output:
```
3
1
6
6
```

### Sample 2

Input:
```
1
-10
```

Output:
```
-10
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
