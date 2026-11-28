# 01019 — Addition II

Source: https://judge.hkoi.org/task/01019 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Helen adds two integers at a time; an addition whose answer is n takes n seconds. Given N integers, repeatedly replace two of them by their sum until one number remains, planning the order of additions so that the total time is minimum. (This is the classic optimal-merge pattern: always add the two smallest numbers available — Huffman's greedy.)

## Input

The first line contains an integer N (1 ≤ N ≤ 40000). The next N lines each contain a positive integer not greater than 10000.

## Output

One integer: the minimum total number of seconds. (For N = 1 no addition is needed and the answer is 0.)

## Samples

Sample 1 input:
```
3
2
4
3
```
Sample 1 output:
```
14
```

## Constraints

1 ≤ N ≤ 40000; each integer is positive and at most 10000. The result may exceed 2^32 − 1 (the page advises 64-bit integers).

## Notes

The page's worked example adds 2 + 3 = 5 (cost 5) then 4 + 5 = 9 (cost 9), total 14 — always combining the two smallest available numbers is optimal (Huffman's argument).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
