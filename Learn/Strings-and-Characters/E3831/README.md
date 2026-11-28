# E3831 — Double a Prefixed Price

Source: https://judge.hkoi.org/task/E3831 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied program: a price string P starts with '$' followed by a non-negative decimal amount with exactly one digit after the decimal point. Calculate twice the price and print the doubled price in the same format — '$', the doubled amount, and exactly one digit after the decimal point (e.g. doubling $1.5 gives $3.0). The archived program works in integer tenths to avoid floating-point error. (Note: the page's stated maximum price varied between loads — $999,999,999.9 on one load, $9,999,999.9 on later loads; the samples below are the union of all loads.)

## Input

A single line P: '$' followed by a decimal number with exactly one digit after the decimal point.

## Output

Print the doubled price: '$' followed by the doubled amount with exactly one decimal place.

## Constraints

- $0.0 ≤ P ≤ $9,999,999.9 (one load said $999,999,999.9)
- Exactly one digit after the decimal point

## Samples

### Sample 1

Input:
```
$0.5
```

Output:
```
$1.0
```

### Sample 2

Input:
```
$3.5
```

Output:
```
$7.0
```

### Sample 3

Input:
```
$10.0
```

Output:
```
$20.0
```

### Sample 4

Input:
```
$12.5
```

Output:
```
$25.0
```

### Sample 5

Input:
```
$0.0
```

Output:
```
$0.0
```

### Sample 6

Input:
```
$4.8
```

Output:
```
$9.6
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
