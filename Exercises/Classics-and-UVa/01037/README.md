# 01037 — Combinations

Source: https://judge.hkoi.org/task/01037 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

List the first K combinations of size M of a set of letters, in lexicographical order. The letters may contain repeats; the combinations are the distinct multisets of size M that can be drawn from the letters, each written with its characters sorted alphabetically (as the sample shows).

## Input

The first line contains three integers N, M and K (1 ≤ M ≤ N ≤ 26, 1 ≤ K ≤ 10000). The second line contains exactly N uppercase letters with no spaces. K does not exceed the number of distinct combinations.

## Output

K lines, each containing one combination (its characters sorted alphabetically), in lexicographical order.

## Samples

Sample 1 input:
```
6 4 6
DABCAD
```
Sample 1 output:
```
AABC
AABD
AACD
AADD
ABCD
ABDD
```

## Constraints

1 ≤ M ≤ N ≤ 26; 1 ≤ K ≤ 10000; K is at most the number of distinct combinations.

## Notes

The description calls the letters a "set" (and names the combination size Q), but the sample's input DABCAD contains repeated letters and its output lists distinct multiset combinations (AABC, AADD, ABDD, …) with no duplicates — the archived program follows the sample.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
