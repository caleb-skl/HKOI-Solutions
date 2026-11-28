# E1417 — Pass Boundary

Source: https://judge.hkoi.org/task/E1417 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

The supplied program reads a mark and should output Pass for marks from 50 through 100 inclusive, and Fail otherwise. It contains exactly one wrong comparison operator. Fix only the marked DEBUG region and submit the completed corrected program:

```python
mark = int(input())
# DEBUG BEGIN
if mark > 50:
    print("Pass")
else:
    print("Fail")
# DEBUG END
```

## Input

Read one integer mark on one line.

## Output

Print exactly Pass or Fail on one line.

## Constraints

- 0 ≤ mark ≤ 100

## Samples

### Sample 1

Input:
```
50
```

Output:
```
Fail (as shown on the judge; see note)
```

### Sample 2

Input:
```
65
```

Output:
```
Pass
```

### Sample 3

Input:
```
30
```

Output:
```
Fail
```

> **Note:** This is a debugging task: the bug is `mark > 50`, which wrongly fails the boundary mark 50. The judge's Sample 1 shows the buggy program's output (Fail for 50, per its own explanation); the corrected program in solution.py uses `mark >= 50` and outputs Pass for 50.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
