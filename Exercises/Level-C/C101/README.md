# C101 — Fractional Knapsack

Source: https://judge.hkoi.org/task/C101 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

A thief wants to steal some items from a jewellery shop. There are N items in the shop. The i-th item has weight Wi and value Vi. The thief has a knapsack of capacity C, meaning the total weight of items in the knapsack cannot exceed C. The thief can steal any portion of an item, and the value received is proportional to the weight stolen. For example, if an item has weight 30 and value 120, the thief can steal a 10-weight portion of this item and get 10/30 × 120 = 40 value. Write a program to find the maximum total value that the thief can steal.

Hint (from the page): consider the ratio Vi/Wi for each item.

## Input

The first line contains two integers N and C, the number of items and the capacity of the knapsack. The next N lines each contain two integers Wi and Vi, the weight and value of the i-th item.

## Output

Output a single real number, the maximum total value that the thief can steal. The absolute or relative error must not exceed 10^-4.

## Samples

Sample 1 input:
```
3 50
10 60
20 100
30 120
```
Sample 1 output:
```
240
```

Sample 2 input:
```
1 10
30 500
```
Sample 2 output:
```
166.666666666667
```

## Constraints

1 ≤ N ≤ 2 × 10^5, 0 ≤ C ≤ 10^12; 1 ≤ Wi ≤ 10^9, 0 ≤ Vi ≤ 10^9.

## Notes

Greedy by value density Vi/Wi is optimal for the fractional knapsack. The archived program sorts by the exact ratio (Fraction) and accumulates the value exactly, printing it as a float.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
