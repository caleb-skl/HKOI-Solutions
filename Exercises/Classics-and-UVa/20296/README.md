# 20296 — Safecracker

Source: https://judge.hkoi.org/task/20296 · Time limit: 1.000 s · Memory limit: 256 MB

## Problem

This problem is about cracking a safe with a combination lock. The safe has a combination of five letters. Each letter is a code for a number: A = 1, B = 2, C = 3, D = 4, E = 5, F = 6, G = 7, H = 8, I = 9, J = 10, K = 11, L = 12, M = 13, N = 14, O = 15, P = 16, Q = 17, R = 18, S = 19, T = 20, U = 21, V = 22, W = 23, X = 24, Y = 25, Z = 26.

The combination of five letters is a permutation of five letters from a given set of letters. The combination is correct if the value of the expression v − w² + x³ − y⁴ + z⁵ equals a given target number, where v, w, x, y, z are the values of the first, second, third, fourth and fifth letters of the combination, respectively.

For example, if the target is 1 and the given set of letters is ABCDEFGHIJKL, then the combination LKEBA is correct, since 12 − 121 + 125 − 16 + 1 = 1.

Your task is to find the correct combination, if one exists. If there are multiple correct combinations, find the lexicographically largest one. If there is no correct combination, output "no solution".

## Input

Input consists of one line of at least five distinct capital letters from A to Z, preceded by a target number. The letters are in increasing alphabetical order. (Several such lines may appear, one per case, until the end of input.)

## Output

If there is a correct combination, output the combination as a string of five letters. If there is no correct combination, output "no solution".

## Samples

Sample 1 input:
```
1 FIECB
```
Sample 1 output:
```
LKEBA
```

Sample 2 input:
```
1 ABCDEFGHIJKL
```
Sample 2 output:
```
LKEBA
```

Sample 3 input:
```
3072997 ABCDEFGHIJKLMNOPQRSTUVWXYZ
```
Sample 3 output:
```
GHOST
```

Sample 4 input:
```
1 YOXUZ
```
Sample 4 output:
```
YOXUZ
```

## Constraints

1 ≤ target ≤ 10000000.

## Notes

Several of the page's examples do not withstand arithmetic. (1) The statement's FIECB example claims 6 − 9² + 5³ − 3² + 2⁵ = 1, but the value is 173; the arithmetic line printed on the page ("6 − 81 + 125 − 81 + 32 = 1") uses 81 for the fourth term, i.e. 3⁴ rather than 3². (2) Sample 1's input letters FIECB cannot produce its output LKEBA at all (the letters L, K and A are not in the input set); Sample 2, with the full set ABCDEFGHIJKL, is the consistent version. (3) Sample 3's GHOST does satisfy the equation (7 − 64 + 3375 − 130321 + 3200000 = 3072997), but it is not the lexicographically largest correct combination: XIOST also satisfies it (24 − 81 + 3375 − 130321 + 3200000 = 3072997) and is lexicographically larger, so the archived program outputs XIOST for that input. (4) Sample 4's YOXUZ evaluates to 11700519, not 1; for target 1 with the letters YOXUZ there is no correct combination, and the archived program outputs "no solution". The archived program follows the stated rule in every case: it enumerates (v, w, x) in descending lexicographic order and completes each prefix with the largest feasible (y, z) pair (precomputed from z⁵ − y⁴), returning the first — hence lexicographically largest — solution. Footer on the page: "Copyright HKOI. Task used under fair use as a license was not specified."

## Answer

See [`solution.py`](./solution.py) in this folder.

---
Task statement © Hong Kong Olympiad in Informatics Organizing Committee, licensed under CC BY-SA 4.0 (as stated on the judge).
