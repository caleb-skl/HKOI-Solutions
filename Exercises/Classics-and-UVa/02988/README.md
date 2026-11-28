# 02988 — Prime Problem

Source: https://judge.hkoi.org/task/02988 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Little John has got a problem. He needs to find prime numbers p in [a,b] such that the sum of digits of p is s. Given a, b and s, find all such prime numbers p.

## Input

The input consists of multiple lines. Each line contains three integers a, b, s. The input is terminated by a line containing three zeros.

## Output

For each line, output the prime numbers p satisfying the requirements. Each prime number should be printed on a separate line. If there are no such numbers, print the line "None!". Print the line "Finish!" at the end of each case.

## Samples

Sample 1 input:
```
10 35 4
0 0 0
```
Sample 1 output:
```
13
31
Finish!
```

## Constraints

1 ≤ a ≤ b ≤ 1000000; 1 ≤ s ≤ 50.

## Notes

We assume that 1 is not a prime number (note on the judge page). The page writes the output strings in the style `None!' and `Finish!' with a trailing apostrophe as a quotation mark; the sample output shows the lines are exactly "None!" and "Finish!" with no apostrophe. The archived program sieves the primes up to the largest b once and answers each case from the list.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
