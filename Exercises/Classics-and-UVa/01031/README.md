# 01031 — Permutations

Source: https://judge.hkoi.org/task/01031 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

List the first K permutations of a set of letters in lexicographical order. The input string may contain repeated letters; only the distinct permutations are listed.

## Input

The first line contains two integers N and K (1 ≤ N ≤ 26, 1 ≤ K ≤ 10000). The second line contains exactly N uppercase letters with no spaces. K does not exceed the number of distinct permutations of the letters.

## Output

K lines, each containing one permutation: the first K distinct permutations in lexicographical order.

## Samples

Sample 1 input:
```
4 6
ACBA
```
Sample 1 output:
```
AABC
AACB
ABAC
ABCA
ACAB
ACBA
```

## Constraints

1 ≤ N ≤ 26; 1 ≤ K ≤ 10000; K is at most the number of distinct permutations.

## Notes

Starting from the sorted string and repeatedly applying the standard next-permutation step enumerates exactly the distinct permutations in lexicographical order, even with repeated letters (the sample's ACBA has two A's and 6 = 4!/2! outputs).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
