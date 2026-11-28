# C100 — Giving changes

Source: https://judge.hkoi.org/task/C100 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are a trainee in a bank. Your duty is to give changes to customers. There are infinitely many $1000, $500, $100, $50, $20 and $10 notes in the bank. Write a program to give changes with the minimum number of notes.

## Input

The input consists of an integer N, the amount of money you have to give to the customer.

## Output

Output the notes you use to give changes. Each note should be on a separate line. They can be in any order. Do not include the dollar sign.

## Samples

Sample 1 input:
```
60
```
Sample 1 output:
```
10
50
```

Sample 2 input:
```
230
```
Sample 2 output:
```
100
100
20
10
```

Sample 3 input:
```
1520
```
Sample 3 output:
```
1000
500
20
```

## Constraints

10 ≤ N ≤ 10000 and N is a multiple of 10.

## Notes

For these canonical denominations the greedy strategy (as many of the largest note as possible) uses the minimum number of notes.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
