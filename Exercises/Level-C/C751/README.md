# C751 — Binary Search on Answer II

Source: https://judge.hkoi.org/task/C751 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Bob has N logs of lengths A_1, ..., A_N. If Bob sets x as the length of each piece, he can cut each log into ⌊A_i / x⌋ pieces. Find the maximum x such that the total number of pieces is at least K; if even x = 1 gives fewer than K pieces in total, output 0. (See the Notes about the wording.)

## Input

The first line contains two integers N and K. The second line contains N integers A_i, the lengths of the logs.

## Output

Output a single integer, the maximum x. If Bob cannot obtain K pieces even with the smallest pieces (x = 1), output 0.

## Samples

Sample 1 input:
```
3 6
10 5 7
```
Sample 1 output:
```
3
```

Sample 2 input:
```
4 11
80 90 70 60
```
Sample 2 output:
```
23
```

Sample 3 input:
```
1 100
5
```
Sample 3 output:
```
0
```

## Constraints

1 ≤ N ≤ 10^5 (subtask 3 allows N ≤ 10^6), 1 ≤ K ≤ 10^9, 1 ≤ A_i ≤ 10^9. Subtasks: (25%) N ≤ 10^3; (25%) N ≤ 10^5, A_i ≤ 10^3; (50%) N ≤ 10^6.

## Notes

The page's description says Bob "can put at most K pieces in the box", but its own sample explanations require the opposite: in Sample 1, x = 4 is rejected because it yields 4 pieces, "less than K = 6", and in Sample 2, x = 23 (exactly 11 pieces) is chosen over x = 24 (10 pieces). So the operative rule — and the one archived — is: maximise x subject to the total number of pieces being at least K, with 0 when even x = 1 cannot reach K pieces. Minor slips on the page: the Input calls the first line "the first and only line" although a second line follows; the description names the lengths L_i while the Input names them A_i; subtask 3 allows N ≤ 10^6 against the Input section's 10^5.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
