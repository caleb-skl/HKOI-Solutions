# D306 — Email address validator

Source: https://judge.hkoi.org/task/D306 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

An email address consists of a username and a host separated by '@'. Determine whether it is valid: (1) it contains exactly one '@'; (2) the username contains only letters, digits, '.', '-', '_' or '+', is 1–10 characters long, does not begin or end with '.', and has no consecutive '.'; (3) the host contains only letters, digits, '.' or '-', is 1–20 characters long, contains at least one '.', does not begin or end with '.' or '-', and has no consecutive '.' or consecutive '-'.

## Input

One line: an email address.

## Output

Output "Valid" if the email address is valid, or "Invalid" if it is invalid.

## Constraints

- The length of the email address is between 1 and 30 inclusive

## Samples

### Sample 1

Input:
```
test@hkoi.org
```

Output:
```
Valid
```

### Sample 2

Input:
```
Email@hkoi
```

Output:
```
Invalid
```

### Sample 3

Input:
```
a..b@hkoi.org
```

Output:
```
Invalid
```

### Sample 4

Input:
```
+.+@X.Y
```

Output:
```
Valid
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
