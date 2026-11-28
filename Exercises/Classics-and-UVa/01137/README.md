# 01137 — Digit Remove

Source: https://judge.hkoi.org/task/01137 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given a decimal integer N, remove the digits of M from N to obtain the largest possible integer. The relative order of the remaining digits cannot be changed.

For example, given N = 123456 and M = 135, you can remove the digits 1, 3, 5 from N to obtain 246.

## Input

The first line contains two decimal integers N and M.

## Output

Output a single integer, the largest possible integer obtainable after removing the digits of M from N.

## Samples

Sample 1 input:
```
123456 135
```
Sample 1 output:
```
246
```

Sample 2 input:
```
789978 778
```
Sample 2 output:
```
998
```

## Constraints

1 ≤ N ≤ 10^100000 (so N has up to 100001 digits).

## Subtasks

- Subtask 1 (20 points): 1 ≤ N ≤ 1000
- Subtask 2 (30 points): 1 ≤ N ≤ 10^9
- Subtask 3 (50 points): 1 ≤ N ≤ 10^100000

## Notes

"Remove the digits of M" means removing one occurrence of each digit of M (a multiset removal); when a digit occurs several times in N, which occurrence is removed is a choice, and the result must be the largest obtainable — in Sample 2, removing the first 8 of 789978 (and both 7s) leaves 998, while removing the last 8 would leave only 899. The archived program builds the answer digit by digit, at each step taking the largest digit whose remaining keep-quota can still be met from the rest of N. The page gives no bound for M and does not discuss the cases where M is not a sub-multiset of N or where every digit is removed.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
