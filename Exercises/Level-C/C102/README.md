# C102 — Giving changes II

Source: https://judge.hkoi.org/task/C102 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

There are infinitely many coins of values $1, $4, $9, $16 and $25. Given a positive integer X, write a program to find the minimum number of coins needed to make exactly $X.

Hint (from the page): unlike in C100, a simple greedy algorithm can be suboptimal. However, the target amount could be huge, signaling that a partially greedy strategy might be possible — brute-force the bounded number of lower-denomination coins, and use 64-bit integers.

## Input

The input consists of a single integer X, the amount of money you have to give.

## Output

Output a single integer, the minimum number of coins needed to make exactly $X.

## Samples

Sample 1 input:
```
31
```
Sample 1 output:
```
4
```

Sample 2 input:
```
64
```
Sample 2 output:
```
4
```

## Constraints

1 ≤ X ≤ 10^12.

## Notes

Greedy fails here (64 = four $16 coins, but greedy gives 25+25+9+4+1 = 5 coins). In an optimal solution there are at most 24 coins of each lower denomination (25 coins of $1/$4/$9/$16 are worth $25/$100/$225/$400 and can be swapped for 1/4/9/16 coins of $25, strictly fewer), so the non-$25 part is worth at most 720. The program precomputes a DP up to 750 and tries the few possible counts of $25 coins.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
