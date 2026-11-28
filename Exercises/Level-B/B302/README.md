# B302 — Longest Common Subsequence

Source: https://judge.hkoi.org/task/B302 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Given two strings S and T of lowercase letters, find one of their longest common subsequences (a string that is a subsequence of both and as long as possible). If there are several, any one is accepted. If the longest common subsequence is empty, output "Empty".

## Input

The input consists of two lines: the string S, then the string T.

## Output

Output one line containing one longest common subsequence of S and T, or "Empty" if there is none.

## Samples

Sample 1 input:
```
abcdef
adcffb
```
Sample 1 output:
```
adf
```

Sample 2 input:
```
abc
def
```
Sample 2 output:
```
Empty
```

## Constraints

1 ≤ |S|, |T| ≤ 10^3; both strings consist of lowercase letters.

## Notes

The classic O(|S| × |T|) dynamic program, keeping the whole table (as compact int arrays) so one optimal subsequence can be backtracked. Sample 1's page notes "acf" is another valid answer; the archived program's backtracking produces "adf".

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
