# E4712 — Item Number Lookup

Source: https://judge.hkoi.org/task/E4712 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

You are given N items, each with an item number and a price (parallel arrays; item numbers are distinct), and a target item number. Print the price of the item with that number, or −1 if no item has it.

## Input

Line 1: N. Line 2: N integers, the item numbers. Line 3: N integers, the prices. Line 4: target, the item number to look up.

## Output

Print a single integer: the price of the item with the given item number, or −1 if there is none.

## Constraints

- 1 ≤ N ≤ 100
- Each item number is distinct
- 0 ≤ price[i] ≤ 1,000

## Samples

### Sample 1

Input:
```
4
101 202 303 404
50 75 100 25
303
```

Output:
```
100
```

### Sample 2

Input:
```
3
10 20 30
5 15 25
99
```

Output:
```
-1
```

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
