# A100 — Trie: Maximum Xor

Source: https://judge.hkoi.org/task/A100 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given an array a_1, ..., a_N of integers, find the maximum value of a_i ⊕ a_j over all pairs i ≠ j, where ⊕ denotes bitwise XOR. (The statement sketches the intended method: a binary trie in which each node has two children for bits 0 and 1; insert integers bit by bit from the most significant bit, and query the trie greedily for the value giving the largest XOR.)

## Input

The first line contains an integer N, the number of integers. The following line contains N integers a_1, ..., a_N.

## Output

Output a single integer, the maximum value of a_i ⊕ a_j over all pairs i ≠ j.

## Samples

Sample 1 input:
```
5
3 12 6 5 11
```
Sample 1 output:
```
15
```

Sample 2 input:
```
6
22 11 2 19 16 31
```
Sample 2 output:
```
29
```

## Constraints

2 ≤ N ≤ 10^5; 1 ≤ a_i ≤ 10^9.

## Subtasks

Subtask 1 (20 points): N ≤ 10^2. Subtask 2 (10 points): N ≤ 10^3. Subtask 3 (30 points): N ≤ 10^5, a_i ≤ 10^4. Subtask 4 (40 points): N ≤ 10^5.

## Notes

Each value is queried against the trie of the values before it, so the pair always has i ≠ j. The Description's remark that "there are at most 10^4 distinct values of a_i" does not follow from the stated constraints (N up to 10^5, a_i up to 10^9) and is not relied on.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
