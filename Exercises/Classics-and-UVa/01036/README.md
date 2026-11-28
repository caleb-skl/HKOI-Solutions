# 01036 — Special Sequence

Source: https://judge.hkoi.org/task/01036 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Output a sequence of 2N integers in which each of the integers 1 to N appears exactly twice, and the two occurrences of k have exactly k other numbers between them (a Langford pairing). Any one valid sequence may be output.

## Input

The input contains one integer N, 3 ≤ N ≤ 200, which is a multiple of four or one less than a multiple of four (exactly the values for which such a sequence exists).

## Output

One line with 2N integers separated by single spaces: a valid sequence.

## Samples

Sample 1 input:
```
3
```
Sample 1 output:
```
3 1 2 1 3 2
```

## Constraints

3 ≤ N ≤ 200; N ≡ 0 or 3 (mod 4).

## Notes

These sequences are Langford pairings; they exist exactly for N ≡ 0 or 3 (mod 4), which is the input restriction. The sample's sequence is one of several valid answers for N = 3 and need not be matched. No simple constructive pattern covers every N up to 200, so the archived program embeds a precomputed sequence for each of the 100 admissible values of N. The sequences were found by backtracking searches (a leftmost-empty-slot DFS placing large numbers first, a bitset minimum-remaining-values search, and an Algorithm X exact-cover search, the randomised variant of the second proving decisive for the largest N) and every embedded sequence was machine-verified: each k ∈ [1, N] occurs exactly twice, with exactly k numbers between its two occurrences.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
