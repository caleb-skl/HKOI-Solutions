# 01016 — Diamond Ring

Source: https://judge.hkoi.org/task/01016 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

cx is awarded a ring of diamonds; diamond i has value v_i, and the N-th diamond is next to the 1st. He removes a consecutive part of zero or more diamonds from the ring and keeps the remaining (consecutive, possibly wrapping around) part so that the sum of the values kept is maximum. Removing everything, with sum 0, is allowed.

## Input

The first line contains an integer N (1 ≤ N ≤ 100000). The second line contains N integers v_i (−1000 ≤ v_i ≤ 1000).

## Output

Output one integer: the maximum sum of values of diamonds kept (0 if all are removed).

## Samples

Sample 1 input:
```
8
-8 5 10 -2 6 3 -4 -1
```
Sample 1 output:
```
22
```

## Constraints

1 ≤ N ≤ 100000; −1000 ≤ v_i ≤ 1000.

## Notes

The best kept arc either does not wrap (an ordinary maximum sub-array) or wraps, in which case the removed part is a minimum sub-array and the kept sum is total − (minimum sub-array sum). The empty selection (0) is allowed, as in 01010; the sample is shared with 01010 and does not exercise the wrap-around case.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
