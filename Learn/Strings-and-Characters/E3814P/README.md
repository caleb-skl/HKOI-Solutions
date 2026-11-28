# E3814P — Parse a Key-Value Record (Python)

Source: https://judge.hkoi.org/task/E3814P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied Python program: a configuration record contains a key and a value joined by one equals sign ('='); the value is either "on" or "off". Split the record at '=' into key and value, output the key, then output "Enabled" when the value is "on" or "Disabled" when it is "off".

## Input

One line in the form key=value, containing exactly one '='. The key is non-empty with no whitespace; the value is exactly "on" or "off".

## Output

Two lines: the key, then "Enabled" or "Disabled".

## Constraints

- 1 ≤ key length ≤ 50
- The key contains only letters and digits
- The value is exactly "on" or "off"

## Samples

### Sample 1

Input:
```
notifications=on
```

Output:
```
notifications
Enabled
```

### Sample 2

Input:
```
sound=off
```

Output:
```
sound
Disabled
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
