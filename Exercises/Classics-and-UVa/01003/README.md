# 01003 — L-pieces

Source: https://judge.hkoi.org/task/01003 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

An L-piece is a 2 × 2 square with one square missing. Given a board of size 2^k × 2^k (k a positive integer) with one square missing (a hole), cover the board with L-pieces; the pieces may be rotated but not flipped over. Each piece is labelled with a character; two pieces that touch each other (share a side or a corner) must have different labels, and the hole is labelled `*`. The label characters cycle through 'a'–'z', 'A'–'Z', '0'–'9', 'a', ...

## Input

The first line contains a single integer k. The second line contains two integers a and b: the row and column of the hole (rows numbered from the top, columns from the left, both from 1).

## Output

Output the board with the pieces labelled, one row per line. The hole is labelled `*`.

## Samples

Sample 1 input:
```
2
3 4
```
Sample 1 output:
```
ttxx
tccx
sci*
ssii
```

## Constraints

k is a positive integer. No explicit bound for k is stated on the page.

## Notes

Any valid covering and labelling is accepted (the sample's labels t, x, c, s, i follow no discernible assignment order, so the checker must be validating the board rather than comparing it literally). The archived program tiles the board by the standard recursion — place one L-piece over the three centre squares outside the hole's quadrant, then recurse into each quadrant — and then labels the pieces greedily: each piece takes the first character of the stated cycle (a–z, A–Z, 0–9, repeating) not already used by a touching piece.

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
