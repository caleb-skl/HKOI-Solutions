# R004 The Next Number

Source: [HKOI Online Judge — R004](https://judge.hkoi.org/task/R004) · Google · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Fix the counts D_i of the digits 1 to 9 (the count of digit 0 is unrestricted). Listing, in ascending order, all numbers whose decimal representation contains exactly D_i copies of digit i for each i = 1..9, the list goes on forever because more zeros can always be inserted. Given a number N from the list (so the D_i are read off N), find the next number in the list. For example, with two 1s and one 5 the list begins 115, 151, 511, 1015, 1051, …

## Input

The first line contains T. Each of the next T lines contains one integer N.

## Output

For each test case, one line `Case #X: K`, where K is the next number after N in its list.

## Samples

Input:
```
3
115
1051
6233
```
Output:
```
Case #1: 151
Case #2: 1105
Case #3: 6323
```

## Subtasks

1. (9 points) 1 ≤ T ≤ 50; 1 ≤ N ≤ 10^6.
2. (26 points) 1 ≤ T ≤ 500; 1 ≤ N ≤ 10^20.

## Answer

[solution.py](solution.py) — N is handled as a digit string. Scanning the position to increase from right to left, raise that digit to the smallest larger digit that does not exceed its required count, then fill the suffix minimally: all spare zeros first, then the remaining required digits in ascending order. If no position can be raised, the answer has one more digit: smallest available leading digit, then all zeros, then the remaining digits ascending. Verified on the samples and against brute-force upward search on 120 random values below 5000.

---
*Statement summarised from the task page. Copyright Google. This task is available under the Creative Commons Attribution 3.0 Unported licence. The task statement may have been modified.*
