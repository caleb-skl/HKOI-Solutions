# E2733P — Weather Watch (Python)

Source: https://judge.hkoi.org/task/E2733P · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Complete the supplied program: it reads a comfortable range [low, high], then temperature readings until a line `END`. The missing piece: if a reading is below low, print `Too Cold` and break; if above high, print `Too High` and break; otherwise read the next reading. If the stream reaches `END` without stopping, the while–else prints `All Clear` followed by the number of readings checked.

## Input

Line 1: two integers, the lower and upper bounds. Following lines: one temperature reading per line, then a final line `END`.

## Output

`Too Cold`, `Too High`, or `All Clear <count>` as described.

## Constraints

- -100 ≤ L ≤ H ≤ 100
- 0 ≤ number of readings ≤ 100
- -100 ≤ each reading ≤ 100
- The final input line is exactly END

## Samples

### Sample 1

Input:
```
10 25
12
18
25
END
```

Output:
```
All Clear 3
```

### Sample 2

Input:
```
10 25
12
18
9
END
```

Output:
```
Too Cold
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
