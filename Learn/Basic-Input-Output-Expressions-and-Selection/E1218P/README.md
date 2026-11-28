# E1218P — Named Constant (Python)

Source: https://judge.hkoi.org/task/E1218P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A worker is paid at a rate of 80 dollars per hour. Read two integers `h1` and `h2`, the number of hours worked on the first and second days, and calculate the total pay for both days. Use the named constant `RATE` to represent the hourly pay rate (80). Complete the supplied program by editing only the region between `# TODO BEGIN` and `# TODO END`:

```python
RATE = 80
h1 = int(input())
h2 = int(input())
# TODO BEGIN
# Write your code here.
# TODO END
print(total)
```

## Input

The input consists of two lines. The first line contains an integer `h1`, and the second line contains an integer `h2`.

## Output

Output a single line containing the total pay `RATE * (h1 + h2)`.

## Constraints

- 0 ≤ h1 ≤ 24
- 0 ≤ h2 ≤ 24

## Samples

### Sample 1

Input:
```
5
7
```

Output:
```
960
```

### Sample 2

Input:
```
0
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
