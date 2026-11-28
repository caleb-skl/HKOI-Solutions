# 01006 — Octopus

Source: https://judge.hkoi.org/task/01006 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

An Octopus card starts with value v dollars. There are n payments of p dollars each, made in order; each payment reduces the remaining value by p. Whenever the remaining value after a payment is zero or less, $250 is automatically transferred to the card from the bank account. The total transferred over the whole sequence is at most $32750. Calculate the total amount transferred.

## Input

The first line contains the integer v, the initial value. The second line contains the integer n, the number of payments. Each of the following n lines contains one payment amount p.

## Output

Output the total amount transferred, in the format `$` followed by the amount, e.g. `$500`.

## Samples

Sample 1 input:
```
50
10
5
20
40
5
100
100
30
5
3
22
```
Sample 1 output:
```
$500
```

Sample 2 input:
```
30
2
20
10
```
Sample 2 output:
```
$250
```

## Constraints

The maximum total amount that can be transferred is $32750. No other bounds are stated on the page.

## Notes

The prose speaks of transferring before a payment the balance cannot cover, but the samples pin down the operative rule: a $250 transfer is made whenever the balance **after** a payment is zero or less — in Sample 2 the second payment of 10 exactly equals the remaining 10, yet $250 is still transferred. The archived program makes at most one transfer per payment, as the statement's singular "$250 will be transferred" reads, and caps the total at $32750.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
