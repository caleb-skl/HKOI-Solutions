# E3815C — Decimal with a Prefix (C++)

Source: https://judge.hkoi.org/task/E3815C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A single token is a currency value: a leading '$' immediately followed by a non-negative decimal number with one decimal place. Extract the leading character and the decimal value using typed stream extraction, and output the decimal value with exactly 1 digit after the decimal point, without the '$'.

## Input

One line containing a single token starting with '$' followed immediately by a decimal number.

## Output

Output the decimal value without the '$' prefix, with exactly 1 digit after the decimal point.

## Constraints

- The token is '$' followed by V, 0.0 ≤ V ≤ 100.0
- V has exactly one digit after the decimal point
- The token contains no spaces

## Samples

### Sample 1

Input:
```
$12.3
```

Output:
```
12.3
```

### Sample 2

Input:
```
$8.5
```

Output:
```
8.5
```

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
