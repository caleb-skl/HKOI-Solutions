# E3834 — Format an Integer with Thousand Separators

Source: https://judge.hkoi.org/task/E3834 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Format a non-negative integer with commas as thousand separators: copy its digits to the output, inserting one comma between every two neighbouring groups of three digits counting from the right. Do not add a comma at either end; 0 remains 0 (e.g. 1234567 → 1,234,567; 999 stays 999; 1000 → 1,000).

## Input

A single line N: a decimal integer string without separators.

## Output

Print the integer with commas as thousand separators.

## Constraints

- 0 ≤ N ≤ 10^18 − 1 (the digit-length bound varied between loads: at most 18, later at most 15 digits)
- No leading zeros, except the number 0 itself

## Samples

### Sample 1

Input:
```
1234567
```

Output:
```
1,234,567
```

### Sample 2

Input:
```
1002003004
```

Output:
```
1,002,003,004
```

### Sample 3

Input:
```
999
```

Output:
```
999
```

### Sample 4

Input:
```
1000
```

Output:
```
1,000
```

### Sample 5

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
