# 05011 — Coin

Source: https://judge.hkoi.org/task/05011 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are asked to make change for m dollars with coins of n different denominations. You have an unlimited supply of each type of coins. A coin of denomination v is worth v dollars. Given the value of m and the denominations of n types of coins, find out the least number of coins required to make change for m dollars.

## Input

The input consists of two lines. The first line contains two integers m and n separated by a space. The second line contains n integers separated by spaces, denoting the denominations of the n types of coins. Note that the denominations are in decreasing order.

## Output

The first line of the output should contain a single integer, denoting the least number of coins required to make change for m dollars. The following n lines each contain a single integer, denoting the number of coins of each denomination required. The order of the n lines should be the same as the order of the denominations in the input.

## Samples

Sample 1 input:
```
117
4
10 5 2 1
```
Sample 1 output:
```
13
11
1
1
0
```

## Constraints

1 ≤ m ≤ 10000; 1 ≤ n ≤ 100; 1 ≤ v ≤ 100.

## Notes

The sample input prints m and n on separate lines although the Input section puts them on one line; the archived program reads whitespace-separated values and accepts both. The minimum number of coins is found by dynamic programming (greedy is not optimal in general — for example 6 with denominations 4, 3, 1 needs 3 + 3, not 4 + 1 + 1). When several optimal breakdowns exist the page does not say which to output; the archived program outputs the one that uses as many of the largest denomination as possible, then as many of the next, and so on. The page also does not discuss the case where the amount cannot be formed at all; the program prints −1 in that case.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
