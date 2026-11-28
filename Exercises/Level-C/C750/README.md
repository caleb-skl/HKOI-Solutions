# C750 — Binary Search on Answer I

Source: https://judge.hkoi.org/task/C750 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

Bob has a piece of square paper with side length S. He wants to cut the paper into N × M rectangles of equal size. Each rectangle must have area at least K. What is the minimum S? (Hint from the page: consider whether your solution suffers from 64-bit integer overflow. See the Notes for the condition the samples actually impose.)

## Input

The first and only line contains three integers N, M, K.

## Output

Output one integer, the minimum S.

## Samples

Sample 1 input:
```
3 4 5
```
Sample 1 output:
```
9
```

Sample 2 input:
```
1 6 6
```
Sample 2 output:
```
6
```

## Constraints

1 ≤ N, M, K ≤ 10^9.

## Notes

The area condition alone (S²/(N·M) ≥ K) does NOT reproduce Sample 1: S = 8 already gives 64/12 ≈ 5.33 ≥ 5, yet the expected answer is 9. The samples are exactly consistent with the rectangles having integer side lengths: each rectangle is ⌊S/N⌋ by ⌊S/M⌋ (cut positions are whole units, the leftover strips are waste), and the condition is ⌊S/N⌋ · ⌊S/M⌋ ≥ K. Check: S = 8 gives 2 · 2 = 4 < 5, S = 9 gives 3 · 2 = 6 ≥ 5; Sample 2: S = 6 gives 6 · 1 = 6 ≥ 6. Equivalently: minimise max(N·h, M·w) over integers w, h ≥ 1 with w·h ≥ K. The archived program binary-searches that condition (verified against brute force on small cases). This form also avoids computing S², which is the overflow the page's hint warns about (S can reach ~10^14, so S² overflows 64-bit).

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
