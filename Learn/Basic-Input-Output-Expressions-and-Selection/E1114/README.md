# E1114 — Preserve the First Value

Source: https://judge.hkoi.org/task/E1114 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied program. It reads two integers into `a` and `b`. In the marked region, swap the values of `a` and `b` so that the supplied output statement outputs the value of `a` on the first line and the value of `b` on the second line.

```python
a = int(input())
b = int(input())
# TODO BEGIN
# Write your code here.
# TODO END
print(a)
print(b)
```

## Input

The input consists of two lines. The first line contains one integer a. The second line contains one integer b.

## Output

Output the value of `a` on the first line and the value of `b` on the second line, after swapping them, each followed by a single line break.

## Constraints

- -1,000,000,000 ≤ a, b ≤ 1,000,000,000
- Submit the completed program in your chosen language.
- Change only the marked region in the supplied starter.

## Samples

### Sample 1

Input:
```
5
9
```

Output:
```
9
5
```

### Sample 2

Input:
```
-2
7
```

Output:
```
7
-2
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
