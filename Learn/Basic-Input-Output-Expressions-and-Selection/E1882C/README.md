# E1882C — Check a Large Square-Root Candidate (C++)

Source: https://judge.hkoi.org/task/E1882C · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Read a large integer N into a 64-bit integer (long long). Form the candidate c = round(sqrt(N)) using <cmath>. Output `Square` if the square of any of c − 1, c or c + 1 is exactly N (verified with long long integer multiplication); otherwise output `Not square`.

## Input

The input contains one integer N on one line.

## Output

Output exactly one line: `Square` or `Not square`.

## Constraints

- 1 ≤ N ≤ 1,000,000,000,000,000,000 (10^18)
- The true square root, if any, is within 1 of c

## Samples

### Sample 1

Input:
```
1000000000000000000
```

Output:
```
Square
```

### Sample 2

Input:
```
999999999999999999
```

Output:
```
Not square
```

## Answer

See [`solution.cpp`](./solution.cpp) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
