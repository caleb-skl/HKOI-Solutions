# D101 — Phone number

Source: https://judge.hkoi.org/task/D101 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given an 8-digit Hong Kong telephone number. In Hong Kong, fixed line numbers begin with 2 or 3 and mobile numbers begin with 5, 6 or 9. Determine whether the telephone number is a fixed line number or a mobile number. (Note: on one load on 28 Nov 2026 this page showed a different task — reading an area code A and a phone number B and outputting the full international number, with 852 substituted when A = 0. The version archived here is the stable one seen on repeated loads.)

## Input

The input is an 8-digit Hong Kong telephone number; its first digit is 2, 3, 5, 6 or 9.

## Output

If the number is a fixed line number, output 'Fixed'. If it is a mobile number, output 'Mobile'.

## Constraints

- The number has exactly 8 digits
- The first digit is 2, 3, 5, 6 or 9

## Samples

### Sample 1

Input:
```
23382338
```

Output:
```
Fixed
```

### Sample 2

Input:
```
98765432
```

Output:
```
Mobile
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
